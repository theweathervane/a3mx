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

/* ---- a leap, a grab, a near-or-far move and a super ---- */

#define LEAP_MARK      0x092E88A0u   /* +18: the x it leaps by */
#define F_SIDE_MS      337
#define F_PART_STANCE_MS 236
#define F_STATE_6_MS   6
#define FAR_8B790      0x08A8B790u   /* s16 by strength */
#define F_GAUGE_MS     366           /* s16 */
#define F_NO_SUPER     634
#define F_FREEZE_MS    251
#define HALF_GAUGE     72

void f_0886C380(Cpu *c);   /* (fighter): a grab is allowed */
void f_0886C2B4(Cpu *c); void f_0886C9F0(Cpu *c); void f_0886C7E4(Cpu *c);   /* (fighter): a super allowed */
void f_0886DD68(Cpu *c);   /* (fighter): the super begins */

static void set_state(gaddr fighter, int a, int b, int d, int e) {
    *B(fighter + 4) = (uint8_t)a; *B(fighter + 5) = (uint8_t)b; *B(fighter + 6) = (uint8_t)d; *B(fighter + 7) = (uint8_t)e;
}

/* (fighter): a leap: state 1.0.3.1, its cue 0x20F, 6.0 up falling 0.28; across 1.5 back with down
   held, 1.5 forward with back held, else none (by its facing), then 4.0 on or off by where it stands
   against the mark: within 96 on, past 0x120 off, between the way it was going (or its facing when
   still); going off the pull is 0x500 instead of -0x500. +78 -1, or odd from the facing and speed. */
SFA_FUNC(08901688, leap_start_1688) {
    gaddr fighter = ARG(0);
    set_state(fighter, 1, 0, 3, 1);
    *B(fighter + F_SPECIAL_FLAG) = 0;
    ARG(0) = fighter; ARG(1) = (uint32_t)S8(fighter + F_SIDE_MS); ARG(2) = 0x20F; f_0887C408(c);
    *W(fighter + F_SPEED_Y) = 0x60000;
    *W(fighter + F_BRAKE_Y) = 0xFFFFB800u;
    uint32_t stick = *H(fighter + F_STICK), facing = *B(fighter + F_FACING);
    uint32_t speed = (stick & 2) ? 0xFFFE8000u : (stick & 1) ? 0x18000u : 0;
    uint32_t pull = 0xFFFFFB00u;
    if (facing != 0) speed = 0 - speed;
    int32_t d = (int16_t)(S16(fighter + 18) - S16(LEAP_MARK + 18));
    int on;
    if (d < 96) on = 1;
    else if (d > 0x120) on = 0;
    else { int32_t was = (int32_t)*W(fighter + F_SPEED_X); on = was > 0 || (was == 0 && facing != 0); }
    if (on) speed += 0x40000;
    else { if (d >= 96) pull = 0x500; speed += 0xFFFC0000u; }
    *W(fighter + F_SPEED_X) = speed;
    *W(fighter + F_BRAKE_X) = pull;
    uint32_t mark = facing ^ ((speed << 1) | ((speed & 0x8000) != 0));
    *B(fighter + F_GUARD_78) = (uint8_t)((mark & 1) == 0 ? 0xFFFFFFFFu : mark);
}

/* (fighter): 1 when a grab is allowed: from 1.0.7.0 standing, facing the opponent, +127 cleared; for
   choice 0 the move 6 with the opponent's +127 = 0x12, +573 = 0x16 and animation 5; for the others the
   move 4 with 0x11, 0x15 and animation 6. */
SFA_FUNC(089103A8, grab_start_103a8) {
    gaddr fighter = ARG(0), opponent = *W(fighter + F_OPPONENT);
    f_0886C380(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    int plain = S8(fighter + F_CHOICE) == 0;
    ARG(2) = 1;
    set_state(fighter, 1, 0, 7, 0);
    *B(fighter + F_PART_STANCE_MS) = plain ? 6 : 4;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_CROUCHING) = 0;
    *B(fighter + 127) = 0;
    *B(opponent + 127) = plain ? 0x12 : 0x11;
    *B(fighter + 573) = plain ? 0x16 : 0x15;
    second_animation(c, fighter, plain ? 5 : 6);
    RETURN(1);
}

/* (fighter): step 0: facing the opponent, +235 set, an attack begins, the meter by strength; past
   light strength with back or forward held animation 0x1E (medium) or 0x1F with +310 (heavy); else 6 +
   twice the strength, one further for a person with choice 1 holding nothing, or anyone else further
   than the strength's distance. Later the attack's frames. */
SFA_FUNC(08966EF8, move_near_or_far_66ef8) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863114(c);
    meter(c, fighter, (uint32_t)S8(fighter + F_STRENGTH));
    int32_t strength = S8(fighter + F_STRENGTH);
    if (strength != 0 && (*H(fighter + F_STICK) & 3) != 0) {
        if (strength != 1) *B(fighter + F_310) = 1;
        animation(c, fighter, strength == 1 ? 0x1E : 0x1F);
        return;
    }
    uint32_t n = (uint32_t)((strength << 1) + 6) & 0xFFFF;
    if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) == 1) { if (*H(fighter + F_STICK) == 0) n = (n + 1) & 0xFFFF; }
    else if (S16(FAR_8B790 + (uint32_t)(strength * 2)) < S16(fighter + F_REACH)) n = (n + 1) & 0xFFFF;
    animation(c, fighter, n);
}

/* (fighter): 1 when a super needing half the gauge starts: never with +634; in the air with no frozen
   screen and allowed, on the ground allowed twice over; then the move 8 from 1.0.8.0 facing the
   opponent. */
SFA_FUNC(089B08D8, super_start_b08d8) {
    gaddr fighter = ARG(0);
    int ok = S8(fighter + F_NO_SUPER) == 0 && (int32_t)*H(fighter + F_GAUGE_MS) >= HALF_GAUGE;
    if (ok) {
        if (S8(fighter + F_AIR) != 0) {
            ok = S8(fighter + F_FREEZE_MS) == 0;
            if (ok) { ARG(0) = fighter; f_0886C2B4(c); ok = c->r[2] != 0; }
        } else {
            ARG(0) = fighter; f_0886C9F0(c); ok = c->r[2] != 0;
            if (ok) { ARG(0) = fighter; f_0886C7E4(c); ok = c->r[2] != 0; }
        }
    }
    if (ok) {
        set_state(fighter, 1, 0, 8, 0);
        int8_t facing = (int8_t)S8(fighter + F_TOWARDS);
        *B(fighter + F_PART_STANCE_MS) = 8;
        *B(fighter + F_FACING) = (uint8_t)facing;
        ARG(1) = (uint32_t)(int32_t)facing;
        ARG(0) = fighter; f_0886DD68(c);
    }
    RETURN((uint32_t)ok);
}

/* ---- moves behind a command check, and a few steps ---- */

#define F_254_MS       254
#define F_836_MS       836           /* a word: set once the move ran */

void f_0886BF84(Cpu *c); void f_0886C8BC(Cpu *c);   /* (fighter): the command check passes */
void f_0886DBE8(Cpu *c);   /* (fighter) */
void f_08828C04(Cpu *c);   /* (fighter): the move begins */
void f_0886DEC8(Cpu *c);   /* (fighter) */
void f_08821330(Cpu *c);   /* (object): its routine's entry */
void f_0886163C(Cpu *c);   /* (fighter, n): animation n of its first list */

static int check(Cpu *c, GuestFunc fn, gaddr fighter) { ARG(0) = fighter; fn(c); return c->r[2] != 0; }
static void move_state(gaddr fighter, uint8_t move, int b6) {
    set_state(fighter, 1, 0, b6, 0);
    *B(fighter + F_PART_STANCE_MS) = move;
}

/* (fighter): 1 when move 1 starts behind its check: 1.0.7.0 facing the opponent, +235 cleared. */
SFA_FUNC(08984250, move_1_try) {
    gaddr fighter = ARG(0);
    if (!check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    *B(fighter + 4) = 1; *B(fighter + 5) = 0;
    int8_t facing = S8(fighter + F_TOWARDS);
    *B(fighter + 6) = 7; *B(fighter + 7) = 0; *B(fighter + F_FACING) = (uint8_t)facing; *B(fighter + F_SPECIAL_FLAG) = 0;
    *B(fighter + F_PART_STANCE_MS) = 1;
    RETURN(1);
}

/* (fighter): 1 when move 12 starts behind its check: 1.0.7.0, +235 set and 0x0886DBE8. */
SFA_FUNC(08909C50, move_12_try) {
    gaddr fighter = ARG(0);
    if (!check(c, f_0886C8BC, fighter)) { RETURN(0); return; }
    move_state(fighter, 0xC, 7);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): step 2 with +193, +644 cleared, 31 on by its facing, an attack begins and animation
   0x23. */
SFA_FUNC(0890F268, step_2_shift_31_anim_23) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 2; *B(fighter + F_JUMP_FLAG) = 1;
    ARG(0) = fighter; f_0886DC3C(c);
    uint32_t x = (uint32_t)S16(fighter + 18) + (*B(fighter + F_FACING) != 0 ? 0x1Fu : 0xFFE0u);
    *H(fighter + 18) = (uint16_t)x;
    ARG(0) = fighter; ARG(1) = x; f_08863114(c);
    animation(c, fighter, 0x23);
}

/* (fighter): step 2 with +262, the meter by 3 (1 once it ran), counted and animation 0x10. */
SFA_FUNC(0898B67C, step_2_meter_anim_10) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 2;
    uint32_t again = *W(fighter + F_836_MS);
    *B(fighter + F_262_MS) = 1;
    meter(c, fighter, again == 0 ? 3 : 1);
    counted(c, fighter);
    second_animation(c, fighter, 0x10);
}

/* (fighter): step 6: a hop (4.0 up falling 0x5800, 2.0 across by its facing), the meter by 8,
   animation 0x2F and 0x0886DEC8. */
SFA_FUNC(088FA880, step_6_hop_anim_2f) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 6;
    *W(fighter + F_SPEED_Y) = 0x40000; *W(fighter + F_BRAKE_Y) = 0xFFFFA800u; *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? 0x20000u : 0xFFFE0000u;
    meter(c, fighter, 8);
    second_animation(c, fighter, 0x2F);
    ARG(0) = fighter; f_0886DEC8(c);
}

/* (fighter): 1 when move 10 starts behind its check: 1.0.7.0 facing the opponent and the move begins. */
SFA_FUNC(0892A6D8, move_10_try) {
    gaddr fighter = ARG(0);
    if (!check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    move_state(fighter, 0xA, 7);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}

/* (fighter): 1 when, with no frozen screen, move 0 starts behind its check: 1.0.8.0 and its timings
   by the buttons. */
SFA_FUNC(08943448, move_0_try_8) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_FREEZE_MS) != 0 || !check(c, f_0886C2B4, fighter)) { RETURN(0); return; }
    move_state(fighter, 0, 8);
    ARG(0) = fighter; f_0886DD68(c);
    RETURN(1);
}

/* (fighter): the next step, +100 its x, facing by its side, placed 0x30 or 0x150 across from its
   routine entry, and cue 0x29. */
SFA_FUNC(0894885C, next_step_place_cue_29) {
    gaddr fighter = ARG(0);
    uint32_t x = *W(fighter + 16);
    step_on_ms(fighter);
    *W(fighter + F_SPEED_Y) = x;
    ARG(0) = fighter; f_08821330(c);
    int32_t side = S8(fighter + F_SIDE_MS);
    *B(fighter + F_FACING) = (uint8_t)side;
    int32_t at = S16(c->r[2] + 18);
    *H(fighter + 18) = (uint16_t)(((uint32_t)side & 0xFF) != 0 ? at + 0x30 : at + 0x150);
    ARG(0) = fighter; ARG(1) = 0x29; f_0886163C(c);
}

/* (fighter): with a frozen screen or +254, move 9 behind its check: 1.0.7.0 facing the opponent and
   the move begins. */
SFA_FUNC(0896CAC8, move_9_try_251) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_FREEZE_MS) == 0 && S8(fighter + F_254_MS) == 0) return;
    if (!check(c, f_0886BF84, fighter)) return;
    move_state(fighter, 9, 7);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; f_08828C04(c);
}

/* ---- more moves behind a check, leaps and placings ---- */

#define F_568_MS       568
#define F_594_MS       594
#define F_282_MS       282
#define F_591_MS       591

void f_089238A0(Cpu *c);   /* (fighter) */
void f_0886C508(Cpu *c);   /* (fighter): the command check passes */

/* A move for a fighter with a frozen screen or +254, behind its check: 1.0.7.0 facing the opponent, an
   optional call first, and the move begins. */
static void move_try_251(Cpu *c, uint8_t move, GuestFunc first) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_FREEZE_MS) == 0 && S8(fighter + F_254_MS) == 0) return;
    if (!check(c, f_0886BF84, fighter)) return;
    move_state(fighter, move, 7);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    if (first) { ARG(0) = fighter; first(c); }
    ARG(0) = fighter; f_08828C04(c);
}
SFA_FUNC(089B09E0, move_6_try_251) { move_try_251(c, 6, 0); }
SFA_FUNC(08920A38, move_8_try_251) { move_try_251(c, 8, f_089238A0); }

/* (fighter): step 12: a float (5.5 up falling 0x1800, 2.0 across by its facing), the meter by 8,
   animation 0x3C and 0x0886DEC8. */
SFA_FUNC(088FAA74, step_12_float_anim_3c) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 0xC;
    *W(fighter + F_SPEED_Y) = 0x58000; *W(fighter + F_BRAKE_Y) = 0xFFFFE800u; *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? 0x20000u : 0xFFFE0000u;
    meter(c, fighter, 8);
    second_animation(c, fighter, 0x3C);
    ARG(0) = fighter; f_0886DEC8(c);
}

/* (fighter): 1 when, unless +568, move 6 starts behind its check: 1.0.7.0, +235 set, medium strength. */
SFA_FUNC(08909BDC, move_6_try_568) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_568_MS) != 0 || !check(c, f_0886C508, fighter)) { RETURN(0); return; }
    move_state(fighter, 6, 7);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_STRENGTH) = 1;
    RETURN(1);
}

/* (fighter): 1 when, with no frozen screen, move 10 starts behind its check: 1.0.8.0 and its timings. */
SFA_FUNC(089208A4, move_10_try_8) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_FREEZE_MS) != 0 || !check(c, f_0886C2B4, fighter)) { RETURN(0); return; }
    move_state(fighter, 0xA, 8);
    ARG(0) = fighter; f_0886DD68(c);
    RETURN(1);
}

/* (fighter): 1 when move 10 starts behind its check from its step 3: 1.0.7.3 facing the opponent and
   the move begins. */
SFA_FUNC(0892A748, move_10_try_step_3) {
    gaddr fighter = ARG(0);
    if (!check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    set_state(fighter, 1, 0, 7, 3);
    *B(fighter + F_PART_STANCE_MS) = 0xA;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}

/* (fighter): move 9 at step 0 into the air: its timer 30 less (not below 0), 6.0 up falling 0x6000
   and 1.0 across by its facing, animation 5. */
SFA_FUNC(089745AC, move_9_leap_less_30) {
    gaddr fighter = ARG(0);
    int32_t timer = S16(fighter + F_TIMER) - 30;
    *B(fighter + F_PART_STANCE_MS) = 9;
    *B(fighter + F_STEP) = 0;
    *H(fighter + F_TIMER) = (uint16_t)timer;
    if ((int16_t)timer < 0) *H(fighter + F_TIMER) = 0;
    *B(fighter + F_AIR) = 1;
    *W(fighter + F_SPEED_Y) = 0x60000; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u; *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? 0x10000u : 0xFFFF0000u;
    second_animation(c, fighter, 5);
}

/* (object): step 4 into the air (+594 cleared): 4.0 across slowing 0x1000 (by its facing), 7.5 up
   falling 0.5, animation 14. */
SFA_FUNC(089BAB0C, step_4_arc_anim_e) {
    gaddr o = ARG(0);
    *B(o + F_STEP) = 4; *B(o + F_594_MS) = 0; *B(o + F_AIR) = 1;
    *W(o + F_SPEED_X) = 0x40000; *W(o + F_BRAKE_X) = 0xFFFFF000u; *W(o + F_SPEED_Y) = 0x78000;
    uint8_t facing = *B(o + F_FACING);
    *W(o + F_BRAKE_Y) = 0xFFFF8000u;
    if (facing == 0) { *W(o + F_SPEED_X) = 0 - *W(o + F_SPEED_X); *W(o + F_BRAKE_X) = 0 - *W(o + F_BRAKE_X); }
    second_animation(c, o, 0xE);
}

/* (fighter): 1 when, with a choice of 0 or more, move 10 starts behind its check: facing the
   opponent, 1.0.7.0 and the move begins. */
SFA_FUNC(088F2D9C, move_10_try_choice) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) < 0 || !check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    *B(fighter + F_PART_STANCE_MS) = 0xA;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    set_state(fighter, 1, 0, 7, 0);
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}

/* (fighter): the next step facing the opponent with +235 set: an attack begins, the meter by strength,
   animation 12 + strength (15 + with +193). */
static void next_step_anim_c(Cpu *c) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; ARG(1) = 1; f_08863114(c);
    meter(c, fighter, (uint32_t)(int32_t)S8(fighter + F_STRENGTH));
    animation(c, fighter, ((S8(fighter + F_JUMP_FLAG) == 0 ? 0xC : 0xF) + (uint32_t)(int32_t)S8(fighter + F_STRENGTH)) & 0xFFFF);
}
SFA_FUNC(08914B60, next_step_anim_c_14b60) { next_step_anim_c(c); }
SFA_FUNC(08925A84, next_step_anim_c_25a84) { next_step_anim_c(c); }

/* (fighter): step 5, shown and in the air: placed by its routine entry (0x1C0 right or 0x40 left by its
   side), 0x40 higher, cue 0x22. */
SFA_FUNC(08929E18, step_5_place_cue_22) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 5; *B(fighter + 1) = 1; *B(fighter + F_AIR) = 1;
    ARG(0) = fighter; f_08821330(c);
    int32_t d = S8(fighter + F_SIDE_MS) != 0 ? 0x1C0 : -0x40;
    int32_t at = S16(c->r[2] + 18), y = S16(fighter + 22);
    *H(fighter + 18) = (uint16_t)(d + at);
    *H(fighter + 22) = (uint16_t)(y + 0x40);
    ARG(0) = fighter; ARG(1) = 0x22; f_0886163C(c);
}

/* (fighter): step 23 with +282 / +591 set and a wait of 35: running in from its side of the screen
   (0x2A0 going left, or 0x260 going right, at 2.25), cue 2. */
SFA_FUNC(0896BA88, step_23_run_in) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 0x17; *B(fighter + F_282_MS) = 1; *B(fighter + F_591_MS) = 1;
    int32_t side = S8(fighter + F_SIDE_MS);
    *H(fighter + F_TIMER) = 0x23;
    if (side == 0) { *H(fighter + 18) = 0x2A0; *W(fighter + F_SPEED_X) = 0xFFFDC000u; *B(fighter + F_FACING) = 0; }
    else { *H(fighter + 18) = 0x260; *W(fighter + F_SPEED_X) = 0x24000; *B(fighter + F_FACING) = 1; }
    ARG(0) = fighter; ARG(1) = 2; f_0886163C(c);
}

/* ---- more moves behind a check ---- */

#define F_PARTNER_MS   600
#define F_DIVE_HIT_MS  (0x3A0 + 32)
#define B_HOLD_7       7
#define B_HOLD_13_MS   13

void f_08987440(Cpu *c);   /* (fighter) */
void f_08822EAC(Cpu *c);   /* (kind, type): an object made */
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_08864888(Cpu *c);   /* (fighter): onto the ground */
void f_08864740(Cpu *c);   /* (fighter): it crouches */
void f_089633BC(Cpu *c);   /* (fighter) */
void f_0886DB94(Cpu *c);   /* (fighter): the strength by the punches */

/* (fighter): step 10, hidden, a wait of 0x80: two pieces (kind 0x3E, types 0 and 1) owned by it (the
   second only after the first), and cue 0x13. */
SFA_FUNC(08989878, step_10_spawn_3e_pair) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 0xA; *B(fighter + 1) = 0; *H(fighter + F_TIMER) = 0x80;
    for (uint32_t type = 0; type < 2; type++) {
        ARG(0) = 0x3E; ARG(1) = type; f_08822EAC(c);
        if (c->r[2] == 0) break;
        *W(c->r[2] + 88) = fighter;
    }
    ARG(0) = fighter; ARG(1) = 0x13; f_0886163C(c);
}

/* (fighter): 1 when, with a partner, move 7 starts behind its check: 1.0.7.0 facing the opponent,
   +235 set. */
SFA_FUNC(08994448, move_7_try_600) {
    gaddr fighter = ARG(0);
    if (*W(fighter + F_PARTNER_MS) == 0 || !check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    move_state(fighter, 7, 7);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    RETURN(1);
}

/* (fighter): 1 when, with a choice of 0 or more and no +568, move 6 starts behind its check: 1.0.7.0,
   +235 cleared. */
SFA_FUNC(0893D1B0, move_6_try_choice) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) < 0 || S8(fighter + F_568_MS) != 0 || !check(c, f_0886C508, fighter)) { RETURN(0); return; }
    move_state(fighter, 6, 7);
    *B(fighter + F_SPECIAL_FLAG) = 0;
    RETURN(1);
}

/* (fighter): a fall: ticked while rising or still more than 32 above the floor; else set down on it
   (in the air and the y fraction cleared) and onto the ground. */
SFA_FUNC(08984EA8, fall_then_ground) {
    gaddr fighter = ARG(0);
    f_08987440(c);
    int32_t floor = S16(fighter + F_FLOOR);
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0 || floor - 32 < S16(fighter + 22)) { ARG(0) = fighter; f_08861848(c); return; }
    *H(fighter + 22) = (uint16_t)floor;
    *B(fighter + F_AIR) = 0;
    *H(fighter + 20) = 0;
    ARG(0) = fighter; f_08864888(c);
}

/* (fighter): while the fight is held, +262 cleared and it crouches; else the next step with the dive
   hit cleared and +262 set, the meter by 6 and animation 0x20. */
SFA_FUNC(08938A5C, next_step_or_crouch) {
    gaddr fighter = ARG(0);
    if ((S8(0x092E1228u + B_HOLD_7) | S8(0x092E1228u + B_HOLD_13_MS)) != 0) {
        *B(fighter + F_262_MS) = 0;
        ARG(0) = fighter; f_08864740(c);
        return;
    }
    step_on_ms(fighter);
    *B(fighter + F_DIVE_HIT_MS) = 0;
    *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 6);
    second_animation(c, fighter, 0x20);
}

/* (fighter): 1 when move 12 starts behind its check: 1.0.7.0 facing the opponent, +78 the other way,
   and 0x089633BC. */
SFA_FUNC(08963490, move_12_try_633bc) {
    gaddr fighter = ARG(0);
    if (!check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    int8_t facing = S8(fighter + F_TOWARDS);
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = 7;
    *B(fighter + F_GUARD_78) = (uint8_t)facing;
    *B(fighter + 7) = 0;
    int8_t now = S8(fighter + F_GUARD_78);
    *B(fighter + F_PART_STANCE_MS) = 0xC; *B(fighter + F_FACING) = (uint8_t)facing;
    *B(fighter + F_GUARD_78) = (uint8_t)(now ^ 1);
    ARG(0) = fighter; f_089633BC(c);
    RETURN(1);
}

/* (fighter): 1 when, unless the choice is -1, move 9 starts behind its check: 1.0.7.0 facing the
   opponent, +235 cleared, and the move begins. */
SFA_FUNC(088EF0D8, move_9_try_choice) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) == -1 || !check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    move_state(fighter, 9, 7);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); *B(fighter + F_SPECIAL_FLAG) = 0;
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}

/* (fighter): 1 when, with a frozen screen or +254, move 11 starts behind its check: 1.0.7.0 facing the
   opponent and the move begins. */
SFA_FUNC(0898454C, move_11_try_251) {
    gaddr fighter = ARG(0);
    if ((S8(fighter + F_FREEZE_MS) == 0 && S8(fighter + F_254_MS) == 0) || !check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    move_state(fighter, 0xB, 7);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}

/* A move behind its check: 1.0.7.0 facing the opponent, +235 set, the strength by the buttons; 1 or 0. */
static void move_try_pick(Cpu *c, uint8_t move, GuestFunc pick) {
    gaddr fighter = ARG(0);
    if (!check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    move_state(fighter, move, 7);
    *B(fighter + F_SPECIAL_FLAG) = 1; *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; pick(c);
    RETURN(1);
}
SFA_FUNC(0898A568, move_12_try_kicks)   { move_try_pick(c, 0xC, f_0886DBE8); }
SFA_FUNC(089945AC, move_11_try_punches) { move_try_pick(c, 0xB, f_0886DB94); }

/* ---- ten moves behind a check with a frozen screen or +254, a dive and move 14 ---- */

#define F_196_MS       196
#define PICK_LIST      0x08A0E778u   /* the battle's kinds, read four back at a time */
#define PICK_AT        0x08B01F34u   /* s8 */

void f_0887C4CC(Cpu *c);   /* (0, id, volume): a sound */

/* (fighter): 1 when, with a frozen screen or +254, the move starts behind its check: 1.0.7.0 facing
   the opponent and the move begins; else 0. */
static void move_try_251_answer(Cpu *c, uint8_t move) {
    gaddr fighter = ARG(0);
    if ((S8(fighter + F_FREEZE_MS) == 0 && S8(fighter + F_254_MS) == 0) || !check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    move_state(fighter, move, 7);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}
SFA_FUNC(088FD978, move_6_try_251_fd978) { move_try_251_answer(c, 6); }
SFA_FUNC(089062C8, move_7_try_251_062c8) { move_try_251_answer(c, 7); }
SFA_FUNC(0890FE90, move_7_try_251_0fe90) { move_try_251_answer(c, 7); }
SFA_FUNC(089150E0, move_6_try_251_150e0) { move_try_251_answer(c, 6); }
SFA_FUNC(089498F8, move_9_try_251_498f8) { move_try_251_answer(c, 9); }
SFA_FUNC(08962CD8, move_6_try_251_62cd8) { move_try_251_answer(c, 6); }
SFA_FUNC(08967848, move_7_try_251_67848) { move_try_251_answer(c, 7); }
SFA_FUNC(08973620, move_2_try_251_73620) { move_try_251_answer(c, 2); }
SFA_FUNC(0897C264, move_8_try_251_7c264) { move_try_251_answer(c, 8); }
SFA_FUNC(0898A7EC, move_6_try_251_8a7ec) { move_try_251_answer(c, 6); }

/* (battle): its kind (+79) from the list, the place stepping back by 4 (from below 4 on by 8 first,
   and back 4 again at the list's end, 0xFF); then sound 0x38. */
SFA_FUNC(0882C4D0, pick_79_from_list) {
    gaddr battle = ARG(0);
    int32_t at = S8(PICK_AT);
    if (at - 4 >= 0) {
        *B(PICK_AT) = (uint8_t)(at - 4);
        *B(battle + 79) = *B(PICK_LIST + (uint32_t)(int32_t)S8(PICK_AT));
    } else {
        *B(PICK_AT) = (uint8_t)(at + 8);
        int32_t again = S8(PICK_AT);
        uint32_t kind = *B(PICK_LIST + (uint32_t)again);
        if (kind == 0xFF) { *B(PICK_AT) = (uint8_t)(again - 4); kind = *B(PICK_LIST + (uint32_t)(int32_t)S8(PICK_AT)); }
        *B(battle + 79) = (uint8_t)kind;
    }
    ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0; f_0887C4CC(c);
}

/* (fighter, n): the next step, animation n + 0x11 (n + 0x37 with no choice), falling from -2.5 by
   0x2000 a frame, the meter by 2 and counted. */
SFA_FUNC(089218B8, next_step_dive) {
    gaddr fighter = ARG(0);
    uint32_t n = ARG(1) & 0xFFFF;
    step_on_ms(fighter);
    second_animation(c, fighter, (n + (S8(fighter + F_CHOICE) < 0 ? 0x37 : 0x11)) & 0xFFFF);
    *W(fighter + F_SPEED_Y) = 0xFFFD8000u; *W(fighter + F_BRAKE_Y) = 0xFFFFE000u;
    meter(c, fighter, 2);
    counted(c, fighter);
}

/* (fighter): with a choice of 0 or more, move 14 behind its check: +235 cleared, 1.0.7.0 facing the
   opponent, +196 cleared, and the move begins (its answer); else 0. */
SFA_FUNC(0897BE54, move_14_try_choice) {
    gaddr fighter = ARG(0);
    if ((S8(fighter + F_CHOICE) & 0x80) || !check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    *B(fighter + F_PART_STANCE_MS) = 0xE; *B(fighter + F_SPECIAL_FLAG) = 0;
    set_state(fighter, 1, 0, 7, 0);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_196_MS) = 0;
    ARG(0) = fighter; f_08828C04(c);
}

/* ---- more moves behind a check, a stage pick the other way, a throw check ---- */

#define F_STRENGTH_KEPT (0x3D8 + 8)
#define F_MARK_334_MS  0x334
#define F_ACROSS_3B8   (0x3A0 + 24)  /* a word: how far across the piece goes */
#define F_820_MS2      820           /* a word: the height that counts as low */

void f_0890EFE0(Cpu *c);   /* (fighter) */
void f_0886AFB0(Cpu *c);   /* (fighter, opponent, kind, kind): the throw check */
void f_0886C6EC(Cpu *c);   /* (fighter): a super may start */
void f_0886D3E0(Cpu *c);   /* start_81_1 */

/* (fighter, strength): the strength kept; 1 when move 5 starts behind its check with it: 1.0.7.0
   facing the opponent, +235 set. */
SFA_FUNC(089B0EA4, move_5_try_strength) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STRENGTH_KEPT) = (uint8_t)ARG(1);
    if (!check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    move_state(fighter, 5, 7);
    *B(fighter + F_STRENGTH) = (uint8_t)S8(fighter + F_STRENGTH_KEPT);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); *B(fighter + F_SPECIAL_FLAG) = 1;
    RETURN(1);
}

/* (battle): its kind from the list, the place stepping on by 4 (from 8 back by 8 instead, and back 8
   too at the list's end); then sound 0x38. pick_79_from_list goes the other way. */
SFA_FUNC(0882C384, pick_79_from_list_on) {
    gaddr battle = ARG(0);
    int32_t at = S8(PICK_AT);
    if (at + 4 < 12) {
        *B(PICK_AT) = (uint8_t)(at + 4);
        int32_t again = S8(PICK_AT);
        uint32_t kind = *B(PICK_LIST + (uint32_t)again);
        if (kind == 0xFF) { *B(PICK_AT) = (uint8_t)(again - 8); kind = *B(PICK_LIST + (uint32_t)(int32_t)S8(PICK_AT)); }
        *B(battle + 79) = (uint8_t)kind;
    } else {
        *B(PICK_AT) = (uint8_t)(at - 8);
        *B(battle + 79) = *B(PICK_LIST + (uint32_t)(int32_t)S8(PICK_AT));
    }
    ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0; f_0887C4CC(c);
}

/* (fighter): +0x334 = 1; a person with choice 1 takes animation twice the strength (one more unless
   held back); anyone else 0x0890EFE0. */
SFA_FUNC(0890EED0, anim_by_strength_choice_1) {
    gaddr fighter = ARG(0);
    ARG(1) = 1;
    *B(fighter + F_MARK_334_MS) = 1;
    if (S8(fighter + F_IS_CPU) != 0 || S8(fighter + F_CHOICE) != 1) { f_0890EFE0(c); return; }
    uint32_t n = (uint32_t)(int32_t)S8(fighter + F_STRENGTH) << 1;
    animation(c, fighter, ((*H(fighter + F_STICK) & 1) ? n : n + 1) & 0xFFFF);
}

/* (fighter): by the opponent: in the air step 5 with animation 0x19; crouching, or lower than the
   fighter by more than +820, step 4 with 0x18; else step 5 with 0x19. */
SFA_FUNC(0895DD9C, step_by_opponent_height) {
    gaddr fighter = ARG(0), opponent = *W(fighter + F_OPPONENT);
    int low = S8(opponent + F_AIR) == 0
              && (S8(opponent + F_CROUCHING) != 0 || (int32_t)*W(fighter + F_820_MS2) < S16(fighter + 22) - S16(opponent + 22));
    *B(fighter + F_STEP) = low ? 4 : 5;
    second_animation(c, fighter, low ? 0x18 : 0x19);
}

/* (fighter): 1 when move 5 starts behind its check from step 1: 1.0.7.1, +836 cleared, +193 and +235
   set, facing the opponent, the strength by the kicks. */
SFA_FUNC(0898A284, move_5_try_step_1) {
    gaddr fighter = ARG(0);
    if (!check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    set_state(fighter, 1, 0, 7, 1);
    *B(fighter + F_PART_STANCE_MS) = 5;
    *W(fighter + F_836_MS) = 0;
    *B(fighter + F_JUMP_FLAG) = 1; *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): 1 when, with a frozen screen or +254, move 21 starts behind its check: 1.0.7.0 facing the
   opponent, +235 cleared, and the move begins. */
static void move_21_try_251(Cpu *c) {
    gaddr fighter = ARG(0);
    if ((S8(fighter + F_FREEZE_MS) == 0 && S8(fighter + F_254_MS) == 0) || !check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    move_state(fighter, 0x15, 7);
    *B(fighter + F_SPECIAL_FLAG) = 0; *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}
SFA_FUNC(0898E978, move_21_try_251_8e978) { move_21_try_251(c); }
SFA_FUNC(08994144, move_21_try_251_94144) { move_21_try_251(c); }

/* (fighter, kind): the throw check against an opponent who can be thrown (+573 and +702 clear) and has
   any of its three throw bytes set; else 0. */
SFA_FUNC(0886AC80, throw_check_256) {
    gaddr fighter = ARG(0), opponent = *W(fighter + F_OPPONENT);
    uint32_t kind = ARG(1);
    RETURN(0);
    if ((S8(opponent + 573) | S8(opponent + 702)) != 0) return;
    gaddr bytes = *W(opponent + 256);
    if (*B(bytes) == 0 && *B(bytes + 1) == 0 && *B(bytes + 2) == 0) return;
    ARG(0) = fighter; ARG(1) = opponent; ARG(2) = kind; ARG(3) = kind; f_0886AFB0(c);
}

/* (fighter): 1 when, with choice 0 and 48 of gauge, move 11 starts behind the super check: 1.0.8.0
   facing the opponent, +235 cleared, and the move begins. */
SFA_FUNC(08925E40, move_11_try_meter) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0 || S16(fighter + F_GAUGE_MS) < 48 || !check(c, f_0886C6EC, fighter)) { RETURN(0); return; }
    move_state(fighter, 0xB, 8);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); *B(fighter + F_SPECIAL_FLAG) = 0;
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}

/* (fighter): step 4: a piece (kind 0x3B, type 1) owned by it (+9 = 3, +78 = 0x4B) across from it by
   +0x3B8, on the floor, on its side and drawn as it; animation 0x38. */
SFA_FUNC(089371B8, step_4_spawn_3b) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 4;
    ARG(0) = 0x3B; ARG(1) = 1; f_08822EAC(c);
    gaddr piece = c->r[2];
    if (piece != 0) {
        *B(piece + 9) = 3;
        *W(piece + 16) = *W(fighter + 16) + *W(fighter + F_ACROSS_3B8);
        int16_t floor = S16(fighter + F_FLOOR);
        *B(piece + 78) = 0x4B;
        *H(piece + 22) = (uint16_t)floor;
        *W(piece + 88) = fighter;
        *H(piece + 86) = (uint16_t)(int16_t)S8(fighter + F_SIDE_MS);
        *W(piece + 164) = *W(fighter + 164);
    }
    second_animation(c, fighter, 0x38);
}

/* (fighter): 1 when, with choice 0, move 5 starts behind the super check: 1.0.8.0 facing the opponent,
   +235 set, and its strength picked. */
SFA_FUNC(08963138, move_5_try_super) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0 || !check(c, f_0886C6EC, fighter)) { RETURN(0); return; }
    move_state(fighter, 5, 8);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886D3E0(c);
    RETURN(1);
}

/* ---- moves behind a check with a frozen screen, and super moves by the gauge ---- */

#define F_STRENGTH_NOW_MS 552

void f_089439DC(Cpu *c);   /* (fighter, 1): its move set */
void f_0886C5D0(Cpu *c);   /* (fighter): a full-gauge super may start */
void f_0886D2EC(Cpu *c);   /* start_81_0 */

/* (fighter): 1 when, with a frozen screen or +254, the move starts behind its check: 1.0.7.0 facing
   the opponent (+235 set with `special`) and the move begins; else 0. */
static void move_try_251_special(Cpu *c, uint8_t move, int special) {
    gaddr fighter = ARG(0);
    if ((S8(fighter + F_FREEZE_MS) == 0 && S8(fighter + F_254_MS) == 0) || !check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    move_state(fighter, move, 7);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    if (special) *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}
SFA_FUNC(0899B13C, move_1_try_251_9b13c) { move_try_251_special(c, 1, 0); }
SFA_FUNC(0899ECE8, move_1_try_251_9ece8) { move_try_251_special(c, 1, 0); }
SFA_FUNC(089A31A0, move_1_try_251_a31a0) { move_try_251_special(c, 1, 0); }
SFA_FUNC(089A6374, move_1_try_251_a6374) { move_try_251_special(c, 1, 0); }
SFA_FUNC(0895C4FC, move_0_try_251_5c4fc) { move_try_251_special(c, 0, 1); }
SFA_FUNC(08925ED0, move_9_try_251_25ed0) { move_try_251_special(c, 9, 1); }
SFA_FUNC(089303F0, move_9_try_251_303f0) { move_try_251_special(c, 9, 1); }

/* (fighter): 1 when, with a frozen screen or +254, it starts behind its check: 1.0.7.0, its move set
   (0x089439DC) and the move begins; else 0. */
SFA_FUNC(08943948, move_by_439dc_try_251) {
    gaddr fighter = ARG(0);
    if ((S8(fighter + F_FREEZE_MS) == 0 && S8(fighter + F_254_MS) == 0) || !check(c, f_0886BF84, fighter)) { RETURN(0); return; }
    set_state(fighter, 1, 0, 7, 0);
    ARG(0) = fighter; ARG(1) = 1; f_089439DC(c);
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}

/* (fighter): 1 when, with choice 0 and 48 of gauge, move 7 starts behind the super check: 1.0.8.0
   facing the opponent (+78 too), +235 set, and its strength picked. */
SFA_FUNC(088F79C0, move_7_try_super) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0 || S16(fighter + F_GAUGE_MS) < 48 || !check(c, f_0886C6EC, fighter)) { RETURN(0); return; }
    move_state(fighter, 7, 8);
    int8_t facing = S8(fighter + F_TOWARDS);
    *B(fighter + F_FACING) = (uint8_t)facing; *B(fighter + F_GUARD_78) = (uint8_t)facing; *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886D2EC(c);
    RETURN(1);
}

/* (fighter): 1 when, with choice 0 and 48 of gauge, move 12 starts behind the super check: 1.0.8.0
   facing the opponent, +235 and the strength cleared, and the move begins. */
SFA_FUNC(0892A59C, move_12_try_super) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0 || S16(fighter + F_GAUGE_MS) < 48 || !check(c, f_0886C6EC, fighter)) { RETURN(0); return; }
    move_state(fighter, 0xC, 8);
    *B(fighter + F_SPECIAL_FLAG) = 0;
    *B(fighter + F_STRENGTH_NOW_MS) = 0; *B(fighter + F_STRENGTH) = 0;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; f_08828C04(c);
    RETURN(1);
}

/* (fighter): 1 when, with choice 0, a partner and a full gauge (144), move 14 starts behind its check:
   1.0.8.0 facing the opponent at heavy strength. */
static void move_14_try_full(Cpu *c) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0 || *W(fighter + F_PARTNER_MS) == 0 || S16(fighter + F_GAUGE_MS) < 144
        || !check(c, f_0886C5D0, fighter)) { RETURN(0); return; }
    move_state(fighter, 0xE, 8);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_STRENGTH_NOW_MS) = 2; *B(fighter + F_STRENGTH) = 2;
    RETURN(1);
}
SFA_FUNC(0898EDC0, move_14_try_full_8edc0) { move_14_try_full(c); }
SFA_FUNC(089946D0, move_14_try_full_946d0) { move_14_try_full(c); }

/* ---- super moves of one shape, and the moves near them ---- */

#define F_542_MS       542
#define F_CHARGES      0x334         /* +5: the count a counted move charges with */
#define F_FAR_FLAG     0x3B8         /* +3: -1 near, 0 far */
#define FAR_74370      0x08A74370u   /* u16 by strength */
#define F_SUPER_COUNT  536           /* u8 */

void f_089208A4(Cpu *c);   /* (fighter): super A in the air */
void f_0886DB94(Cpu *c);   /* (fighter): the move's timings */
void f_08828C04(Cpu *c);   /* (fighter): the move begins */
void f_0886C6EC(Cpu *c);   /* (fighter): a third of a gauge allowed */
void f_0886D2EC(Cpu *c);   /* (fighter): super D begins */
void f_0886CA2C(Cpu *c);   /* (fighter, strength): the strength's meter */
void f_08861674(Cpu *c);   /* (fighter, n): the animation */
void f_0886D678(Cpu *c);   /* (fighter): the attack's frames */
void f_08863114(Cpu *c);   /* (fighter): an attack begins */

static int allowed(Cpu *c, GuestFunc check, gaddr fighter) { ARG(0) = fighter; check(c); return c->r[2] != 0; }

/* Whether a super may start: never with +634; on the ground both checks allow (and it then faces the
   opponent); in the air with no frozen screen and the air check. */
static int super_allowed(Cpu *c, gaddr fighter) {
    if (S8(fighter + F_NO_SUPER) != 0) return 0;
    if (S8(fighter + F_AIR) != 0)
        return S8(fighter + F_FREEZE_MS) == 0 && allowed(c, f_0886C2B4, fighter);
    if (!allowed(c, f_0886C9F0, fighter) || !allowed(c, f_0886C7E4, fighter)) return 0;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    return 1;
}

/* (fighter): the super `move` from 1.0.8.0 when allowed, then it begins. Gives whether. */
static void super_of_shape(Cpu *c, uint8_t move) {
    gaddr fighter = ARG(0);
    int ok = super_allowed(c, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 8, 0);
        *B(fighter + F_PART_STANCE_MS) = move;
        ARG(0) = fighter; f_0886DD68(c);
    }
    RETURN((uint32_t)ok);
}
SFA_FUNC(088EEC60, super_start_eec60) { super_of_shape(c, 8); }
SFA_FUNC(088F2B94, super_start_f2b94) { super_of_shape(c, 9); }
SFA_FUNC(088F7404, super_start_f7404) { super_of_shape(c, 0xF); }
SFA_FUNC(08902260, super_start_02260) { super_of_shape(c, 0xC); }
SFA_FUNC(08906770, super_start_06770) { super_of_shape(c, 9); }
SFA_FUNC(0890FD3C, super_start_0fd3c) { super_of_shape(c, 8); }
SFA_FUNC(08925D8C, super_start_25d8c) { super_of_shape(c, 0xA); }
SFA_FUNC(0892A7BC, super_start_2a7bc) { super_of_shape(c, 8); }
SFA_FUNC(08962C20, super_start_62c20) { super_of_shape(c, 8); }
SFA_FUNC(089672EC, super_start_672ec) { super_of_shape(c, 0); }
SFA_FUNC(089734F0, super_start_734f0) { super_of_shape(c, 0); }
SFA_FUNC(0897BCC0, super_start_7bcc0) { super_of_shape(c, 9); }
SFA_FUNC(0898A5EC, super_start_8a5ec) { super_of_shape(c, 0); }
SFA_FUNC(0899EC38, super_start_9ec38) { super_of_shape(c, 0); }
SFA_FUNC(089A30F0, super_start_a30f0) { super_of_shape(c, 0); }
SFA_FUNC(089A5EA0, super_start_a5ea0) { super_of_shape(c, 0); }
SFA_FUNC(0895C594, super_start_5c594) { super_of_shape(c, 1); }
SFA_FUNC(0898EA04, super_start_8ea04) { super_of_shape(c, 1); }
SFA_FUNC(089941D0, super_start_941d0) { super_of_shape(c, 1); }

/* (fighter): super A: never with +634; in the air what its air check says; on the ground, when both
   checks allow, the move 0xA from 1.0.8.0 facing the opponent. Gives whether. */
SFA_FUNC(089207F4, super_a_start) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_NO_SUPER) != 0) { RETURN(0); return; }
    if (S8(fighter + F_AIR) != 0) { ARG(0) = fighter; f_089208A4(c); return; }
    int ok = allowed(c, f_0886C9F0, fighter) && allowed(c, f_0886C7E4, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 8, 0);
        *B(fighter + F_PART_STANCE_MS) = 0xA;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_0886DD68(c);
    }
    RETURN((uint32_t)ok);
}

/* (fighter): the move `move` from 1.0.7.0 facing the opponent when the command check passes; never for
   a choice below 0, nor with +542 while the screen isn't frozen. Gives whether. */
static void move_unless_542(Cpu *c, uint8_t move) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) < 0 || (S8(fighter + F_FREEZE_MS) == 0 && S8(fighter + F_542_MS) != 0)) { RETURN(0); return; }
    int ok = allowed(c, f_0886BF84, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 7, 0);
        *B(fighter + F_PART_STANCE_MS) = move;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_0886DB94(c);
    }
    RETURN((uint32_t)ok);
}
SFA_FUNC(088F2CEC, move6_unless_542) { move_unless_542(c, 6); }
SFA_FUNC(088F7530, move13_unless_542) { move_unless_542(c, 0xD); }

/* (fighter, count, b): the count kept; when the command check passes, the move 1 from 1.0.7.0 with b at
   +193, facing the opponent, at the count's strength (4 at most). Gives whether. */
SFA_FUNC(08914D38, move1_counted) {
    gaddr fighter = ARG(0);
    uint32_t count = ARG(1), b = ARG(2);
    *B(fighter + F_CHARGES + 5) = (uint8_t)count;
    if (!allowed(c, f_0886BF84, fighter)) { RETURN(0); return; }
    set_state(fighter, 1, 0, 7, 0);
    *B(fighter + F_PART_STANCE_MS) = 1;
    *B(fighter + F_JUMP_FLAG) = (uint8_t)b;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    int32_t n = S8(fighter + F_CHARGES + 5);
    *B(fighter + F_STRENGTH) = (uint8_t)(n < 5 ? n : 4);
    RETURN(1);
}

/* (fighter): with a frozen screen or +254 and the command check passing, the move 8 from 1.0.7.0
   facing the opponent, +196 - +199 cleared, then it begins. Gives 0 when it started, else 1. */
SFA_FUNC(08935768, move8_or_not) {
    gaddr fighter = ARG(0);
    int ok = (S8(fighter + F_FREEZE_MS) != 0 || S8(fighter + F_254_MS) != 0) && allowed(c, f_0886BF84, fighter);
    if (ok) {
        *B(fighter + F_PART_STANCE_MS) = 8;
        set_state(fighter, 1, 0, 7, 0);
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        for (int i = 0; i < 4; i++) *B(fighter + F_196_MS + i) = 0;
        *B(fighter + F_SPECIAL_FLAG) = 0;
        ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_08828C04(c);
    }
    RETURN((uint32_t)!ok);
}

/* (fighter): super D, for choice 0 with no super counted and a third of the gauge allowed: the move 0xD
   from 1.0.8.0 facing the opponent, then it begins. Gives whether. */
SFA_FUNC(0893D508, super_d_start) {
    gaddr fighter = ARG(0);
    int ok = S8(fighter + F_CHOICE) == 0 && *B(fighter + F_SUPER_COUNT) == 0 && (int32_t)*H(fighter + F_GAUGE_MS) >= 48
          && allowed(c, f_0886C6EC, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 8, 0);
        *B(fighter + F_PART_STANCE_MS) = 0xD;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        *B(fighter + F_SPECIAL_FLAG) = 1;
        ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_0886D2EC(c);
    }
    RETURN((uint32_t)ok);
}

/* (fighter): a move's step 2: near (-1) and the strength's meter; further than the strength's distance
   it is far (0) with the animation 0x3A + strength (the strength alone for choice -1), nearer 0x18 +
   strength. */
SFA_FUNC(0893BE84, move_far_or_near_3be84) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 2;
    *B(fighter + F_FAR_FLAG + 3) = 0xFF;
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_STRENGTH); f_0886CA2C(c);
    int32_t strength = S8(fighter + F_STRENGTH);
    uint32_t anim;
    if ((int32_t)*H(FAR_74370 + (uint32_t)(strength * 2)) < (int32_t)*H(fighter + F_REACH)) {
        *B(fighter + F_FAR_FLAG + 3) = 0;
        strength = S8(fighter + F_STRENGTH);
        anim = S8(fighter + F_CHOICE) == -1 ? (uint32_t)strength & 0xFFFF : (uint32_t)(strength + 0x3A) & 0xFFFF;
    } else anim = (uint32_t)(strength + 0x18) & 0xFFFF;
    ARG(0) = fighter; ARG(1) = anim; f_08861674(c);
}

/* (fighter): with a frozen screen or +254: on the ground, when the command check passes, the move 0xA;
   in the air, not rising and with the air check, the move 0xB; from 1.0.7.0 facing the opponent, then
   it begins. */
SFA_FUNC(0893D0E8, move_a_or_air_b) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_FREEZE_MS) == 0 && S8(fighter + F_254_MS) == 0) return;
    int air = S8(fighter + F_AIR) != 0;
    int ok;
    if (!air) ok = allowed(c, f_0886BF84, fighter);
    else ok = (int32_t)*W(fighter + F_SPEED_Y) >= 0 && allowed(c, f_0886C2B4, fighter);
    if (!ok) return;
    set_state(fighter, 1, 0, 7, 0);
    *B(fighter + F_PART_STANCE_MS) = air ? 0xB : 0xA;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_08828C04(c);
}

/* (fighter): a crouching move's two steps. First: facing the opponent, +235 set (+123 cleared with
   +193), an attack begins, the strength's meter, and the animation 0xC + strength, or with +193 0xF +
   strength (0x1D past light with +290 bit 0). Afterwards the attack's frames. */
SFA_FUNC(08942D54, crouch_move_42d54) {
    gaddr fighter = ARG(0);
    uint8_t step = *B(fighter + F_STEP);
    *B(fighter + F_CROUCHING) = 1;
    if (step != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    if (S8(fighter + F_JUMP_FLAG) != 0) *B(fighter + F_HIT_STOPPED) = 0;
    uint32_t strength = (uint32_t)S8(fighter + F_STRENGTH) & 0xFF;
    ARG(0) = fighter; f_08863114(c);
    ARG(0) = fighter; ARG(1) = strength; f_0886CA2C(c);
    uint32_t base = 0xC;
    if (S8(fighter + F_JUMP_FLAG) != 0) base = strength != 0 && (*H(fighter + F_STICK) & 1) ? 0x1D : 0xF;
    ARG(0) = fighter; ARG(1) = (base + strength) & 0xFFFF; f_08861674(c);
}

/* ---- more moves' steps and super starts ---- */

#define FAR_74390      0x08A74390u   /* u16 by strength */

void f_0892B188(Cpu *c);   /* (fighter): before the attack */
void f_0886469C(Cpu *c);   /* (fighter): the move ended */
void f_08861848(Cpu *c);   /* (fighter): ticked */

/* (fighter): a move's steps. 0: facing the opponent, +235 set, the attack begins with the strength's
   meter and the animation 6 + twice the strength; heavy goes to step 2, the others to 1. 1: the
   attack's frames. 2: ticked to the animation's end (then the move ends), 8 forward on each cue. */
SFA_FUNC(0892A15C, move_steps_2a15c) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    if (step == 1) { ARG(0) = fighter; f_0886D678(c); return; }
    if (step == 0) {
        *B(fighter + F_STEP) = 1;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        *B(fighter + F_SPECIAL_FLAG) = 1;
        ARG(0) = fighter; f_0892B188(c);
        ARG(0) = fighter; f_08863114(c);
        int32_t strength = S8(fighter + F_STRENGTH);
        ARG(0) = fighter; ARG(1) = (uint32_t)strength; f_0886CA2C(c);
        uint32_t anim = ((uint32_t)strength << 1) + 6;
        if (S8(fighter + F_STRENGTH) == 2) *B(fighter + F_STEP) = 2;
        ARG(0) = fighter; ARG(1) = anim & 0xFFFF; f_08861674(c);
        return;
    }
    if (S8(fighter + F_ANIM_ENDED) < 0) { ARG(0) = fighter; f_0886469C(c); return; }
    if (S8(fighter + F_MOVING) != 0) {
        *B(fighter + F_MOVING) = 0;
        *W(fighter + 16) += *B(fighter + F_FACING) != 0 ? 0x80000u : 0xFFF80000u;
    }
    ARG(0) = fighter; f_08861848(c);
}

/* (fighter): the super `move` from 1.0.8.0 when allowed (facing the opponent on the ground), then it
   begins; gives whether, or with `inverted` whether not. */
static void super_or_not(Cpu *c, uint8_t move, int inverted) {
    gaddr fighter = ARG(0);
    int ok = super_allowed(c, fighter);
    if (ok) {
        *B(fighter + F_PART_STANCE_MS) = move;
        set_state(fighter, 1, 0, 8, 0);
        ARG(0) = fighter; ARG(1) = S8(fighter + F_AIR) != 0 ? 1 : (uint32_t)(int32_t)S8(fighter + F_TOWARDS);
        f_0886DD68(c);
    }
    RETURN((uint32_t)(inverted ? !ok : ok));
}
SFA_FUNC(08935818, super_start_35818) { super_or_not(c, 0xB, 1); }
SFA_FUNC(0893D22C, super_start_3d22c) { super_or_not(c, 4, 0); }
SFA_FUNC(08949B5C, super_start_49b5c) { super_or_not(c, 0xC, 0); }
SFA_FUNC(0896C870, super_start_6c870) { super_or_not(c, 2, 0); }

/* (fighter): the super 0, needing half the gauge as well. */
SFA_FUNC(0899B058, super_start_9b058) {
    gaddr fighter = ARG(0);
    int ok = (int32_t)S16(fighter + F_GAUGE_MS) >= HALF_GAUGE && super_allowed(c, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 8, 0);
        *B(fighter + F_PART_STANCE_MS) = 0;
        ARG(0) = fighter; ARG(1) = 1; f_0886DD68(c);
    }
    RETURN((uint32_t)ok);
}

/* (fighter): a move's step 2: near and the strength's meter; further than the strength's distance far
   with the animation 0x3D + strength (3 + strength for choice -1), nearer 0x46 + strength (0x1B +
   strength). */
SFA_FUNC(0893C254, move_far_or_near_3c254) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 2;
    *B(fighter + F_FAR_FLAG + 3) = 0xFF;
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_STRENGTH); f_0886CA2C(c);
    int32_t strength = S8(fighter + F_STRENGTH);
    int plain = S8(fighter + F_CHOICE) != -1;
    uint32_t anim;
    if ((int32_t)*H(FAR_74390 + (uint32_t)(strength * 2)) < (int32_t)*H(fighter + F_REACH)) {
        *B(fighter + F_FAR_FLAG + 3) = 0;
        strength = S8(fighter + F_STRENGTH);
        plain = S8(fighter + F_CHOICE) != -1;
        anim = (uint32_t)(strength + (plain ? 0x3D : 3));
    } else anim = (uint32_t)(strength + (plain ? 0x46 : 0x1B));
    ARG(0) = fighter; ARG(1) = anim & 0xFFFF; f_08861674(c);
}

/* ---- dives, grabs, held moves, entrances and more starts ---- */

#define F_AT_WALL_MS   238           /* s8 */
#define F_TIME_MS      82            /* s16 */
#define F_DOWN_HELD    752           /* u16: bit 0 back, bit 1 down */
#define F_FLOOR_MS     132           /* s16 */
#define F_GRAB_KIND    573
#define F_GRABBING     777
#define F_TAKES_592    592
#define F_CALLS_270    270
#define F_551_MS       551           /* s8 */
#define F_HOLD_262     262
#define F_WAIT_74      74            /* s8 */
#define F_CUE_76       76            /* s8 */
#define F_PICK_656     656
#define POOL_32_LEFT   0x095176F3u   /* s8 */
#define THREE_ANIMS    0x08A6A36Cu   /* three u16 */
#define FAR_6A380      0x08A6A380u   /* s16 by strength */
#define HELD_TABLE     0x08A512D4u
#define GAME_MS        0x08E75910u
#define BATTLE_MS      0x092E1228u

void f_0886B058(Cpu *c);   /* (fighter, n): a dive's hit check */
void f_088FA880(Cpu *c); void f_088FA8F0(Cpu *c); void f_088FAA74(Cpu *c); void f_088FAAE8(Cpu *c);
void f_088FDA00(Cpu *c); void f_0899B32C(Cpu *c); void f_0897C42C(Cpu *c);   /* the other choices' grabs */
void f_088616EC(Cpu *c);   /* (fighter, n): the second animation */
void f_088632C4(Cpu *c);   /* (fighter): the move ended */
void f_0886DC3C(Cpu *c);   /* (fighter): +644 cleared */
void f_08837098(Cpu *c);   /* (fighter) */
void f_08877258(Cpu *c);   /* (fighter, table): whether it goes on */
void f_08925138(Cpu *c); void f_089253E8(Cpu *c);   /* (fighter): the entrances for choices -1 and 0 */
void f_08822EAC(Cpu *c);   /* (kind, type): an object from the pool of 32 */
void f_0886163C(Cpu *c);   /* (fighter, cue) */
void f_0886C8F4(Cpu *c);   /* (fighter): an air super allowed */
void f_0886D3E0(Cpu *c);   /* (fighter): the air super begins */

/* (fighter): on the way down, for the one of the two +193 picks: within 25 of an opponent not at a
   wall the hit check can turn it into `hit`; otherwise its time runs down and at 0 `end` runs. */
static void dive_check(Cpu *c, int want_193, uint32_t check, GuestFunc hit, GuestFunc end) {
    gaddr fighter = ARG(0);
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0 || (S8(fighter + F_JUMP_FLAG) != 0) != want_193) return;
    gaddr other = *W(fighter + F_OPPONENT);
    if (S8(other + F_AT_WALL_MS) == 0) {
        int32_t d = (int16_t)(S16(fighter + 18) - S16(other + 18));
        if (d < 0) d = (int16_t)-d;
        if (d >= 25) return;
        ARG(0) = fighter; ARG(1) = check; f_0886B058(c);
        if (c->r[2] != 0) { ARG(0) = fighter; hit(c); return; }
    }
    int32_t t = S16(fighter + F_TIME_MS) - 1;
    *H(fighter + F_TIME_MS) = (uint16_t)t;
    if ((int16_t)t == 0) { ARG(0) = fighter; end(c); }
}
SFA_FUNC(088FA730, dive_check_fa730) { dive_check(c, 0, 0x5E, f_088FA880, f_088FA8F0); }
SFA_FUNC(088FA924, dive_check_fa924) { dive_check(c, 1, 0x5F, f_088FAA74, f_088FAAE8); }

/* (fighter): the super `move` from 1.0.8.0 when allowed (facing the opponent on the ground), then it
   begins, with 1 (`one`) or the facing on the ground as its second argument. Gives whether. */
static void super_with(Cpu *c, uint8_t move, int one) {
    gaddr fighter = ARG(0);
    int ok = super_allowed(c, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 8, 0);
        *B(fighter + F_PART_STANCE_MS) = move;
        if (S8(fighter + F_AIR) == 0) ARG(1) = (uint32_t)(int32_t)S8(fighter + F_TOWARDS);
        if (one) ARG(1) = 1;
        ARG(0) = fighter; f_0886DD68(c);
    }
    RETURN((uint32_t)ok);
}
SFA_FUNC(088FD370, super_start_fd370) { super_with(c, 8, 1); }
SFA_FUNC(08909DD4, super_start_09dd4) { super_with(c, 9, 0); }
SFA_FUNC(0891931C, super_start_1931c) { super_with(c, 9, 0); }
SFA_FUNC(0898431C, super_start_8431c) { super_with(c, 8, 0); }

/* (fighter): when a grab is allowed: for choice 0 the move `move` from 1.0.7.0 standing, facing the
   opponent, its +127 cleared and the opponent's set, +573 and +777 set, with the second animation
   `anim`; for the others `other`. Gives 1 then, else 0 (or what `other` gives). */
static void grab_with(Cpu *c, uint8_t move, uint8_t kind, uint8_t theirs, uint32_t anim, GuestFunc other, int other_answers) {
    gaddr fighter = ARG(0);
    if (!allowed(c, f_0886C380, fighter)) { RETURN(0); return; }
    if (S8(fighter + F_CHOICE) != 0) {
        ARG(0) = fighter; other(c);
        if (!other_answers) RETURN(1);
        return;
    }
    set_state(fighter, 1, 0, 7, 0);
    *B(fighter + F_PART_STANCE_MS) = move;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_CROUCHING) = 0;
    *B(fighter + 127) = 0;
    *B(fighter + F_GRAB_KIND) = kind;
    *B(fighter + F_GRABBING) = 1;
    *B(*W(fighter + F_OPPONENT) + 127) = theirs;
    ARG(0) = fighter; ARG(1) = anim; f_088616EC(c);
    RETURN(1);
}
SFA_FUNC(088FD81C, grab_start_fd81c) { grab_with(c, 5, 0x1D, 0x19, 5, f_088FDA00, 0); }
SFA_FUNC(0899B1D0, grab_start_9b1d0) { grab_with(c, 2, 0x1C, 0x18, 5, f_0899B32C, 0); }
SFA_FUNC(0897BD74, grab_start_7bd74) { grab_with(c, 0xA, 0x19, 0x15, 0x18, f_0897C42C, 1); }

/* (fighter): a held move's step. While the fight is held it goes straight on. Else, unless the move
   ended: the opponent's +592 passed to its +270; on the animation's cue the +644 and 0x08837098 run
   and +551 becomes -1 if it was 0; then with +193 its time runs down, without it the table says when
   it goes on; until then ticked. Going on: the next step, +262 cleared, the animation 0xA + twice the
   strength. */
SFA_FUNC(089028AC, held_move_step) {
    gaddr fighter = ARG(0);
    int go = (S8(BATTLE_MS + 13) | S8(BATTLE_MS + 14) | S8(GAME_MS + 38)) != 0;
    if (!go) {
        if (allowed(c, f_088632C4, fighter)) return;
        gaddr other = *W(fighter + F_OPPONENT);
        if (S8(other + F_TAKES_592) != 0) { *B(other + F_CALLS_270) = 1; *B(other + F_TAKES_592) = 0; }
        if (S8(fighter + F_CUE_76) != 0 && S8(fighter + F_WAIT_74) == 1) {
            *B(fighter + F_CUE_76) = 0;
            ARG(0) = fighter; f_0886DC3C(c);
            ARG(0) = fighter; f_08837098(c);
            if (S8(fighter + F_551_MS) == 0) *B(fighter + F_551_MS) = 0xFF;
            if (S8(fighter + F_JUMP_FLAG) != 0) {
                int32_t t = S16(fighter + F_TIME_MS) - 1;
                *H(fighter + F_TIME_MS) = (uint16_t)t;
                go = (int16_t)t == 0;
            } else {
                ARG(0) = fighter; ARG(1) = HELD_TABLE; f_08877258(c);
                go = c->r[2] != 0;
            }
        }
        if (!go) { ARG(0) = fighter; f_08861848(c); }
    }
    if (go) {
        uint8_t step = *B(fighter + F_STEP);
        int32_t strength = S8(fighter + F_STRENGTH);
        *B(fighter + F_STEP) = (uint8_t)(step + 1);
        *B(fighter + F_HOLD_262) = 0;
        ARG(0) = fighter; ARG(1) = (uint32_t)((strength << 1) + 0xA) & 0xFFFF; f_088616EC(c);
    }
}

/* (fighter): the entrance by choice: -1 and 0 their own; the others step 4, 0x50 further toward the
   middle, +656 0x15, two objects of their own when the pool allows, and the cue 0x30. */
SFA_FUNC(08924C28, entrance_by_choice) {
    gaddr fighter = ARG(0);
    int32_t choice = S8(fighter + F_CHOICE);
    if (choice == -1) { ARG(0) = fighter; f_08925138(c); return; }
    if (choice == 0) { ARG(0) = fighter; f_089253E8(c); return; }
    *B(fighter + F_STEP) = 4;
    *H(fighter + 18) = (uint16_t)(S16(fighter + 18) + (S8(fighter + 337) == 0 ? 0x50 : -0x50));
    *B(fighter + F_PICK_656) = 0x15;
    if (S8(POOL_32_LEFT) >= 2) {
        ARG(0) = 0x18; ARG(1) = 0; f_08822EAC(c);
        if (c->r[2] != 0) {
            *W(c->r[2] + 88) = fighter;
            ARG(0) = 0x18; ARG(1) = 1; f_08822EAC(c);
            if (c->r[2] != 0) *W(c->r[2] + 88) = fighter;
        }
    }
    ARG(0) = fighter; ARG(1) = 0x30; f_0886163C(c);
}

/* (fighter): three animations in a row at each one's 0x40 mark, then the cue 0x15 and the next step
   with +82, +127 and +3 cleared. Between the marks it is ticked, and when the frame changes its wait
   becomes three quarters of itself plus one. */
SFA_FUNC(0892545C, three_in_a_row) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) & 0x40) {
        uint32_t k = *B(fighter + 3);
        if (k < 3) {
            ARG(0) = fighter; ARG(1) = *H(THREE_ANIMS + k * 2); f_08861674(c);
            *B(fighter + 3) = (uint8_t)(*B(fighter + 3) + 1);
        } else {
            ARG(0) = fighter; ARG(1) = 0x15; f_0886163C(c);
            uint8_t step = *B(fighter + F_STEP);
            *H(fighter + F_TIME_MS) = 0;
            *B(fighter + 127) = 0;
            *B(fighter + 3) = 0;
            *B(fighter + F_STEP) = (uint8_t)(step + 1);
        }
        return;
    }
    uint32_t frame = *W(fighter + 28);
    ARG(0) = fighter; f_08861848(c);
    if (frame != *W(fighter + 28)) *B(fighter + F_WAIT_74) = (uint8_t)(S8(fighter + F_WAIT_74) * 3 / 4 + 1);
}

/* (fighter): the next step of a move: facing the opponent, +235 set, the attack begins with the
   strength's meter, the animation twice the strength, one more when far (a person with choice 1 not
   holding back; the others past the strength's distance). */
SFA_FUNC(08925760, move_near_or_far_25760) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863114(c);
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_STRENGTH); f_0886CA2C(c);
    int32_t strength = S8(fighter + F_STRENGTH);
    int far;
    if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) == 1) far = !(*H(fighter + F_STICK) & 1);
    else far = S16(FAR_6A380 + (uint32_t)(strength * 2)) < S16(fighter + F_REACH);
    ARG(0) = fighter; ARG(1) = ((uint32_t)(strength << 1) + (uint32_t)far) & 0xFFFF; f_08861674(c);
}

/* (fighter): in the air on the way down within 32 of the floor, when the air check allows: the move 2
   from 1.0.7.0 facing the opponent, +196 - +199 cleared, +78 1 with down held, else -1. Gives 0 when
   it started, else 1. */
SFA_FUNC(089350E4, air_move_2) {
    gaddr fighter = ARG(0);
    int ok = allowed(c, f_0886C2B4, fighter) && S8(fighter + F_AIR) != 0 && (int32_t)*W(fighter + F_SPEED_Y) < 0
          && (int32_t)((uint32_t)(S16(fighter + F_FLOOR_MS) + 0x20) & 0xFFFF) >= (int32_t)*H(fighter + 22);
    if (ok) {
        *B(fighter + 78) = (*H(fighter + F_DOWN_HELD) & 2) ? 1 : 0xFF;
        *B(fighter + F_PART_STANCE_MS) = 2;
        set_state(fighter, 1, 0, 7, 0);
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        for (int i = 0; i < 4; i++) *B(fighter + F_196_MS + i) = 0;
        *B(fighter + F_SPECIAL_FLAG) = 0;
    }
    RETURN((uint32_t)!ok);
}

/* (fighter): a move's two steps. First: facing the opponent, +235 set, the strength's meter, the attack
   begins, the animation 6 + twice the strength, one more when far (a person with choice 1 holding
   back; the others past 0x20 + 16 x strength). Afterwards the attack's frames. */
SFA_FUNC(08942C80, move_near_or_far_42c80) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    *B(fighter + F_STEP) = 1;
    uint32_t strength = (uint32_t)S8(fighter + F_STRENGTH) & 0xFF;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; ARG(1) = strength; f_0886CA2C(c);
    ARG(0) = fighter; f_08863114(c);
    int far;
    if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) == 1) far = (*H(fighter + F_STICK) & 1) != 0;
    else far = (int32_t)((strength << 4) + 0x20) < S16(fighter + F_REACH);
    ARG(0) = fighter; ARG(1) = (strength * 2 + 6 + (uint32_t)far) & 0xFFFF; f_08861674(c);
}

/* (fighter): for character 0x13 with a choice other than 1 and a third of the gauge, in the air at
   least 0x18 above the floor, when the air super is allowed: the move 7 from 1.0.8.0 facing the
   opponent, then it begins. Gives whether. */
SFA_FUNC(08949778, air_super_7) {
    gaddr fighter = ARG(0);
    int ok = S8(fighter + F_CHARACTER) == 0x13 && S8(fighter + F_CHOICE) != 1 && S16(fighter + F_GAUGE_MS) >= 48
          && S8(fighter + F_AIR) != 0 && S16(fighter + 22) >= S16(fighter + F_FLOOR_MS) + 0x18
          && allowed(c, f_0886C8F4, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 8, 0);
        *B(fighter + F_PART_STANCE_MS) = 7;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        *B(fighter + F_SPECIAL_FLAG) = 1;
        ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_0886D3E0(c);
    }
    RETURN((uint32_t)ok);
}

/* (fighter): when the command check passes, 1.0.7.0 facing the opponent: the move 0 without back held,
   the move 1 with it (not with +542 while the screen isn't frozen). Gives whether. */
SFA_FUNC(0896C7A0, move_0_or_1) {
    gaddr fighter = ARG(0);
    int back_held = (*H(fighter + F_DOWN_HELD) & 1) != 0;
    int ok = (!back_held || S8(fighter + F_FREEZE_MS) != 0 || S8(fighter + F_542_MS) == 0) && allowed(c, f_0886BF84, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 7, 0);
        *B(fighter + F_PART_STANCE_MS) = (uint8_t)back_held;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    }
    RETURN((uint32_t)ok);
}

/* ---- more starts: near or far, a super facing in the air too, leaps back, slides ---- */

#define FAR_58262      0x08A58262u   /* u16 by strength */
#define SLIDE_WAITS    0x08A7098Cu   /* s8 by +78 */

void f_0887C408(Cpu *c);   /* (fighter, side, cue): a sound cue */

/* (fighter): a move's two steps. First: facing the opponent, +235 set, the attack begins with the
   strength's meter, the animation twice the strength, one more when far (a person with a choice
   above 0 not holding back; the others past the strength's distance). Afterwards the attack's frames. */
SFA_FUNC(08909110, move_near_or_far) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863114(c);
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_STRENGTH); f_0886CA2C(c);
    int32_t strength = S8(fighter + F_STRENGTH);
    int far;
    if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) > 0) far = !(*H(fighter + F_STICK) & 1);
    else far = (int32_t)*H(FAR_58262 + (uint32_t)(strength * 2)) < S16(fighter + F_REACH);
    ARG(0) = fighter; ARG(1) = (((uint32_t)strength << 1) + (uint32_t)far) & 0xFFFF; f_08861674(c);
}

/* (fighter): the super 8 of the usual shape, facing the opponent in the air too. Gives whether. */
SFA_FUNC(08915024, super_start_15024) {
    gaddr fighter = ARG(0);
    int ok = super_allowed(c, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 8, 0);
        *B(fighter + F_PART_STANCE_MS) = 8;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_0886DD68(c);
    }
    RETURN((uint32_t)ok);
}

/* (fighter): the super 1 of the usual shape. Gives whether. */
SFA_FUNC(0892FEC0, super_start_2fec0) {
    gaddr fighter = ARG(0);
    int ok = super_allowed(c, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 8, 0);
        *B(fighter + F_PART_STANCE_MS) = 1;
        ARG(0) = fighter; f_0886DD68(c);
    }
    RETURN((uint32_t)ok);
}

/* (fighter): with a frozen screen or +254 and the command check passing: the move 7 from 1.0.7.0
   facing the opponent, +196 - +199 cleared, then it begins. Gives whether. */
SFA_FUNC(08919264, move7_if_flag_19264) {
    gaddr fighter = ARG(0);
    int ok = (S8(fighter + F_FREEZE_MS) != 0 || S8(fighter + F_254_MS) != 0) && allowed(c, f_0886BF84, fighter);
    if (ok) {
        *B(fighter + F_PART_STANCE_MS) = 7; *B(fighter + F_SPECIAL_FLAG) = 0;
        set_state(fighter, 1, 0, 7, 0);
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        for (int i = 0; i < 4; i++) *B(fighter + F_196_MS + i) = 0;
        ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_08828C04(c);
    }
    RETURN((uint32_t)ok);
}

/* (fighter, n): the next step with the second animation n + 0x14: it turns to the opponent and leaps
   back from them, 3.5 up falling 0.25, 7.0 across slowing 0.25; then the meter 6 and 0x08837098. */
SFA_FUNC(08922B08, leap_back_from) {
    gaddr fighter = ARG(0);
    uint32_t n = ARG(1) & 0xFFFF;
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    ARG(0) = fighter; ARG(1) = (n + 0x14) & 0xFFFF; f_088616EC(c);
    gaddr other = *W(fighter + F_OPPONENT);
    *B(fighter + F_FACING) = S16(other + 18) < S16(fighter + 18) ? 0 : 1;
    *W(fighter + F_SPEED_Y) = 0x38000;
    *W(fighter + F_BRAKE_Y) = 0xFFFFC000u;
    if (*B(fighter + F_FACING) != 0) { *W(fighter + F_SPEED_X) = 0xFFF90000u; *W(fighter + F_BRAKE_X) = 0x4000; }
    else { *W(fighter + F_SPEED_X) = 0x70000; *W(fighter + F_BRAKE_X) = 0xFFFFC000u; }
    ARG(0) = fighter; ARG(1) = 6; f_0886CA2C(c);
    ARG(0) = fighter; f_08837098(c);
}

/* (fighter): on the ground with the command check the move 7 facing the opponent; in the air, not
   rising, with the air check the move 9; from 1.0.7.0, then it begins. Gives whether. */
SFA_FUNC(0892A878, move7_or_air9) {
    gaddr fighter = ARG(0);
    int ok;
    if (S8(fighter + F_AIR) == 0) {
        ok = allowed(c, f_0886BF84, fighter);
        if (ok) { *B(fighter + F_PART_STANCE_MS) = 7; *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); }
    } else {
        ok = (int32_t)*W(fighter + F_SPEED_Y) >= 0 && allowed(c, f_0886C2B4, fighter);
        if (ok) *B(fighter + F_PART_STANCE_MS) = 9;
    }
    if (ok) {
        set_state(fighter, 1, 0, 7, 0);
        ARG(0) = fighter; ARG(1) = 1; f_08828C04(c);
    }
    RETURN((uint32_t)ok);
}

/* (fighter): in the air more than 16 above the floor with the air check: the move 0xE from 1.0.7.0
   facing the opponent, +196 - +199 cleared, +235 set, +78 -1 with back held else 1. Gives 0 when it
   started, else 1. */
SFA_FUNC(089351EC, air_move_e) {
    gaddr fighter = ARG(0);
    f_0886C2B4(c);
    int ok = c->r[2] != 0 && S8(fighter + F_AIR) != 0
          && (int32_t)((uint32_t)(S16(fighter + F_FLOOR_MS) + 0x10) & 0xFFFF) < (int32_t)*H(fighter + 22);
    if (ok) {
        *B(fighter + 78) = (*H(fighter + F_DOWN_HELD) & 1) ? 0xFF : 1;
        *B(fighter + F_PART_STANCE_MS) = 0xE;
        set_state(fighter, 1, 0, 7, 0);
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        for (int i = 0; i < 4; i++) *B(fighter + F_196_MS + i) = 0;
        *B(fighter + F_SPECIAL_FLAG) = 1;
    }
    RETURN((uint32_t)!ok);
}

/* (fighter): unless +542 while the screen isn't frozen, with the command check: the move 3 from
   1.0.7.0 facing the opponent, +196 - +199 cleared, +78 -1 with back held else 1. Gives 0 when it
   started, else 1. */
SFA_FUNC(089352B4, move3_or_not) {
    gaddr fighter = ARG(0);
    int ok = (S8(fighter + F_FREEZE_MS) != 0 || S8(fighter + F_542_MS) == 0) && allowed(c, f_0886BF84, fighter);
    if (ok) {
        *B(fighter + F_PART_STANCE_MS) = 3;
        set_state(fighter, 1, 0, 7, 0);
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        for (int i = 0; i < 4; i++) *B(fighter + F_196_MS + i) = 0;
        *B(fighter + F_SPECIAL_FLAG) = 0;
        *B(fighter + 78) = (*H(fighter + F_DOWN_HELD) & 1) ? 0xFF : 1;
    }
    RETURN((uint32_t)!ok);
}

/* (fighter): the next step: the meter 4, the cues 0x30 and 0x209, no fall, +82 7 and +83 by +78, 3.0
   forward gaining 0.5 a frame, and the second animation 0x22 + +78. */
SFA_FUNC(08938998, slide_start) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    ARG(0) = fighter; ARG(1) = 4; f_0886CA2C(c);
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + 337); ARG(2) = 0x30; f_0887C408(c);
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + 337); ARG(2) = 0x209; f_0887C408(c);
    *W(fighter + F_BRAKE_Y) = 0; *W(fighter + F_SPEED_Y) = 0;
    *B(fighter + 82) = 7;
    *B(fighter + 83) = *B(SLIDE_WAITS + (uint32_t)(int32_t)S8(fighter + 78));
    if (*B(fighter + F_FACING) != 0) { *W(fighter + F_SPEED_X) = 0x30000; *W(fighter + F_BRAKE_X) = 0x8000; }
    else { *W(fighter + F_SPEED_X) = 0xFFFD0000u; *W(fighter + F_BRAKE_X) = 0xFFFF8000u; }
    ARG(0) = fighter; ARG(1) = (uint32_t)(S8(fighter + 78) + 0x22) & 0xFFFF; f_088616EC(c);
}

/* ---- moves behind a frozen screen, rolls, repeats, grabs and supers ---- */

#define F_ROLLS        0x334         /* +0 the strengths rolled (bits), +4 the repeat count */
#define F_567_MS       567
#define F_STRENGTH_552 552

void f_0886BB1C(Cpu *c);   /* (): the roll may go again */
void f_08935708(Cpu *c);   /* (fighter): the other choices' move 9 */
void f_0893D8AC(Cpu *c);   /* (fighter): the move started */
void f_08943448(Cpu *c);   /* (fighter): super 0 in the air */
void f_089844E0(Cpu *c);   /* (fighter): the other choices' move 6 */
void f_0896F514(Cpu *c);   /* (fighter) */

/* (fighter): with a frozen screen or +254 and the command check: the move `move` from 1.0.7.0 facing
   the opponent (+235 set by some), then it begins (with 1, or the facing). Gives whether. */
static void move_if_flag(Cpu *c, uint8_t move, int with_235) {
    gaddr fighter = ARG(0);
    int ok = (S8(fighter + F_FREEZE_MS) != 0 || S8(fighter + F_254_MS) != 0) && allowed(c, f_0886BF84, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 7, 0);
        *B(fighter + F_PART_STANCE_MS) = move;
        if (with_235) *B(fighter + F_SPECIAL_FLAG) = 1;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        ARG(0) = fighter; ARG(1) = move == 9 ? 1u : (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_08828C04(c);
    }
    RETURN((uint32_t)ok);
}
SFA_FUNC(088F2C48, move7_if_flag_f2c48) { move_if_flag(c, 7, 0); }
SFA_FUNC(088F75E0, move12_if_flag) { move_if_flag(c, 0xC, 0); }
SFA_FUNC(0890203C, move9_if_flag) { move_if_flag(c, 9, 1); }
SFA_FUNC(08909D28, move7_if_flag_9d28) { move_if_flag(c, 7, 1); }

/* (fighter): ticked until the roll may go again; then the strength's bit set, +567 -1, step 0 and,
   unless the screen is frozen, 0x17 forward; ticked. */
SFA_FUNC(0890F2D4, roll_again) {
    gaddr fighter = ARG(0);
    f_0886BB1C(c);
    if (c->r[2] != 0) {
        *B(fighter + F_ROLLS) = (uint8_t)(S8(fighter + F_ROLLS) | (int32_t)(1u << (S8(fighter + F_STRENGTH) & 31)));
        *B(fighter + F_567_MS) = 0xFF;
        if (S8(fighter + F_FREEZE_MS) == 0)
            *H(fighter + 18) = (uint16_t)(S16(fighter + 18) + (*B(fighter + F_FACING) != 0 ? 0x17 : 0xFFE8));
        *B(fighter + F_STEP) = 0;
    }
    ARG(0) = fighter; f_08861848(c);
}

/* (fighter): a move's repeat: until the count is 2 it moves by its speed, slowing by hand; ticked to
   the animation's end, then the count goes up: at 3 the move ends, else step 1 with the second
   animation 0x2E + strength. */
SFA_FUNC(089166B0, repeat_step_166b0) {
    gaddr fighter = ARG(0);
    gaddr count = fighter + F_ROLLS + 4;
    if (S8(count) != 2) {
        uint32_t speed = *W(fighter + F_SPEED_X);
        *W(fighter + 16) += speed;
        *W(fighter + F_SPEED_X) = speed + *W(fighter + F_BRAKE_X);
    }
    if (!(S8(fighter + F_ANIM_ENDED) & 0x80)) { f_08861848(c); return; }
    int32_t n = S8(count) + 1;
    *B(count) = (uint8_t)n;
    if ((int8_t)n == 3) { f_0886469C(c); return; }
    *B(fighter + F_STEP) = 1;
    ARG(0) = fighter; ARG(1) = (uint32_t)(S8(fighter + F_STRENGTH) + 0x2E) & 0xFFFF; f_088616EC(c);
}

/* (fighter): super E for choice 0 with a full gauge and a third allowed: the move 0xE from 1.0.8.2 at
   heavy strength facing the opponent, then it begins. Gives whether. */
SFA_FUNC(0892A634, super_e_start) {
    gaddr fighter = ARG(0);
    int ok = S8(fighter + F_CHOICE) == 0 && S16(fighter + F_GAUGE_MS) >= 144 && allowed(c, f_0886C6EC, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 8, 2);
        *B(fighter + F_PART_STANCE_MS) = 0xE;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        *B(fighter + F_STRENGTH_552) = 2; *B(fighter + F_STRENGTH) = 2; *B(fighter + F_196_MS) = 0; *B(fighter + F_SPECIAL_FLAG) = 0;
        ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_08828C04(c);
    }
    RETURN((uint32_t)ok);
}

/* (fighter): for choice 0 the grab 9 from 1.0.7.0 facing the opponent, +196 - +199 cleared, its +127
   cleared and the opponent's 0x18, +573 0x1C, +777 set; for the others their own. */
SFA_FUNC(0893567C, move9_start_3567c) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0) { ARG(1) = 9; f_08935708(c); return; }
    *B(fighter + F_PART_STANCE_MS) = 9;
    set_state(fighter, 1, 0, 7, 0);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    for (int i = 0; i < 4; i++) *B(fighter + F_196_MS + i) = 0;
    *B(fighter + 127) = 0;
    *B(*W(fighter + F_OPPONENT) + 127) = 0x18;
    *B(fighter + F_GRAB_KIND) = 0x1C;
    *B(fighter + F_GRABBING) = 1;
}

/* (fighter): the move 0x0893D8AC when allowed: on the ground by the command check; in the air by the
   air check, never for choice -1 or while far. Gives whether. */
SFA_FUNC(0893D80C, start_3d8ac_if) {
    gaddr fighter = ARG(0);
    int ok;
    if (S8(fighter + F_AIR) == 0) ok = allowed(c, f_0886BF84, fighter);
    else ok = S8(fighter + F_CHOICE) != -1 && S8(fighter + F_FAR_FLAG) == 0 && allowed(c, f_0886C2B4, fighter);
    if (ok) { ARG(0) = fighter; f_0893D8AC(c); }
    RETURN((uint32_t)ok);
}

/* (fighter): super 0: never with +634; in the air its own; on the ground with both checks the move 0
   from 1.0.8.0 facing the opponent, then it begins. Gives whether. */
SFA_FUNC(0894339C, super_0_start) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_NO_SUPER) != 0) { RETURN(0); return; }
    if (S8(fighter + F_AIR) != 0) { ARG(0) = fighter; f_08943448(c); return; }
    int ok = allowed(c, f_0886C9F0, fighter) && allowed(c, f_0886C7E4, fighter);
    if (ok) {
        set_state(fighter, 1, 0, 8, 0);
        *B(fighter + F_PART_STANCE_MS) = 0;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        ARG(0) = fighter; f_0886DD68(c);
    }
    RETURN((uint32_t)ok);
}

/* (fighter): step 0x13: it turns round and appears 0x160 behind and 0x40 up, in the air, +83 0x48,
   +656 0x1E, the cue 0x210, then 0x0896F514. */
SFA_FUNC(0896B800, reappear_behind) {
    gaddr fighter = ARG(0);
    uint8_t facing = *B(fighter + F_FACING) ^ 1;
    *B(fighter + F_STEP) = 0x13;
    *B(fighter + F_FACING) = facing;
    *B(fighter + F_AIR) = 1;
    *H(fighter + 18) = (uint16_t)(S16(fighter + 18) + (facing != 0 ? -0x160 : 0x160));
    *H(fighter + 22) = (uint16_t)(S16(fighter + 22) + 0x40);
    *B(fighter + 83) = 0x48;
    *B(fighter + F_PICK_656) = 0x1E;
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + 337); ARG(2) = 0x210; f_0887C408(c);
    ARG(0) = fighter; f_0896F514(c);
}

/* (fighter): for choice 0 the grab 6 from 1.0.7.0 at heavy strength standing, facing the opponent, its
   +127 cleared and the opponent's 0x1A with its +573 0x1E, the second animation 7 and +777 set; for the
   others their own. */
SFA_FUNC(08984440, move6_start_84440) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0) { ARG(0) = fighter; f_089844E0(c); return; }
    set_state(fighter, 1, 0, 7, 0);
    *B(fighter + F_PART_STANCE_MS) = 6;
    *B(fighter + F_CROUCHING) = 0;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_STRENGTH) = 2;
    *B(fighter + 127) = 0;
    gaddr other = *W(fighter + F_OPPONENT);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(other + 127) = 0x1A;
    *B(other + F_GRAB_KIND) = 0x1E;
    ARG(0) = fighter; ARG(1) = 7; f_088616EC(c);
    *B(fighter + F_GRABBING) = 1;
}

/* ---- vanishing, entering, attaching and starts by choice ---- */

void f_08821330(Cpu *c);   /* (object): its layer's camera */
void f_088F1E74(Cpu *c);   /* (owner): a pair of objects */
void f_0890E558(Cpu *c);   /* (fighter): the four timed objects */
void f_089140AC(Cpu *c);   /* (fighter): the seven objects */
void f_08982B1C(Cpu *c);   /* (fighter): the five objects */
void f_089815C0(Cpu *c);   /* (object) */
void f_088D3514(Cpu *c);   /* (fighter): the counter's state */
void f_089B760C(Cpu *c); void f_089BDE08(Cpu *c); void f_089C338C(Cpu *c); void f_089CA13C(Cpu *c);   /* the other choices' starts */

/* (fighter): +260 cleared, 0x20 forward, the pair of objects and the second animation 0x2B. */
SFA_FUNC(088F0B94, pair_and_step_forward) {
    gaddr fighter = ARG(0);
    *B(fighter + 260) = 0;
    *H(fighter + 18) = (uint16_t)(S16(fighter + 18) + (*B(fighter + F_FACING) != 0 ? 0x20 : -0x20));
    ARG(0) = fighter; f_088F1E74(c);
    ARG(0) = fighter; ARG(1) = 0x2B; f_088616EC(c);
}

/* (fighter): step 5, hidden: 0x90 further from its own side, 8.0 across with no pull, +108 the camera's
   x, +82 -1, the four timed objects and the cue 0x39. */
SFA_FUNC(0890E400, vanish_with_four) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 5;
    *B(fighter + 1) = 0;
    *H(fighter + 18) = (uint16_t)(S16(fighter + 18) + (S8(fighter + 337) != 0 ? 0x90 : 0xFF70));
    *W(fighter + F_SPEED_X) = 0x80000;
    *W(fighter + F_BRAKE_X) = 0;
    ARG(0) = fighter; f_08821330(c);
    *W(fighter + F_BRAKE_Y) = (uint32_t)(int32_t)S16(c->r[2] + 18);
    *H(fighter + F_TIME_MS) = 0xFFFF;
    ARG(0) = fighter; f_0890E558(c);
    ARG(0) = fighter; ARG(1) = 0x39; f_0886163C(c);
}

/* (fighter): step 8: where it stands kept, 0x20 from its own side, the seven objects, no fall, +10
   cleared, 0x78 frames, the cue 0x24 from its third frame on. */
SFA_FUNC(0890E804, seven_and_wait) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 8;
    *H(fighter + F_ROLLS + 12) = *H(fighter + 18);
    *H(fighter + 18) = (uint16_t)(S16(fighter + 18) + (S8(fighter + 337) != 0 ? 0x20 : 0xFFE0));
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S16(fighter + 18); f_089140AC(c);
    *W(fighter + F_SPEED_Y) = 0;
    *B(fighter + 10) = 0;
    *H(fighter + F_TIME_MS) = 0x78;
    ARG(0) = fighter; ARG(1) = 0x24; f_0886163C(c);
    *W(fighter + 28) += 0x14;
}

/* (fighter): step 0x1B: stopped, +3 cleared, +591 set, the animation marked ended, the camera, then the
   three animations in a row. */
SFA_FUNC(0892540C, three_in_a_row_start) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 0x1B;
    *W(fighter + F_SPEED_X) = 0;
    *B(fighter + 3) = 0;
    *B(fighter + 591) = 1;
    *B(fighter + F_ANIM_ENDED) = 0xFF;
    ARG(0) = fighter; ARG(1) = 0xFFFFFFFFu; f_08821330(c);
    ARG(0) = fighter; f_0892545C(c);
}

/* (fighter): when a grab is allowed, the grab 9. Gives 0 when it started, else 1. */
SFA_FUNC(08935630, start_3567c_if) {
    gaddr fighter = ARG(0);
    if (!allowed(c, f_0886C380, fighter)) { RETURN(1); return; }
    ARG(0) = fighter; f_0893567C(c);
    RETURN(0);
}

/* (fighter): when a grab is allowed, the grab 6. Gives whether. */
SFA_FUNC(089843F8, start_84440_if) {
    gaddr fighter = ARG(0);
    if (!allowed(c, f_0886C380, fighter)) { RETURN(0); return; }
    ARG(0) = fighter; f_08984440(c);
    RETURN(1);
}

/* (fighter): the next step: +108 where it stands, placed against the camera (0x30 before it from the
   first side, 0x1B0 past it from the second), 2.0 across with no pull, +10 cleared, the five objects
   and the animation 0x1F. */
SFA_FUNC(0897AA50, five_and_enter) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    *W(fighter + F_BRAKE_Y) = *W(fighter + 16);
    ARG(0) = fighter; f_08821330(c);
    int32_t base = S16(c->r[2] + 18);
    *H(fighter + 18) = (uint16_t)(S8(fighter + 337) != 0 ? base + 0x1B0 : base - 0x30);
    *W(fighter + F_SPEED_X) = 0x20000;
    *W(fighter + F_BRAKE_X) = 0;
    *B(fighter + 10) = 0;
    ARG(0) = fighter; f_08982B1C(c);
    ARG(0) = fighter; ARG(1) = 0x1F; f_08861674(c);
}

/* (object, fighter): its next part, 0x089815C0 with it, the fighter its +92 and the fighter's repeat
   count -1. */
SFA_FUNC(0898147C, attach_to_fighter) {
    gaddr o = ARG(0), f = ARG(1);
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    ARG(0) = o; f_089815C0(c);
    *W(o + 92) = f;
    *B(f + F_ROLLS + 4) = 0xFF;
}

/* (fighter): for choice 0 the move `move` at `strength` facing the opponent, +777 set, the counter's
   state and the second animation `anim`; the other choices their own start. */
static void move_start_by_choice(Cpu *c, GuestFunc others, uint8_t move, uint8_t strength, uint32_t anim) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0) { ARG(0) = fighter; others(c); return; }
    *B(fighter + F_PART_STANCE_MS) = move;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_STRENGTH) = strength;
    *B(fighter + F_GRABBING) = 1;
    ARG(0) = fighter; ARG(1) = strength == 2 ? 2u : (uint32_t)(int32_t)S8(fighter + F_TOWARDS); f_088D3514(c);
    ARG(0) = fighter; ARG(1) = anim; f_088616EC(c);
}
SFA_FUNC(089B75A0, move_start_by_choice_b75a0) { move_start_by_choice(c, f_089B760C, 8, 1, 0x2C); }
SFA_FUNC(089BDD9C, move_start_by_choice_bdd9c) { move_start_by_choice(c, f_089BDE08, 9, 1, 0x44); }
SFA_FUNC(089C3320, move_start_by_choice_c3320) { move_start_by_choice(c, f_089C338C, 0xA, 1, 0x28); }
SFA_FUNC(089CA0CC, move_start_by_choice_ca0cc) { move_start_by_choice(c, f_089CA13C, 0xC, 2, 0x3F); }


void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D3180(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3A64(Cpu *c);
void f_08902528(Cpu *c);
void f_0894CC44(Cpu *c);
void f_0894D0EC(Cpu *c);
void f_0894D408(Cpu *c);

static void tail_3a64_1c(Cpu *c, uint32_t back) {
    ARG(0) = c->r[16]; ARG(1) = 0x1C;
    c->r[31] = back; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 passes (`any_set`: is clear; otherwise: is not above zero) and its
   +366 is at least `least`, else 0 (a1 and a0 left as the original leaves them). */
static void fighter_ready(Cpu *c, int any_set, int32_t least) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (any_set ? c->r[5] != 0 : (int32_t)c->r[5] > 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)S16(f + 366) < least;
    c->r[2] = ARG(0) == 0;
}

/* (obj): its +7 one up (left in a2), then 0x088616EC on (obj, 0) (0x20 frame). */
static void up_7_then_616ec(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = back; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is clear and its +366, as an unsigned half-word, is at least 48. */
static void fighter_ready_u48(Cpu *c) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)(uint32_t)*H(f + 366) < 48;
    c->r[2] = ARG(0) == 0;
}

/* (fighter): 1 when its +386 is clear and its +366 (unsigned) is at least 144 or 48. */
static void fighter_ready_u(Cpu *c, int32_t least) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)(uint32_t)*H(f + 366) < least;
    c->r[2] = ARG(0) == 0;
}

/* Ends of routines with s0, s1 kept (0x20 frame): s0's +7 = step, then 0x0886CA2C (s0, n) and
   0x08861674 (s0, m). */
static void tail_step_ca2c_61674(Cpu *c, uint32_t step, uint32_t n, uint32_t m, uint32_t back) {
    ARG(0) = step;
    *B(c->r[16] + 7) = (uint8_t)step;
    ARG(0) = c->r[16]; ARG(1) = n;
    c->r[31] = back; f_0886CA2C(c);
    ARG(0) = c->r[16]; ARG(1) = m;
    c->r[31] = back + 12; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): by its +75: below zero (landed), the bytes at `a` and `b` (when given) cleared and
   0x0886469C; otherwise 0x08861848 (0x20 frame). */
static void land_or_go(Cpu *c, uint32_t a, uint32_t b, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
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
    c->r[16] = ARG(0);
    c->r[31] = back; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = back + 20; landed(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Ends of routines with s0, s1 kept (0x20 frame): 0x088D3A64 on (s0, near or far by its +508). */
static void tail_3a64_by_508_below(Cpu *c, int32_t below, uint32_t near, uint32_t far, uint32_t back) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < below;
    ARG(1) = c->r[5] != 0 ? near : far;
    ARG(0) = c->r[16];
    c->r[31] = back; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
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
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
static void landed_turn(Cpu *c, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = back_land; f_0886469C(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is not below zero and its +536 is clear, else 0. Two copies. */
SFA_FUNC(08902400, fighter_free_a) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)ARG(1) < 0) return;
    ARG(0) = *B(f + 536);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* The end of a routine with s0, s1 kept (0x20 frame): 0x0894CC44 on (s0, 0x13), then 0x0894D408
   on s0. */
SFA_FUNC(0894D13C, tail_cc44_13_then_d408) {
    ARG(0) = c->r[16]; ARG(1) = 0x13;
    f_0894CC44(c);
    ARG(0) = c->r[16];
    f_0894D408(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): when its +366 is at least 48, its +836 is cleared and 1 returned, else 0. */
SFA_FUNC(0898A964, fighter_clear_836_at_48) {
    ARG(1) = (int32_t)S16(ARG(0) + 366) < 48;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    *W(ARG(0) + 836) = 0;
    c->r[2] = 1;
}

SFA_FUNC(089C3910, tail_3a64_1c_c) { tail_3a64_1c(c, 0x089C391Cu); }

SFA_FUNC(089C8F2C, tail_828_down) {
    ARG(0) -= 1;
    *W(c->r[16] + 828) = ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

SFA_FUNC(089024AC, fighter_ready_48_d) { fighter_ready(c, 1, 48); }

SFA_FUNC(089024D8, fighter_ready_48_e) { fighter_ready(c, 1, 48); }

SFA_FUNC(08902480, fighter_ready_48_up) { fighter_ready(c, 0, 48); }

/* (obj): the 20 words from +0x350 cleared (left: a0 = 20, a1 past them, a2 = 0). */
SFA_FUNC(089238A8, clear_20_words_350) {
    gaddr p = ARG(0) + 0x350;
    for (int i = 0; i < 20; i++, p += 4) *W(p) = 0;
    ARG(0) = 20; ARG(1) = p; ARG(2) = 0;
}

/* The end of a routine with s0..s2 kept (0x20 frame): 0x0894CC44 on (s0, 0x11), then 0x0894D0EC
   on s0. */
SFA_FUNC(0894D44C, tail_cc44_11_then_d0ec) {
    ARG(0) = c->r[16]; ARG(1) = 0x11;
    f_0894CC44(c);
    ARG(0) = c->r[16];
    f_0894D0EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is not below zero and its +366 is at least 144, else 0. */
SFA_FUNC(089635D4, fighter_ready_144_free) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)ARG(1) < 0) return;
    ARG(0) = (int32_t)S16(f + 366) < 144;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

SFA_FUNC(089A4FF0, up_7_then_616ec_g) { up_7_then_616ec(c, 0x089A500Cu); }

/* (fighter): 1 when its +251 is set or its +542 is clear; else 0. */
SFA_FUNC(0896CB6C, fighter_251_or_not_542) {
    ARG(1) = (uint32_t)S8(ARG(0) + 251);
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 542);
        if (ARG(0) != 0) { c->r[2] = 0; return; }
    }
    c->r[2] = 1;
}

/* (obj, target): the target's +20 moved by the object's +100, which then grows by its +108. */
SFA_FUNC(089A4D58, move_other_by_speed) {
    ARG(3) = *W(ARG(0) + 100);
    ARG(2) = *W(ARG(1) + 20) + ARG(3);
    *W(ARG(1) + 20) = ARG(2);
    ARG(1) = *W(ARG(0) + 100);
    ARG(2) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 100) = ARG(1);
}

SFA_FUNC(0893597C, fighter_ready_u48_a) { fighter_ready_u48(c); }

SFA_FUNC(0896CBB0, fighter_ready_u48_c) { fighter_ready_u(c, 48); }

/* The round's flags: any of the round state's (0x092E1228) +13 and +14 and the byte 0x08E75936. */
SFA_FUNC(089870B0, round_any_pause) {
    ARG(1) = (uint32_t)S8(0x092E1228u + 13);
    ARG(0) = (uint32_t)S8(0x092E1228u + 14);
    c->r[2] = ARG(1) | ARG(0);
    ARG(0) = (uint32_t)S8(0x08E75910u + 38);
    c->r[2] |= ARG(0);
}

/* (fighter): 1 when its +251 is set; otherwise when its +254 is set, its +836 becomes 1 and 1 is
   returned; else 0. */
SFA_FUNC(0898A8C8, fighter_251_or_254_mark) {
    ARG(1) = (uint32_t)S8(ARG(0) + 251);
    if (ARG(1) != 0) { c->r[2] = 1; return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 254);
    c->r[2] = 1;
    if (ARG(1) == 0) { c->r[2] = 0; return; }
    *W(ARG(0) + 836) = 1;
}

/* (fighter): 1 when its +386 is 1 and its +366 is at least 48, then its +836 is cleared; else 0. */
SFA_FUNC(0898A904, fighter_is_1_at_48_clear_836) {
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    c->r[2] = 1;
    if (ARG(1) == 1) {
        ARG(1) = (int32_t)S16(ARG(0) + 366) < 48;
        if (ARG(1) == 0) { *W(ARG(0) + 836) = 0; return; }
    }
    c->r[2] = 0;
}

/* (fighter): 1 when its +386 is clear and its +366 is at least 48, then its +836 is cleared; else 0. */
SFA_FUNC(0898A934, fighter_ready_clear_836) {
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    if (ARG(1) == 0) {
        ARG(1) = (int32_t)S16(ARG(0) + 366) < 48;
        if (ARG(1) == 0) { *W(ARG(0) + 836) = 0; c->r[2] = 1; return; }
    }
    c->r[2] = 0;
}

/* The end of a routine with the object in s0 (0x20 frame): +96 = 0x40000, then 0x088D3180 (it) and
   0x088D3A64 (it, 0x1F). */
SFA_FUNC(089C374C, tail_96_then_3180_3a64) {
    ARG(0) = 0x40000;
    *W(c->r[16] + 96) = 0x40000;
    ARG(0) = c->r[16];
    f_088D3180(c);
    ARG(0) = c->r[16]; ARG(1) = 0x1F;
    f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088EE3D0, tail_step_2_ca2c) { tail_step_ca2c_61674(c, 2, 1, 0x1E, 0x088EE3E4u); }

SFA_FUNC(088EE438, tail_step_3_ca2c) { tail_step_ca2c_61674(c, 3, 2, 0x21, 0x088EE44Cu); }

/* (obj): its +7 becomes 8 when its owner's (+92) +100 is above zero; then 0x08861848 (0x20 frame). */
SFA_FUNC(08929FA4, step_8_if_owner_rising) {
    c->r[29] -= 0x20;
    ARG(1) = *W(*W(ARG(0) + 92) + 100);
    *W(c->r[29] + 16) = c->r[31];
    int up = (int32_t)ARG(1) > 0;
    ARG(1) = 8;
    if (up) *B(ARG(0) + 7) = 8;
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is not 1 and its +366 (unsigned) is at least 48, else 0. */
SFA_FUNC(089359AC, fighter_not_1_at_u48) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (ARG(1) != 1) {
        ARG(0) = (int32_t)(uint32_t)*H(f + 366) < 48;
        if (ARG(0) == 0) return;
    }
    c->r[2] = 0;
}

/* (fighter): 0 when its +386 is below zero; else 1 when its +251 is set, or whether its +254 is
   above zero. */
SFA_FUNC(089359E0, fighter_251_or_254_up) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)ARG(1) < 0) return;
    ARG(2) = (uint32_t)S8(f + 251);
    ARG(1) = 1;
    if (ARG(2) == 0) ARG(1) = (int32_t)S8(f + 254) > 0;
    c->r[2] = ARG(1);
}

/* (fighter): 1 when its +386 is not below zero, its +366 is at least 48 and its +536 is clear. */
SFA_FUNC(08963564, fighter_free_48_536) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)ARG(1) < 0) return;
    ARG(1) = (int32_t)S16(f + 366) < 48;
    if (ARG(1) != 0) return;
    ARG(0) = *B(f + 536);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +7 = 7, then 0x08861674 (s0, 0x20). */
SFA_FUNC(0899E5F4, tail_step_7_then_61674) {
    *B(c->r[16] + 7) = 7;
    ARG(1) = 0x20; ARG(0) = c->r[16];
    f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its +7 one up, then speeds: +96 = 0x20000, +100 = 0x78000, +104 = 0, +108 = -0x6000. */
SFA_FUNC(0890AD18, obj_launch) {
    gaddr o = ARG(0);
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1u);
    *W(o + 96) = 0x20000;
    *W(o + 100) = 0x78000;
    *W(o + 104) = 0;
    *W(o + 108) = 0xFFFFA000u;
}

SFA_FUNC(08922CB0, land_or_go_235) { land_or_go(c, 235, 0, 0x08922CCCu, 0x08922CE0u); }

SFA_FUNC(08935940, fighter_free_251_or_not_542_d) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if ((int32_t)ARG(1) < 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(f + 251);
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S8(f + 542);
        if (ARG(0) != 0) { c->r[2] = 0; return; }
    }
    c->r[2] = 1;
}

/* (fighter): its +7 one up when its +77 is set, then 0x08861848 (0x20 frame). */
SFA_FUNC(0893C748, step_7_up_if_77_then_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0896BE28, go_then_469c_b) { go_then_if_landed(c, f_0886469C, 0x0896BE3Cu); }

SFA_FUNC(08985D98, step_7_up_unless_77_then_61848_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its +237 and +7 cleared; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08985F4C, landed_clear_237_7_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        *B(ARG(0) + 237) = 0;
        *B(ARG(0) + 7) = 0;
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, +235 cleared, +262 = 1, then 0x088616EC on (fighter, 0x39) (0x20 frame). */
SFA_FUNC(08986BD0, step_up_262_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 1;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 262) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x39;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089BAC38, tail_land_reset_a) { tail_land_reset(c, f_088D36D0, f_088D2DBC, 0x089BAC44u); }

/* The end of a routine with the object in s0 (0x20 frame): 0x088616EC (it, 0x15), then +644 = 2,
   +262 = 1, +82 = -1. */
SFA_FUNC(089C1B74, tail_616ec_15_flags) {
    ARG(0) = c->r[16]; ARG(1) = 0x15;
    f_088616EC(c);
    *B(c->r[16] + 644) = 2;
    ARG(0) = 1; ARG(1) = 0xFFFFFFFFu;
    *B(c->r[16] + 262) = 1;
    *H(c->r[16] + 82) = 0xFFFF;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +193 from the low two bits of +290: left cleared when both are set, 2 when bit 1
   is, 1 otherwise; 1 returned. */
SFA_FUNC(08902398, fighter_193_from_290) {
    ARG(1) = *H(ARG(0) + 290);
    *B(ARG(0) + 193) = 0;
    ARG(2) = ARG(1) & 3;
    c->r[2] = 1;
    if (ARG(2) == 3) return;
    ARG(1) &= 2;
    int bit1 = ARG(1) != 0;
    *B(ARG(0) + 193) = bit1 ? 2 : 1;
}

/* (fighter): with bit 7 of its +75 (landed), +108 cleared and 0x0886469C; otherwise 0x08861848
   (0x20 frame). */
SFA_FUNC(0890E518, landed_clear_108_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) != 0) {
        *W(ARG(0) + 108) = 0;
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886469C with bit 7 of its +75 (landed), else 0x08861848 (0x20 frame). */
SFA_FUNC(08915E8C, landed_469c_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { f_08861848(c); }
    else { f_0886469C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, +7 = 2 and 0x0886B144 (fighter, 0x43); otherwise 0x08861848 (0x20
   frame). */
SFA_FUNC(089174D4, step_2_b144_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int set = ARG(1) != 0;
    ARG(1) = 2;
    if (set) {
        *B(ARG(0) + 7) = 2;
        ARG(1) = 0x43;
        f_0886B144(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): +7 = 2, +96 = 0x90000, +104 = -0x9000,
   then 0x08861674 (s0, 0x1E). */
SFA_FUNC(0896C238, tail_step_2_launch_then_61674) {
    *B(c->r[16] + 7) = 2;
    *W(c->r[16] + 96) = 0x90000;
    *W(c->r[16] + 104) = 0xFFFF7000u;
    ARG(0) = c->r[16]; ARG(1) = 0x1E;
    f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +73 cleared, and its +7 one up when its +77 has bit 7; then 0x08861848 (0x20
   frame). */
SFA_FUNC(08989C7C, clear_73_step_up_if_77_then_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    *B(ARG(0) + 73) = 0;
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): steps +4..+7 set to (1, 0, 7, 3), +236 = 5, +836 cleared, +235 = 1. */
SFA_FUNC(0898A310, fighter_steps_1073_5) {
    gaddr f = ARG(0);
    *B(f + 4) = 1; *B(f + 5) = 0; *B(f + 6) = 7;
    *B(f + 7) = 3;
    *B(f + 236) = 5;
    *W(f + 836) = 0;
    *B(f + 235) = 1;
}

/* (fighter): 0x0886DEC8 when its +76 is set; otherwise its +20 takes +132 << 16 and 0x0886DDCC
   (0x20 frame). */
SFA_FUNC(089A5304, by_76_place_132) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(2) = (uint32_t)S16(ARG(0) + 132) << 16;
        *W(ARG(0) + 20) = ARG(2);
        f_0886DDCC(c);
    } else {
        f_0886DEC8(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089C357C, tail_3a64_by_508_48c) { tail_3a64_by_508_below(c, 48, 6, 7, 0x089C3620u); }

/* The end of a routine with s0, s1 kept (0x20 frame): s0's steps (1, 0, 7, 0), +236 = a0, +235 =
   s1, then 0x08902528 on it. */
SFA_FUNC(08901814, tail_steps_then_02528) {
    gaddr o = c->r[16];
    *B(o + 4) = 1; *B(o + 5) = 0;
    c->r[5] = 7;
    *B(o + 6) = 7; *B(o + 7) = 0;
    *B(o + 236) = (uint8_t)ARG(0);
    *B(o + 235) = (uint8_t)c->r[17];
    ARG(0) = o;
    f_08902528(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08923570, landed_turn_h) { landed_turn(c, 0x08923594u, 0x089235A8u); }



void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08987440(Cpu *c);
void f_08994C34(Cpu *c);
void f_089A648C(Cpu *c);

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and `landed`; otherwise 0x08861848
   (0x20 frame). */
static void landed_turn_then(Cpu *c, GuestFn landed, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = back_land; landed(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame,
   s0). Three copies. */
static void by_62004_c614(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = back + 16; f_08861848(c); }
    else {
        c->r[31] = back + 32; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = back + 40; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 7, +73, +262, +16 and +20 cleared, +22 takes +132, then 0x088616EC (fighter,
   0x26) (0x20 frame). */
SFA_FUNC(08938C40, step_7_ground_then_616ec) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 7;
    *B(ARG(0) + 73) = 0;
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    *H(ARG(0) + 20) = 0;
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *B(ARG(0) + 262) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x26;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): steps (1, 0, 5, 0), then 0x0886CA2C (s0,
   2) and 0x08861674 (s0, 0x30). */
SFA_FUNC(0893CA14, tail_steps_105_ca2c_61674) {
    gaddr o = c->r[16];
    *B(o + 4) = 1; *B(o + 5) = 0;
    ARG(0) = 5;
    *B(o + 6) = 5; *B(o + 7) = 0;
    ARG(0) = o; ARG(1) = 2;
    f_0886CA2C(c);
    ARG(0) = c->r[16]; ARG(1) = 0x30;
    f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08861848, then 0x0886469C when bit 7 of the byte +1 of its +28 record is set (0x20
   frame, s0). */
SFA_FUNC(0896BD68, go_then_469c_by_28) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(*W(c->r[16] + 28) + 1) & 0x80u;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0896C17C, mark_696_then_step_dda4) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 696) = 1;
    ARG(2) = 0x08A8DDA4u;
    ARG(1) = *W((ARG(1) << 2) + 0x08A8DDA4u);
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, speeds cleared but +108 = -0x4800, then 0x088616EC (fighter, 0x20)
   (0x20 frame). */
SFA_FUNC(08985514, step_up_fall_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(ARG(0) + 104) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *W(ARG(0) + 100) = 0;
    ARG(1) = 0xFFFFB800u;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 108) = 0xFFFFB800u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x20;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then its +7 one up when its +77 is set (0x20 frame, s0). */
SFA_FUNC(08986090, go_then_step_up_if_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): a pending push at +76 is applied to +18 the way +11 faces (back when clear), then cleared. */
SFA_FUNC(08989CF4, obj_apply_push_76_b) {
    ARG(2) = (uint32_t)S8(ARG(0) + 76);
    if (ARG(2) == 0) return;
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = ARG(3) != 0 ? ARG(1) + ARG(2) : ARG(1) - ARG(2);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    *B(ARG(0) + 76) = 0;
}

/* (obj): knocked back away from where it faces: +96 = 0x38000 and +104 = -0x1800 when its +11 is
   set, else +96 = -0x38000 and +104 = 0x1800. */
SFA_FUNC(0898BCDC, obj_knock_back) {
    ARG(1) = *B(ARG(0) + 11);
    if (ARG(1) == 0) {
        ARG(1) = 0xFFFC8000u; ARG(2) = 0x1800;
    } else {
        ARG(1) = 0x38000; ARG(2) = 0xFFFFE800u;
    }
    *W(ARG(0) + 96) = ARG(1);
    *W(ARG(0) + 104) = ARG(2);
}

/* The end of a routine with the object in s0 (0x20 frame): steps (1, 0, 7, 0), +236 = 9, +235 = a0,
   then 0x08994C34 on it. */
SFA_FUNC(08993ED0, tail_steps_9_then_94c34) {
    gaddr o = c->r[16];
    *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 7; *B(o + 7) = 0;
    c->r[5] = 9;
    *B(o + 236) = 9;
    *B(o + 235) = (uint8_t)ARG(0);
    ARG(0) = o;
    f_08994C34(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0899E9C4, obj_apply_push_76_c) {
    ARG(2) = (uint32_t)S8(ARG(0) + 76);
    if (ARG(2) == 0) return;
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = ARG(3) != 0 ? ARG(1) + ARG(2) : ARG(1) - ARG(2);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    *B(ARG(0) + 76) = 0;
}

SFA_FUNC(089A51C0, landed_turn_l) { landed_turn_then(c, f_0886469C, 0x089A51E4u, 0x089A51F8u); }

/* (fighter): its +7 one up, 0x088616EC (fighter, 4), then +262 = 1 (0x20 frame, s0). */
SFA_FUNC(089BABB4, step_up_616ec_4_then_262) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 4;
    f_088616EC(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004, then its +7 one up while its +100 is below zero, then 0x08861848 (0x20
   frame, s0). */
SFA_FUNC(08906088, step_up_if_falling_then_go) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0891762C, by_62004_c614_b) { by_62004_c614(c, 0x08917640u); }

/* (fighter): its +82 count one down; below zero its +7 one up and 0x088616EC (fighter, 0x13) (0x20
   frame). */
SFA_FUNC(0890E888, count_82_then_step_up_616ec) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        ARG(1) = 0x13;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its +7 one up and 0x088616EC (fighter, 0x1A); otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(08922C68, landed_step_up_616ec_1a) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        ARG(1) = 0x1A;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        f_088616EC(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then once landed (+75 below zero) its owner's (+92) +543 = 5 and 0x0886469C
   (0x20 frame, s0). */
SFA_FUNC(08931DAC, go_then_landed_owner_543) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *W(c->r[16] + 92);
        ARG(1) = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = c->r[16]; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then with bit 7 of its +75 (landed) 0x088616EC (fighter, 0x15) and +7 =
   12 (0x20 frame, s0). */
SFA_FUNC(0897AE10, go_then_landed7_616ec_step_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80u;
    int landed = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (landed) {
        ARG(1) = 0x15;
        f_088616EC(c);
        ARG(0) = 12;
        *B(c->r[16] + 7) = 12;
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then with bit 7 of its +75 (landed) +7 = 13 and +82 = 31 (0x20 frame, s0). */
SFA_FUNC(0897AE54, go_then_landed7_step_13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80u;
    int landed = ARG(0) != 0;
    ARG(0) = 13;
    if (landed) {
        ARG(1) = 0x1F;
        *B(c->r[16] + 7) = 13;
        *H(c->r[16] + 82) = 0x1F;
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08987440, its +7 one up while its +100 is below zero, then 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(08985070, f7440_step_up_if_falling) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08987440(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, speeds +96 = 0x30000, +100 and +104 = 0, +108 = -0x4800, then 0x088616EC
   (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(08985594, step_up_hop_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 0x30000;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *W(ARG(0) + 96) = 0x30000;
    *W(ARG(0) + 100) = 0;
    ARG(1) = 0xFFFFB800u;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 108) = 0xFFFFB800u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x1F;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 7, speeds cleared but +108 = -0xB000, +38 cleared, then 0x0886163C (fighter, 0x21)
   (0x20 frame). */
SFA_FUNC(089870D8, step_7_fall_then_6163c) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 7;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 96) = 0;
    *H(ARG(0) + 38) = 0;
    ARG(1) = 0xFFFF5000u;
    *W(ARG(0) + 108) = 0xFFFF5000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x21;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): steps (1, 0, 7, 0), +236 = 5, +235 = a0,
   +196 cleared, then 0x089A648C on it. */
SFA_FUNC(089A5C00, tail_steps_5_then_a648c) {
    gaddr o = c->r[16];
    *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 7; *B(o + 7) = 0;
    c->r[5] = 5;
    *B(o + 236) = 5;
    *B(o + 235) = (uint8_t)ARG(0);
    *B(o + 196) = 0;
    ARG(0) = o;
    f_089A648C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, then once landed (+75 below zero) it turns round and 0x0886469C (0x20 frame,
   s0). */
SFA_FUNC(089BB0AC, d3ec0_then_landed_turn) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 11) ^ 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08880568(Cpu *c);
void f_08949EB4(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when bit 7 of its byte +o is set, +7 one up and 0x0886163C (fighter, k); else 0x08861848
 * (0x20 frame). */
static void up_by_bit7(Cpu *c, int o, int s8, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = s8 ? (uint32_t)S8(ARG(0) + o) : *B(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = b2; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[5] = k;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = b1; f_0886163C(c);
    frame_out(c);
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is set, +7 one up, +73 = 1 and +0x33C cleared; then 0x08861848 (0x20 frame). */
SFA_FUNC(0890AFFC, if_77_up_73) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
        ARG(1) = ARG(0) + 0x334;
        *B(ARG(1) + 8) = 0;
    }
    f_08861848(c);
    frame_out(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): steps 1, 0, 5, 0, 0x0886CA2C (s0, 2),
 * then 0x08861674 (s0, 0x31 + its +194). */
SFA_FUNC(0893CC40, tail_steps_1_0_5) {
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 5;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 5;
    *B(c->r[16] + 7) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 2;
    f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x31) & 0xFFFF;
    f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861674 (fighter, twice its +194), or 0x1F for the second kind (+194 = 1) when the
 * low bits of +290 are set (0x20 frame). */
SFA_FUNC(0896BFF8, f61674_by_194) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    ARG(2) = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == ARG(2)) {
        ARG(2) = *H(ARG(0) + 290) & 3u;
        ARG(1) += ARG(1);
        if (ARG(2) != 0) {
            ARG(1) = 0x1F;
            f_08861674(c);
            frame_out(c);
            return;
        }
    } else ARG(1) += ARG(1);
    ARG(1) &= 0xFFFF;
    f_08861674(c);
    frame_out(c);
}

SFA_FUNC(0897AD44, up_by_75_high_2) { up_by_bit7(c, 75, 1, 2, 0x0897AD70u, 0x0897AD84u); }

/* (fighter): +7 one up, thrown back (speeds -0x10000, 0x60000, 0, -0x4800), then 0x088616EC (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(08985550, up_thrown_back) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 0xFFFF0000u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *W(ARG(0) + 96) = 0xFFFF0000u;
    *W(ARG(0) + 100) = 0x60000;
    ARG(1) = 0xFFFFB800u;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 108) = 0xFFFFB800u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x1F;
    f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848, then unless its +77 is set, +7 one up and +591, +237 cleared (0x20 frame). */
SFA_FUNC(08985A90, f61848_unless_77_clear) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 591) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0;
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, 0x64); then 0x08861848 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(0890F404, if_77_up_64_then_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x64;
        f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, it turns round (+11), +0x334 cleared and 0x0886469C; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0890F454, turn_by_75_high) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { f_08861848(c); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 11) ^ 1u;
    ARG(2) = ARG(0) + 0x334;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *B(ARG(2)) = 0;
    f_0886469C(c);
    frame_out(c);
}

/* (fighter): +77 and +656 cleared when +77 is set; then 0x0886469C when +75 is below zero, else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08922E98, clear_77_then_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { *B(ARG(0) + 77) = 0; *B(ARG(0) + 656) = 0; }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); }
    else { f_08861848(c); }
    frame_out(c);
}

/* (fighter): as 0x088F6568, with +656 also cleared. */
SFA_FUNC(08924E08, restart_by_75_656) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int below = (int32_t)ARG(1) < 0;
    ARG(1) = 1;
    if (!below) { f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 656) = 0;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out(c);
}

/* (fighter): step 9, 0x08880568, +702 = -1, +82 = 120, then 0x08861724 (fighter, 0x1A) (0x20 frame). */
SFA_FUNC(08929FD4, step_9_then_1724) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 9;
    *B(c->r[16] + 7) = 9;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08880568(c);
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] = 0x78;
    *B(c->r[16] + 702) = 0xFF;
    *H(c->r[16] + 82) = 0x78;
    ARG(0) = c->r[16];
    c->r[5] = 0x1A;
    f_08861724(c);
    frame_s0_out(c);
}

/* (fighter): when +75 is below zero, +7 one up, +73 = 1 and 0x088616EC (fighter, 0x25); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08938C7C, up_73_by_75_then_16ec) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 73) = 1;
    ARG(1) = 0x25;
    f_088616EC(c);
    frame_out(c);
}

/* (fighter): its count at +0x52 (a byte) one down; when out 0x0886469C, else 0x08861848 (0x20 frame). */
SFA_FUNC(0893CE1C, count_52_then_469c) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08861848(c); }
    else { f_0886469C(c); }
    frame_out(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): steps 1, 0, 8, 0, +236 = 7,
 * facing (+11) from +697, +235 = a0, then 0x08949EB4. */
SFA_FUNC(08949070, tail_steps_1_0_8) {
    c->r[5] = 1;
    *B(c->r[16] + 4) = 1;
    c->r[5] = 8;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 8;
    *B(c->r[16] + 7) = 0;
    c->r[5] = 7;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 236) = 7;
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    *B(c->r[16] + 235) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    f_08949EB4(c);
    tail_s0_s1(c);
}

/* (fighter): when its +77 is set, step 1, +100 = 0x20000 and 0x0886B144 (fighter, 0x28); then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089A52B8, if_77_step_1_rise) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 7) = 1;
        ARG(0) = 0x20000;
        *W(c->r[16] + 100) = 0x20000;
        ARG(0) = c->r[16];
        c->r[5] = 0x28;
        f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c);
void f_0896F5F8(Cpu *c);
void f_08987404(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails444(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when 0x08862004 says so, +73 cleared, y (+20) its floor (+132) and 0x0886469C; else
 * 0x08861848 (0x20 frame). */
static void land_if_62004_at(Cpu *c, uint32_t b0, uint32_t b_else, uint32_t b_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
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

/* (fighter): when bit 7 of its +75 is set, +7 one up, turned round (+11) and 0x088616EC (fighter, 0x1F);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(08915C90, turn_up_by_75_high) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { f_08861848(c); frame_out_tails444(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) ^ 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(1) = 0x1F;
    f_088616EC(c);
    frame_out_tails444(c);
}

/* (fighter): unless +373 is set, when the stick (low two bits of +290) is pushed, x (+16) moved
 * 0x40000 forward (bit 1) or back, the other way when facing (+11). */
SFA_FUNC(08922BC0, fighter_walk_by_stick) {
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    if (ARG(1) != 0) return;
    ARG(1) = *H(ARG(0) + 290);
    ARG(2) = ARG(1) & 3;
    int none = ARG(2) == 0;
    ARG(2) = ARG(1) & 2;
    if (none) return;
    ARG(1) = ARG(2) == 0 ? 0x40000 : 0xFFFC0000u;
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = ARG(3) != 0 ? 0 - ARG(1) : ARG(1);
    ARG(1) = *W(ARG(0) + 16) + ARG(2);
    *W(ARG(0) + 16) = ARG(1);
}

/* (fighter): when 0x08862004 says so, y (+22) its floor (+132), 0x0887C614, +73 and +20 cleared and
 * 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(08923740, land_c614_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) = c->r[16];
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        f_0887C614(c);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails444(c);
}

/* (fighter, n): 0x08861674 (fighter, n + 0x12, 0x18 when +78 is set, 3 more when +193 is) (0x20 frame). */
SFA_FUNC(08942FDC, f61674_by_78_193) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(1) & 0xFF;
    ARG(3) = (uint32_t)S8(ARG(0) + 78);
    ARG(1) = 0x12;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) != 0) ARG(1) = 0x18;
    ARG(3) = (uint32_t)S8(ARG(0) + 193);
    if (ARG(3) == 0) ARG(1) += ARG(2);
    else ARG(1) = (uint32_t)(int32_t)(int16_t)(ARG(1) + 3) + ARG(2);
    ARG(1) &= 0xFFFF;
    f_08861674(c);
    frame_out_tails444(c);
}

/* (fighter): when +75 is below zero 0x08864740; else 0x0896F5F8 when its +77 is set, then 0x08861848 (0x20 frame). */
SFA_FUNC(0896C298, f5f8_or_4740_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; f_08864740(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0896F5F8(c); }
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails444(c);
}

/* (fighter): 0x08987404, then 0x08861848 while it is more than 32 above its floor (+132 - 32 below
 * y +22), else 0x0886469C (0x20 frame). */
SFA_FUNC(08986FB0, f7404_then_by_height) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08987404(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)(ARG(0) - 32) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08861848(c); }
    else { ARG(0) = c->r[16]; f_0886469C(c); }
    frame_s0_out_tails444(c);
}

/* (fighter): facing (+11) from +697, 0x0887C408 (fighter, +337, 0x20A), +236 = 9, step 6, +38 cleared (0x20 frame). */
SFA_FUNC(08987064, face_c408_20a_step_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0x20A;
    f_0887C408(c);
    ARG(0) = 9;
    c->r[5] = 6;
    *B(c->r[16] + 236) = 9;
    *B(c->r[16] + 7) = 6;
    *H(c->r[16] + 38) = 0;
    frame_s0_out_tails444(c);
}

/* (fighter): 0x08862004; when its +100 is below zero, +7 one up and x speeds (+96, +104) cleared;
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0898BED0, stop_x_when_falling) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 104) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0;
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails444(c);
}

SFA_FUNC(089A5264, land_if_62004_i) { land_if_62004_at(c, 0x089A5278u, 0x089A52A8u, 0x089A5298u); }



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_08877258(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0890CC04(Cpu *c);
void f_0890CC44(Cpu *c);
void f_08936178(Cpu *c);
void f_089363D0(Cpu *c);
void f_089376A8(Cpu *c);
void f_08987440(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is not below zero; else whether its steps are 1, 1, 2, 0. */
static void steps_1_1_2_0_leaf(Cpu *c) {
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    c->r[5] = 1;
    if ((int32_t)c->r[6] >= 0) { c->r[2] = 1; return; }
    c->r[6] = *B(ARG(0) + 4);
    c->r[2] = 0;
    if (c->r[6] != c->r[5]) return;
    c->r[6] = *B(ARG(0) + 5);
    if (c->r[6] != c->r[5]) return;
    c->r[5] = *B(ARG(0) + 6);
    c->r[6] = 2;
    if (c->r[5] != c->r[6]) return;
    ARG(0) = *B(ARG(0) + 7);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (fighter): its count at +0x336 (a byte) one down; when below zero +7 one up (nothing called), else
 * 0x08861848 (0x20 frame). */
static void count_336_or_61848_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 2) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 2) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = back; f_08861848(c); frame_out_tails445(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    frame_out_tails445(c);
}

/* (fighter): unless its +77 is set, +7 one up, its owner's (+92) +698 = 1 and 0x0886B144 (fighter, k);
 * then 0x08861848 (0x20 frame). Two copies. */
static void unless_77_up_owner_698(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = *W(c->r[16] + 92);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[5] + 698) = 1;
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b1; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails445(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): when 0x08877258 (s0, list) says so,
 * +7 one up, +262 cleared and 0x088616EC (s0, 0xA + twice +194); else 0x08861848. */
static void tail_7258_up_16ec_at(Cpu *c, uint32_t list, uint32_t b0, uint32_t b_up, uint32_t b_else) {
    c->r[5] = list;
    ARG(0) = c->r[16];
    c->r[31] = b0; f_08877258(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 1;
        c->r[5] = ARG(0) + 0xA;
        *B(c->r[16] + 262) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16];
        c->r[31] = b_up; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

SFA_FUNC(08902424, fighter_steps_1_1_2_0) { steps_1_1_2_0_leaf(c); }

SFA_FUNC(0890B37C, count_336_or_61848) { count_336_or_61848_at(c, 0x0890B3C4u); }

/* (fighter): 0x0890CC44; on reaching its floor (+132 not below y +22), +73 cleared, y set there,
 * 0x0887C614 and 0x0886469C; else 0x0890CC04 (0x20 frame). */
SFA_FUNC(0890B6CC, cc44_land_or_cc04) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0890CC44(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_0890CC04(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): 0x089376A8 and 0x089363D0 (fighter, 5); then 0x08936178 while its y (+22) is below its
 * floor (+132), else 0x08861848 (0x20 frame). */
SFA_FUNC(08936328, two_then_6178_by_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089376A8(c);
    ARG(0) = c->r[16]; c->r[5] = 5; f_089363D0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08936178(c); }
    else { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails445(c);
}

/* (fighter): by its +236: 1 -> whether +254 is set; below 10 -> 1; 10 with +386 set -> 0; otherwise
 * whether +366 is at least 48. */
SFA_FUNC(089439F4, fighter_check_by_236) {
    ARG(1) = (uint32_t)S8(ARG(0) + 236);
    c->r[2] = 1;
    ARG(2) = (int32_t)ARG(1) < 10;
    if (ARG(1) == c->r[2]) {
        c->r[2] = (uint32_t)S8(ARG(0) + 254);
        c->r[2] = 0 < c->r[2];
        return;
    }
    int below = ARG(2) != 0;
    ARG(2) = 0xA;
    if (below) return;
    if (ARG(1) == ARG(2)) {
        ARG(1) = (uint32_t)S8(ARG(0) + 386);
        if (ARG(1) != 0) { c->r[2] = 0; return; }
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 366);
    c->r[2] = ((int32_t)ARG(0) < 48) ^ 1;
}

/* (fighter): 0x08861848; then 0x0886DEC8 when its +77 is below zero, else +196 one up, 0x0886CA2C
 * (fighter, 7) and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0895DE90, f61848_then_by_77_sign) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886DEC8(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 196);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 196) = (uint8_t)c->r[5];
        c->r[5] = 7;
        f_0886CA2C(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails445(c);
}

SFA_FUNC(089851E0, unless_77_up_698_2e) { unless_77_up_owner_698(c, 0x2E, 0x0898521Cu, 0x08985224u); }

SFA_FUNC(08986390, unless_77_up_698_3f) { unless_77_up_owner_698(c, 0x3F, 0x089863CCu, 0x089863D4u); }

/* (fighter): 0x08987440; when its +77 is set, +7 one up and +108 = -0x10400; else 0x08861848 (0x20 frame). */
SFA_FUNC(08986260, f7440_if_77_drop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08987440(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFF0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFEFC00u;
        *W(c->r[16] + 108) = 0xFFFEFC00u;
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): +7 one up, +543 = 8, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter,
 * 0x31 + +194) (0x20 frame). */
SFA_FUNC(089866CC, up_543_8_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 8;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 543) = 8;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x31;
    f_088616EC(c);
    frame_s0_out_tails445(c);
}

SFA_FUNC(08902980, tail_7258_up_16ec) { tail_7258_up_16ec_at(c, 0x08A512D4u, 0x08902990u, 0x089029CCu, 0x089029A0u); }

/* (fighter): when +75 is below zero, +7 one up, turned round (+11), +10 = 0xFF and 0x0886163C
 * (fighter, 10); else 0x08861848 (0x20 frame). */
SFA_FUNC(08948BE8, turn_up_by_75_163c_a) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails445(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = *B(ARG(0) + 11);
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) ^ 1;
    ARG(2) = 0xFF;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *B(ARG(0) + 10) = 0xFF;
    ARG(1) = 0xA;
    f_0886163C(c);
    frame_out_tails445(c);
}

/* (fighter): 0x08861848 and 0x08987440; while falling (+100 below zero) with its +77 set, +7 one up
 * and y (+22) 0x48 lower (0x20 frame). */
SFA_FUNC(08986034, two_then_drop_48) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = c->r[16]; f_08987440(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[5] + 0x48;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
        }
    }
    frame_s0_out_tails445(c);
}



void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886AFB0(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887D144(Cpu *c);
void f_089A5AEC(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when bit 7 of its +75 is set, +7 one up and 0x088616EC (fighter, kB when its flag is set,
 * else kA); else 0x08861848 (0x20 frame). The flag is the byte +193 or the word +820. */
static void up_16ec_by_flag(Cpu *c, int word_820, uint32_t kA, uint32_t kB, uint32_t b_else, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = b_else; f_08861848(c); frame_out_tails446(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = word_820 ? *W(ARG(0) + 820) : (uint32_t)S8(ARG(0) + 193);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    if (c->r[6] != 0) { c->r[5] = kB; c->r[31] = bB; }
    else { c->r[5] = kA; c->r[31] = bA; }
    f_088616EC(c);
    frame_out_tails446(c);
}

/* (fighter): when 0x0886AE04 (fighter, k) says so, +7 = 2 and 0x088616EC (fighter, kB); else +7 one
 * up and 0x088616EC (fighter, kA) (0x20 frame). */
static void ae04_step_2_or_up_at(Cpu *c, uint32_t k, uint32_t kA, uint32_t kB, uint32_t b1, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = k; c->r[31] = b1; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = kB; c->r[31] = bB; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = kA; c->r[31] = bA; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, kB when +193 is set, else kA);
 * then 0x08861848 (0x20 frame). Two copies. */
static void if_77_b144_by_193_at(Cpu *c, uint32_t kA, uint32_t kB, uint32_t bA, uint32_t bB, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[5] = kB; c->r[31] = bB; }
        else { ARG(0) = c->r[16]; c->r[5] = kA; c->r[31] = bA; }
        f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails446(c);
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 = 1, +696
 * cleared, +82 = 8, then 0x088616EC (fighter, 0xB) (0x20 frame). */
SFA_FUNC(0898B8E0, up_count_254_235_1) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    ARG(1) = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(2);
    }
    *B(ARG(0) + 235) = 1;
    ARG(1) = 8;
    *B(ARG(0) + 696) = 0;
    *H(ARG(0) + 82) = 8;
    ARG(1) = 0xB;
    f_088616EC(c);
    frame_out_tails446(c);
}

SFA_FUNC(0898BA78, up_16ec_d_e) { up_16ec_by_flag(c, 0, 0xD, 0xE, 0x0898BA98u, 0x0898BABCu, 0x0898BAD0u); }

/* (fighter): +7 one up, +543 = 8, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter,
 * 0x36 + +194) (0x20 frame). */
SFA_FUNC(0898BD4C, up_543_8_four_calls_36) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 8;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 543) = 8;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x36) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08861674 (fighter, what 0x089A5AEC (fighter, 6 + twice +194, the half-word for +194
 * at 0x08A9E6F6) answers) (0x20 frame). */
SFA_FUNC(089A5A94, f5aec_then_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 1;
    ARG(0) += ARG(0);
    c->r[5] = 0x08A9E6F6u;
    c->r[6] += 6;
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] & 0xFFFF;
    c->r[6] = (uint32_t)S16(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_089A5AEC(c);
    c->r[5] = c->r[2] & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails446(c);
}

/* (fighter, x): v0 cleared; unless its owner (+92) is in the air (+73 clear), or its +573 or +702 is
 * set, 0x0886AFB0 (fighter, owner, x) (0x20 frame). */
SFA_FUNC(0886AD10, afb0_if_owner_free) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    ARG(3) = ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 73);
    c->r[8] = (uint32_t)S8(ARG(2) + 573);
    ARG(1) = ARG(1) < 1u;
    c->r[9] = (uint32_t)S8(ARG(2) + 702);
    ARG(1) = c->r[8] | ARG(1);
    c->r[8] = ARG(1) | c->r[9];
    ARG(1) = ARG(0);
    c->r[2] = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    if (c->r[8] == 0) {
        ARG(3) = ARG(0);
        ARG(0) = ARG(1);
        ARG(1) = ARG(2);
        ARG(2) = ARG(3);
        f_0886AFB0(c);
    }
    frame_out_tails446(c);
}

/* (fighter): its count at +82 one down; once it is below zero, +7 one up, +82 = 0x80 and its place
 * (+18, +22) kept at +104, +108; then 0x08861848 (0x20 frame). */
SFA_FUNC(0894894C, count_82_keep_place) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 0x80;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(0) + 18);
        *H(ARG(0) + 82) = 0x80;
        ARG(2) = (uint32_t)S16(ARG(0) + 22);
        *W(ARG(0) + 104) = ARG(1);
        *W(ARG(0) + 108) = ARG(2);
    }
    f_08861848(c);
    frame_out_tails446(c);
}

/* (fighter): 0x08861848; its count at +82 one down, and when it runs out steps 1, 0, 0, 0 and
 * 0x0886163C (fighter, 0) (0x20 frame). */
SFA_FUNC(0897AE94, f61848_count_82_steps_1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int left = ARG(0) != 0;
    ARG(0) = 1;
    if (!left) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0; f_0886163C(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08861848; speeds +96, +100, +104 cleared and +108 = -0x8000; when its +77 is set, +7 one
 * up and y (+22) 0x48 lower (0x20 frame). */
SFA_FUNC(089850B4, f61848_stop_drop_48) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 96) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = 0xFFFF8000u;
    *W(c->r[16] + 108) = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x48;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): facing (+11) from +697, 0x0887C408 (fighter, +337, 0x20A), +236 = 3, step 4, +38 = 0,
 * 0x0886CA2C (fighter, 3) and 0x08837098 (0x20 frame). */
SFA_FUNC(08987004, face_c408_20a_ca2c_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0x20A; f_0887C408(c);
    ARG(0) = 3;
    c->r[5] = 4;
    *B(c->r[16] + 236) = 3;
    *B(c->r[16] + 7) = 4;
    *H(c->r[16] + 38) = 0;
    ARG(0) = c->r[16]; c->r[5] = 3; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    frame_s0_out_tails446(c);
}

/* (fighter): unless its +77 is set, +237 cleared, +7 one up and +573 the byte at 0x08A95794 for what
 * 0x0886E294 answers; then 0x08861848 (0x20 frame). */
SFA_FUNC(0898BC20, up_573_by_e294_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0886E294(c);
        ARG(0) = 0x08A95794u;
        ARG(0) = *B(c->r[2] + ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails446(c);
}

SFA_FUNC(089A5204, ae04_28_step_2_or_up) { ae04_step_2_or_up_at(c, 0x28, 2, 5, 0x089A521Cu, 0x089A523Cu, 0x089A5254u); }

SFA_FUNC(089A515C, if_77_b144_26_27_61848) { if_77_b144_by_193_at(c, 0x26, 0x27, 0x089A5194u, 0x089A51A8u, 0x089A51B0u); }

/* (fighter): when its +77 is set, +7 one up, in the air (+73 = 1), +77 cleared and its speeds set (+96
 * and +104 0, +100 0x30000, +108 -0x3800); then 0x08861848 (0x20 frame). */
SFA_FUNC(0899E750, if_77_jump_30000) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
        *B(ARG(0) + 77) = 0;
        *W(ARG(0) + 96) = 0;
        *W(ARG(0) + 104) = 0;
        ARG(1) = 0x30000;
        ARG(2) = 0xFFFFC800u;
        *W(ARG(0) + 100) = 0x30000;
        *W(ARG(0) + 108) = 0xFFFFC800u;
    }
    f_08861848(c);
    frame_out_tails446(c);
}



void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): while the count at +0x337 is set, one down; else, when its +77 is set, +7 one up, in the
 * air (+73 = 1) and +0x33C cleared, then 0x08861848 (0x20 frame). */
static void count_337_or_jump_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0) + 0x334;
    c->r[5] = (uint32_t)S8(c->r[6] + 3);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        ARG(0) = c->r[5] - 1;
        *B(c->r[6] + 3) = (uint8_t)ARG(0);
        frame_out_tails447(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[7] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
        *B(c->r[6] + 8) = 0;
    }
    c->r[31] = back; f_08861848(c);
    frame_out_tails447(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +20 its floor +132, +73 cleared),
 * 0x0887C614 and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
SFA_FUNC(08915E24, f2004_up_land_c614_163c) {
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
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +20 its floor +132; +16 and +73
 * cleared) and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
SFA_FUNC(089177DC, f2004_up_land_163c_11) {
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
        *H(c->r[16] + 16) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): x (+16) by +96, +96 sped by +104; once it stops (+96 zero), +7 one up and 0x08861674
 * (fighter, 0x34 + +194); else 0x08861848 (0x20 frame). */
SFA_FUNC(0893C77C, slide_until_stop_1674) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 96) = ARG(1);
    if (ARG(1) != 0) { f_08861848(c); frame_out_tails447(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = (ARG(2) + 0x34) & 0xFFFF;
    f_08861674(c);
    frame_out_tails447(c);
}

SFA_FUNC(0890AD48, count_337_or_jump) { count_337_or_jump_at(c, 0x0890AD9Cu); }



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08987404(Cpu *c);

static void frame_out_tails448(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; then, once the object its owner (+92) keeps at +228 is at +5 2 or more and
 * falling (+100 below zero), +7 one up and 0x0886163C (fighter, 0x4F) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0896BBDC, f61848_when_228_falls_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[5] + 228);
    f_08861848(c);
    ARG(0) = *B(c->r[17] + 5);
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[17] + 100);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x4F; f_0886163C(c);
        }
    }
    tail_s0_s1_tails448(c);
}

/* (fighter): when its +77 is set, +7 one up, +77 cleared, in the air (+73 = 1) and its speeds set (+96
 * 0x20000, +104 0, +100 0x60000, +108 -0xA800); then 0x08861848 (0x20 frame). */
SFA_FUNC(08983818, if_77_jump_60000) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 77) = 0;
        *B(ARG(0) + 73) = 1;
        ARG(1) = 0x20000;
        *W(ARG(0) + 96) = 0x20000;
        *W(ARG(0) + 104) = 0;
        ARG(1) = 0x60000;
        *W(ARG(0) + 100) = 0x60000;
        ARG(1) = 0xFFFF5800u;
        *W(ARG(0) + 108) = 0xFFFF5800u;
    }
    f_08861848(c);
    frame_out_tails448(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, +38 = 7, +82 = 60 and 0x088616EC (fighter, 0xD);
 * else 0x08987404 and 0x08861848 (0x20 frame). */
SFA_FUNC(08986C78, by_75_16ec_d_or_7404) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 7;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x3C;
        *H(c->r[16] + 38) = 7;
        *H(c->r[16] + 82) = 0x3C;
        ARG(0) = c->r[16]; c->r[5] = 0xD; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08987404(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails448(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_08961448(Cpu *c);

static void frame_out_tails449(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails449(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +543 = 8; when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and
 * 0x0887FD2C (fighter, a, b); then 0x08861848 (0x20 frame). Three copies. */
static void set_543_8_if_77_fd2c_at(Cpu *c, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = 8;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 8;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = a;
        c->r[6] = b; c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08861848; when its list's (+296) +1 is set, +7 one up, in the air (+73 = 1), +100 =
 * 0x20000, +108 = -0x1000 and the low byte of +82 cleared (0x20 frame). */
SFA_FUNC(0890E8C8, f61848_jump_by_296) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = *W(c->r[16] + 296);
    ARG(0) = *B(ARG(0) + 1);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0x20000;
        c->r[5] = (uint32_t)S16(c->r[16] + 82);
        c->r[6] = 0xFFFFF000u;
        *W(c->r[16] + 100) = 0x20000;
        *W(c->r[16] + 108) = 0xFFFFF000u;
        ARG(0) = c->r[5] & 0xFF00;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
    }
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08861848; when its +77 is set, +196 one up, in the air (+73 = 1) and its speeds set (+96
 * 0x10000, +100 0x40000, +104 0, +108 -0x7000); then 0x0886DDCC (0x20 frame). */
SFA_FUNC(0895DEEC, f61848_if_77_jump_196) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        c->r[5] = 0x10000;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x10000;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        ARG(0) = 0xFFFF9000u;
        *W(c->r[16] + 104) = 0;
        c->r[5] = 1;
        *W(c->r[16] + 108) = 0xFFFF9000u;
        *B(c->r[16] + 73) = 1;
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails449(c);
}

/* (fighter): +74 = 1 and 0x08861848 when its +77 is set; then 0x08961448, and 0x08864740 when that
 * answers below zero and y (+22) is not past its floor (+132), else 0x08861848 (0x20 frame). */
SFA_FUNC(0895E3B8, if_77_74_then_1448_4740) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; f_08861848(c);
    }
    ARG(0) = c->r[16]; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08864740(c); frame_s0_out_tails449(c); return; }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08861848; its count at +82 one down: x (+16) by +96 while it lasts, and when it runs out
 * +7 one up and 0x088616EC (fighter, 0x39) (0x20 frame). */
SFA_FUNC(0896BB00, f61848_count_82_slide_16ec_39) {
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
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x39; f_088616EC(c);
    } else {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    frame_s0_out_tails449(c);
}

SFA_FUNC(08986728, set_543_8_if_77_fd2c_39) { set_543_8_if_77_fd2c_at(c, 9, 0x39, 0x08986778u, 0x08986780u); }

SFA_FUNC(0898BBB8, set_543_8_if_77_fd2c_38) { set_543_8_if_77_fd2c_at(c, 0, 0x38, 0x0898BC08u, 0x0898BC10u); }

SFA_FUNC(0898BDAC, set_543_8_if_77_fd2c_39_b) { set_543_8_if_77_fd2c_at(c, 0xFFFFFFDAu, 0x39, 0x0898BDFCu, 0x0898BE04u); }

/* (fighter): 0x08861848 while its +0x340 is set; else, when its +373 is set or a punch is held (+760 |
 * +762 & 0x70), +0x340 = 1 and 0x088616EC (fighter, 0x1A + +194) (0x20 frame). */
SFA_FUNC(089855D4, by_punch_340_16ec_1a) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(0) + 0x33C;
    ARG(1) = (uint32_t)S8(ARG(2) + 4);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08861848(c); frame_out_tails449(c); return; }
    ARG(3) = (uint32_t)S8(ARG(0) + 373);
    if (ARG(3) == 0) {
        ARG(3) = *H(ARG(0) + 760);
        c->r[8] = *H(ARG(0) + 762);
        ARG(3) |= c->r[8];
        ARG(3) &= 0x70;
        if (ARG(3) == 0) { frame_out_tails449(c); return; }
    }
    ARG(1) += 1;
    *B(ARG(2) + 4) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 194) + 0x1A;
    f_088616EC(c);
    frame_out_tails449(c);
}



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_out_tails450(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088616EC (fighter, k), 0x088D2DBC, 0x088D36D0 and 0x088D3960 (fighter, 0, 0) (0x20 frame). Three
 * copies. */
static void d35d0_1_up_landing_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4, uint32_t b5, uint32_t b6, uint32_t b7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b4; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b5; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[31] = b6; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = b7; f_088D3960(c);
    }
    frame_s0_out_tails450(c);
}

SFA_FUNC(089BB030, d35d0_1_up_landing_18) { d35d0_1_up_landing_at(c, 0x18, 0x089BB044u, 0x089BB04Cu, 0x089BB054u, 0x089BB07Cu, 0x089BB084u, 0x089BB08Cu, 0x089BB09Cu); }

/* (fighter): +656 cleared, +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and
 * +696 cleared, then 0x088616EC (fighter, 0x17, or 0x18 when bit 1 of +290 is set) (0x20 frame). */
SFA_FUNC(08922F24, up_count_254_16ec_17_18) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 656) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    ARG(2) = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    ARG(1) = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    ARG(1) &= 2;
    *B(ARG(0) + 696) = 0;
    if (ARG(1) != 0) { ARG(1) = 0x18; }
    else { ARG(1) = 0x17; }
    f_088616EC(c);
    frame_out_tails450(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864888(Cpu *c);
void f_0887C614(Cpu *c);
void f_089376A8(Cpu *c);
void f_089B29F8(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0896F62C; once it is falling (+100 below zero) and y (+22) is not past its floor (+132)
 * (as half-words), it lands there (+20, +73 cleared) and 0x08864888; else 0x08861848 (0x20 frame). */
static void falling_land_4888_at(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; fn(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = ARG(0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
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

/* (fighter): 0x089376A8; once y (+22) is above its floor (+132), step 7, it lands (+73, +20, +16
 * cleared, y the floor), +262 cleared, 0x0887C614 and 0x088616EC (fighter, 0x26); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08938CCC, f76a8_land_step_7_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    int above = c->r[5] != 0;
    c->r[5] = 7;
    if (!above) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails451(c); return; }
    *B(c->r[16] + 7) = 7;
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 16) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x26; f_088616EC(c);
    frame_s0_out_tails451(c);
}

/* (fighter): +7 one up and its speeds +96 / +100 from the pair for its +194 at 0x08A743E0 when its +193
 * is set (else 0x54000 / -0x1F000), +96 turned round when it faces left (+11 clear). */
SFA_FUNC(0893CD14, up_speeds_by_193_43e0) {
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 193);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    if (ARG(2) != 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 194);
        ARG(2) = 0x08A743E0u;
        ARG(1) = (ARG(1) << 3) + ARG(2);
        ARG(3) = *W(ARG(1) + 4);
        ARG(1) = *W(ARG(1));
        *W(ARG(0) + 100) = ARG(3);
    } else {
        ARG(1) = 0xFFFE1000u;
        *W(ARG(0) + 100) = 0xFFFE1000u;
        ARG(1) = 0x54000;
    }
    ARG(2) = *B(ARG(0) + 11);
    if (ARG(2) == 0) ARG(1) = 0 - ARG(1);
    *W(ARG(0) + 96) = ARG(1);
}

/* (fighter): when its +77 is set, +77 cleared and its count at +82 one down; once that is below zero,
 * +7 one up and 0x088616EC (fighter, 0x29); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0898B934, by_77_count_82_16ec_29) {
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
        if ((int32_t)ARG(1) < 0) {
            ARG(2) = *B(ARG(0) + 7) + 1u;
            ARG(1) = 0x29;
            *B(ARG(0) + 7) = (uint8_t)ARG(2);
            f_088616EC(c);
            frame_out_tails451(c);
            return;
        }
        f_08861848(c);
        frame_out_tails451(c);
        return;
    }
    f_08861848(c);
    frame_out_tails451(c);
}

SFA_FUNC(089B0784, b29f8_falling_land_4888) { falling_land_4888_at(c, f_089B29F8, 0x089B0798u, 0x089B07D4u, 0x089B07ECu); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864888(Cpu *c);
void f_0886B144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_08913018(Cpu *c);
void f_08987440(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its count at +82 one down; once below zero and its +77 is set, +7 one up, +100 = 0, +108 =
 * -0x4800 and 0x088616EC (fighter, 0x16); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0890E9A0, count_82_if_77_drop_16ec_16) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails452(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) == 0) { f_08861848(c); frame_out_tails452(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = 0xFFFFB800u;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 108) = 0xFFFFB800u;
    ARG(1) = 0x16; f_088616EC(c);
    frame_out_tails452(c);
}

/* (fighter): 0x08913018; once y (+22) is below its floor (+132), +7 one up, it lands (y +20 the floor,
 * +73 cleared), +82 = 0x18 and 0x088616EC (fighter, 0x19); else 0x08861848 (0x20 frame). */
SFA_FUNC(0890EA1C, f3018_land_16ec_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08913018(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = 0x18;
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 82) = 0x18;
    ARG(0) = c->r[16]; c->r[5] = 0x19; f_088616EC(c);
    frame_s0_out_tails452(c);
}

/* (fighter): when bit 7 of its +75 is set, +262 cleared and 0x0886469C; else, when its +77 is set, +77
 * cleared, its owner's (+92) +698 = 1 and 0x0886B144 (fighter, 0x54 + +194), then 0x08861848 (0x20
 * frame). */
SFA_FUNC(08917118, by_75_469c_or_77_b144) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] &= 0x80;
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails452(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        c->r[5] = 1;
        *B(ARG(0) + 698) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x54; f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails452(c);
}

/* (fighter): when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, 0x28 when bit 7 of its +386 is set, else 0x23, 0x60); then 0x08861848 (0x20 frame). */
SFA_FUNC(08985A20, if_77_up_fd2c_by_386) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[5] != 0) ARG(0) = 1;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        ARG(0) = 0x23;
        if ((int32_t)c->r[5] < 0) ARG(0) = 0x28;
        c->r[5] = ARG(0);
        c->r[6] = 0x60;
        ARG(0) = c->r[16]; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails452(c);
}

/* (fighter): 0x08987440; once it is falling (+100 below zero) and y (+22) is no more than 0x20 above its
 * floor (+132), it lands there (+20, +73 cleared) and 0x08864888; else 0x08861848 (0x20 frame). */
SFA_FUNC(08985DCC, f7440_land_near_floor_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08987440(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) - 0x20;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int high = c->r[5] != 0;
    c->r[5] = 0;
    if (high) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; f_08864888(c);
    frame_s0_out_tails452(c);
}

/* (fighter): 0x08862004; once y (+22) is not past its floor (+132), it lands there (+20, +262, +73
 * cleared), +7 one up and 0x088616EC (fighter, 0x39 + +194); else 0x08861848 (0x20 frame). */
SFA_FUNC(0898BF20, f2004_land_16ec_39) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 262) = 0;
    c->r[5] = c->r[6] + 0x39;
    *B(c->r[16] + 73) = 0;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails452(c);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_out_tails453(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +108 less 0x2000, 0x08862004; once y (+22) is not past its floor (+132), it lands there
 * (+20, +73 cleared), +7 one up and 0x0887C614; then 0x08861848 unless bit 7 of its +77 is set (0x20
 * frame). */
SFA_FUNC(089060CC, fall_2004_land_c614_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 108);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] -= 0x2000;
    *W(c->r[16] + 108) = c->r[5]; f_08862004(c);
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
        ARG(0) = c->r[16]; f_0887C614(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails453(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, in the air (+73 = 1), its speeds set (+96
 * -0x28000 when its +11 is set, else 0x28000; +100 0x80000; +108 -0x8000) and 0x0886163C (fighter,
 * 0x14); else 0x08861848 (0x20 frame). */
SFA_FUNC(08924D00, by_75_leap_163c_14) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails453(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) != 0 ? 0xFFFD8000u : 0x28000u;
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = 0x80000;
    ARG(2) = 0xFFFF8000u;
    *W(ARG(0) + 100) = 0x80000;
    ARG(1) = 1;
    *W(ARG(0) + 108) = 0xFFFF8000u;
    *B(ARG(0) + 73) = 1;
    ARG(1) = 0x14; f_0886163C(c);
    frame_out_tails453(c);
}

/* (fighter): +7 one up, +108 and +100 cleared, +96 the word for its +194 at 0x08A743BC its way (+11)
 * with +104 = 0x10000 against it, then 0x08861848 (0x20 frame). */
SFA_FUNC(0893C6D8, up_slide_by_194_brake) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) << 2;
    *W(ARG(0) + 108) = 0;
    ARG(2) = 0x08A743BCu;
    *W(ARG(0) + 100) = 0;
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) += ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1));
    if (ARG(3) != 0) {
        *W(ARG(0) + 96) = ARG(1);
        ARG(1) = 0xFFFF0000u;
        *W(ARG(0) + 104) = 0xFFFF0000u;
    } else {
        ARG(1) = 0 - ARG(1);
        *W(ARG(0) + 96) = ARG(1);
        ARG(1) = 0x10000;
        *W(ARG(0) + 104) = 0x10000;
    }
    f_08861848(c);
    frame_out_tails453(c);
}



void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D2E54(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08961448(Cpu *c);
void f_08987440(Cpu *c);
void f_089BB0F0(Cpu *c);
void f_089BB11C(Cpu *c);

static void frame_s0_out_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +235 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, 0xC + +194, 3 more when its +193 is set) (0x20 frame). Four copies. */
static void up_3114_ca2c_1674_by_193_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (ARG(0) + 0xC) & 0xFFFF;
    if (c->r[5] != 0) ARG(0) = (ARG(0) + 3) & 0xFFFF;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861674(c);
    frame_s0_out_tails454(c);
}

/* (fighter): unless its +77 is set, +74 = 1 and 0x08861848; then 0x08961448, and when that answers
 * below zero and y (+22) is not past its floor (+132), +196 one up, +73 cleared, +74 = 1 and 0x08861848
 * (0x20 frame). */
SFA_FUNC(0895E088, unless_77_74_then_1448_196) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; f_08861848(c);
    }
    ARG(0) = c->r[16]; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 196) + 1;
            c->r[5] = 1;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    frame_s0_out_tails454(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +75 is set, +7 one up, x (+16 cleared, +18 0x2E0 when
 * its +337 is set, else 0x220), it turns round (+11 flipped) and 0x08861724 (fighter, 0x1A) (0x20
 * frame). */
SFA_FUNC(0896BB68, f61848_by_75_place_turn_1724) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 16) = 0;
        ARG(0) = c->r[5] != 0 ? 0x2E0 : 0x220;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        c->r[5] = *B(c->r[16] + 11) ^ 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0x1A; f_08861724(c);
    }
    frame_s0_out_tails454(c);
}

/* (fighter): 0x08861848; it turns round (+11 flipped, +77 cleared) when its +77 is above zero; then
 * when bit 7 of its +75 is set, +7 one up, it turns round again and 0x0886163C (fighter, 10) (0x20
 * frame). */
SFA_FUNC(0897ACD0, f61848_turn_by_77_75_163c_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0xA; f_0886163C(c);
    }
    frame_s0_out_tails454(c);
}

SFA_FUNC(08989D2C, up_3114_ca2c_1674_by_193_c) {
    static const uint32_t b[3] = { 0x08989D60u, 0x08989D6Cu, 0x08989D94u };
    up_3114_ca2c_1674_by_193_at(c, b);
}

/* (fighter): 0x08987440; once y (+22) is not past its floor (+132), it lands there (+20, +73 cleared),
 * 0x0887C614, +7 one up and +74 = 1; then 0x08861848 unless its +77 is set (0x20 frame). */
SFA_FUNC(08983878, f7440_land_c614_up_74) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08987440(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int past = c->r[5] != 0;
    c->r[5] = 0;
    if (!past) {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 74) = 1;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails454(c);
}

SFA_FUNC(089B0694, up_3114_ca2c_1674_by_193_d) {
    static const uint32_t b[3] = { 0x089B06C8u, 0x089B06D4u, 0x089B06FCu };
    up_3114_ca2c_1674_by_193_at(c, b);
}

/* (fighter): 0x088D3EC0; unless its +76 is set, +7 one up, +591 = 1, 0x089BB0F0 (facing right, +11)
 * or 0x089BB11C, 0x088D2E04 (fighter, 0x22) and 0x088D2E54 (fighter, 0x54); then 0x0886DDCC (0x20
 * frame). */
SFA_FUNC(089BAD28, f3ec0_unless_76_turn_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 591) = 1;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_089BB0F0(c); }
        else { ARG(0) = c->r[16]; f_089BB11C(c); }
        ARG(0) = c->r[16]; c->r[5] = 0x22; f_088D2E04(c);
        ARG(0) = c->r[16]; c->r[5] = 0x54; f_088D2E54(c);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails454(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);

static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): step 3, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 +
 * 0x18 when its +78 is set or 0x12, 3 more when its +193 is set) (0x20 frame). Two copies. */
static void step_3_3a50_ca2c_1674_b_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x12;
    if (c->r[5] != 0) ARG(0) = 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = b[2]; f_08861674(c);
    frame_s0_out_tails455(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, +96 = 0x200000, +104 = -0x24000, 0x0887DD30
 * (fighter, 0x53), 0x088616EC (fighter, 0x4D) and 0x0886E3CC (its owner (+92), 8, 8); else 0x08861848
 * (0x20 frame). */
SFA_FUNC(08948A58, by_75_rush_dd30_16ec_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails455(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x200000;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0xFFFE0000u;
    *W(c->r[16] + 96) = 0x200000;
    ARG(0) = 0xFFFDC000u;
    *W(c->r[16] + 104) = 0xFFFDC000u;
    ARG(0) = c->r[16]; c->r[5] = 0x53; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0x4D; f_088616EC(c);
    ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
    frame_s0_out_tails455(c);
}

/* (fighter): +196 one up, its owner's (+92) +698 = 1, 0x0886B144 (fighter, 0x60), its speeds set (+96
 * 0x13000, +100 0x80000, +104 0, +108 -0xB000) and in the air (+73 = 1) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0895E014, up_196_b144_60_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *W(c->r[29] + 20) = c->r[17];
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    c->r[17] = 1;
    *B(c->r[5] + 698) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x60; f_0886B144(c);
    ARG(0) = 0x13000;
    *W(c->r[16] + 96) = 0x13000;
    ARG(0) = 0x80000;
    *W(c->r[16] + 100) = 0x80000;
    ARG(0) = 0xFFFF0000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFF5000u;
    *W(c->r[16] + 108) = 0xFFFF5000u;
    *B(c->r[16] + 73) = 1;
    tail_s0_s1_tails455(c);
}

SFA_FUNC(0896C2EC, step_3_3a50_ca2c_1674_b) {
    static const uint32_t b[3] = { 0x0896C314u, 0x0896C320u, 0x0896C358u };
    step_3_3a50_ca2c_1674_b_at(c, b);
}

SFA_FUNC(08989DC0, step_3_3a50_ca2c_1674_c) {
    static const uint32_t b[3] = { 0x08989DE8u, 0x08989DF4u, 0x08989E2Cu };
    step_3_3a50_ca2c_1674_b_at(c, b);
}

/* (fighter): when its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+100 0x80000,
 * +108 -0x5800, +96 0x38000 with +104 -0x800 facing right, -0x38000 with 0x800 facing left); then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08986C04, if_77_leap_38000) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = 1;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
        ARG(1) = 0x80000;
        ARG(2) = 0xFFFFA800u;
        *W(ARG(0) + 100) = 0x80000;
        *W(ARG(0) + 108) = 0xFFFFA800u;
        ARG(3) = *B(ARG(0) + 11);
        ARG(2) = 0x38000;
        ARG(1) = 0xFFFFF800u;
        if (ARG(3) == 0) {
            ARG(2) = 0xFFFC8000u;
            ARG(1) = 0x800;
        }
        *W(ARG(0) + 96) = ARG(2);
        *W(ARG(0) + 104) = ARG(1);
    }
    f_08861848(c);
    frame_out_tails455(c);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C408(Cpu *c);
void f_0894CC44(Cpu *c);

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, +7 one up, in the air (+73 = 1) and its speeds set (+96 0x40000 its way with
 * +104 -0x1800 against it, +100 0x20000, +108 -0x4400) (0x20 frame). */
SFA_FUNC(0899E894, f61848_up_hop_40000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 11);
    c->r[5] = 1;
    *B(c->r[16] + 73) = 1;
    if (ARG(0) != 0) {
        ARG(0) = 0x40000; c->r[5] = 0xFFFFE800u;
    } else {
        ARG(0) = 0xFFFC0000u; c->r[5] = 0x1800;
    }
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = 0x20000;
    c->r[5] = 0xFFFFBC00u;
    *W(c->r[16] + 100) = 0x20000;
    *W(c->r[16] + 108) = 0xFFFFBC00u;
    frame_s0_out_tails456(c);
}

/* (fighter): when its owner's (+92) +912 is set, step 6, x (+18) at what 0x08821330 answers (0x180
 * further when its +337 is set) and its speeds set (+96 0x30000, +104 0, +108 and +100 -0x2000)
 * (0x20 frame). */
SFA_FUNC(08929E90, by_owner_912_place_drift) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] + 0x390;
    ARG(0) = *B(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    int none = ARG(0) == 0;
    ARG(0) = 6;
    if (!none) {
        *B(c->r[16] + 7) = 6;
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[6] = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = c->r[2];
        ARG(0) = 0;
        if (c->r[6] != 0) ARG(0) = 0x180;
        c->r[5] = (uint32_t)S16(c->r[5] + 18);
        c->r[6] = 0x30000;
        ARG(0) += c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *W(c->r[16] + 96) = 0x30000;
        ARG(0) = 0xFFFFE000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFE000u;
        *W(c->r[16] + 100) = 0xFFFFE000u;
    }
    frame_s0_out_tails456(c);
}

/* (fighter): its count at +82 one down; once below zero, steps 1, 0, 0, 0, 0x0887C408 (fighter, its
 * +337, 0x2E), +703 and +702 cleared and 0x0886163C (fighter, 0); else 0x08861848 (0x20 frame). */
SFA_FUNC(0892A020, count_82_reset_c408_163c_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int run = (int32_t)ARG(0) >= 0;
    ARG(0) = 1;
    if (run) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails456(c); return; }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 6) = 0;
    *B(c->r[16] + 7) = 0;
    ARG(0) = c->r[16];
    c->r[6] = 0x2E; f_0887C408(c);
    *B(c->r[16] + 703) = 0;
    *B(c->r[16] + 702) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0; f_0886163C(c);
    frame_s0_out_tails456(c);
}

/* (fighter): once its owner (+92) is within 0x60 of it (x +18), +7 one up, 0x0894CC44 (fighter, 0x13),
 * +82 = 0x1C and 0x0886163C (fighter, 0x15); else 0x08861848 (0x20 frame). */
SFA_FUNC(089488CC, near_owner_cc44_163c_15) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (c->r[5] - c->r[6] + 0x60) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 193;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails456(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x13; f_0894CC44(c);
    ARG(0) = 0x1C;
    *H(c->r[16] + 82) = 0x1C;
    ARG(0) = c->r[16]; c->r[5] = 0x15; f_0886163C(c);
    frame_s0_out_tails456(c);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_08987440(Cpu *c);
void f_08987474(Cpu *c);

static void frame_out_tails457(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its count at +82 one down while above zero, else 0x08861848; then, when bit 7 of its
 * +28's +1 is set and its +74 is not above zero, +7 one up and 0x0886163C (fighter, 0x50) (0x20
 * frame). */
SFA_FUNC(0896BDA8, count_82_or_1848_then_163c_50) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    int out = (int32_t)ARG(0) <= 0;
    ARG(0) -= 1;
    if (!out) {
        c->r[5] = *W(c->r[16] + 28);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[5] + 1) & 0x80;
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = *W(c->r[16] + 28);
        ARG(0) = (uint32_t)S8(ARG(0) + 1) & 0x80;
    }
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 74);
        if ((int32_t)ARG(0) <= 0) {
            c->r[5] = *B(c->r[16] + 7) + 1u;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x50; f_0886163C(c);
        }
    }
    frame_s0_out_tails457(c);
}

/* (fighter): 0x08987440 and, unless its +77 is set, 0x08861848; then once y (+22) is not past its floor
 * (+132), +7 one up, it lands there (+20, +73 cleared), 0x0887C614, +74 = 1 and 0x08861848 (0x20
 * frame). */
SFA_FUNC(089839B4, f7440_land_c614_74) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08987440(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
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
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails457(c);
}

/* (fighter): 0x08987474; when its +77 is set, +7 one up and its speeds (+96, +104, +100, +108) from the
 * 16 bytes for its +194 at 0x08A946C8; then 0x08861848 (0x20 frame). */
SFA_FUNC(0898682C, f7474_if_77_speeds_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08987474(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        c->r[5] <<= 2;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08A946C8u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = c->r[5];
        c->r[5] = *W(ARG(0) + 8);
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = *W(ARG(0) + 12);
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails457(c);
}

/* (fighter): +7 one up, then from the 16 bytes for its +194 at 0x08A538AC: +100 and +108 set, and +96
 * and +104 changed by the first two (negated facing left); then 0x08861848 (0x20 frame). */
SFA_FUNC(0890600C, up_add_speeds_by_194) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    ARG(1) += 1;
    ARG(2) <<= 2;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) << 2;
    ARG(2) = 0x08A538ACu;
    ARG(3) = ARG(1) + ARG(2);
    ARG(2) = *W(ARG(3));
    ARG(1) = *W(ARG(3) + 4);
    c->r[8] = *W(ARG(3) + 8);
    *W(ARG(0) + 100) = c->r[8];
    ARG(3) = *W(ARG(3) + 12);
    c->r[8] = *B(ARG(0) + 11);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 108) = ARG(3);
    if (c->r[8] == 0) {
        ARG(2) = 0 - ARG(2);
        ARG(1) = 0 - ARG(1);
    }
    ARG(3) = *W(ARG(0) + 96);
    c->r[8] = *W(ARG(0) + 104);
    ARG(2) = ARG(3) + ARG(2);
    *W(ARG(0) + 96) = ARG(2);
    ARG(1) = c->r[8] + ARG(1);
    *W(ARG(0) + 104) = ARG(1); f_08861848(c);
    frame_out_tails457(c);
}

/* (fighter): its count at +822 one down (once below zero, +7 one up and it restarts at 0x28); x (+16)
 * 0x4000 on its way (+11), y (+20) 0x10000 more, then 0x08861848 (0x20 frame). */
SFA_FUNC(0890B0F8, count_822_drift) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x334;
    ARG(2) = (uint32_t)S8(ARG(1) + 2) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 2) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(2) < 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        ARG(3) = 0x28;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        *B(ARG(1) + 2) = 0x28;
    }
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) = *W(ARG(0) + 16);
    ARG(1) += ARG(2) != 0 ? 0x4000 : 0xFFFFC000u;
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = 0x10000;
    ARG(1) += 0x10000;
    *W(ARG(0) + 20) = ARG(1); f_08861848(c);
    frame_out_tails457(c);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864888(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088FDA00(Cpu *c);
void f_08929118(Cpu *c);
void f_08987440(Cpu *c);

static void frame_out_tails458(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08987440; once it is falling (+100 below zero) and y (+22) is not past its floor
 * (+132), it lands there (+20, +262, +73 cleared), +7 one up, 0x088616EC (fighter, 0x1E) and
 * 0x08864888; else 0x08861848 (0x20 frame). */
SFA_FUNC(08985450, f7440_falling_land_16ec_1e_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08987440(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 0;
            *B(c->r[16] + 262) = 0;
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x1E; f_088616EC(c);
            ARG(0) = c->r[16]; f_08864888(c);
            frame_s0_out_tails458(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails458(c);
}

/* (fighter): +7 one up, it stands on its floor (y +22 the floor, +20 cleared), faces its owner (+92)
 * (+11 cleared when the owner is to its left), its speeds set (+96 -0x30000, +100 0x80000, +104 0, +108
 * -0x20000), in the air (+73 = 1) and 0x088616EC (fighter, 0x18) (0x20 frame). */
SFA_FUNC(08985D1C, face_owner_leap_16ec_18) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S16(ARG(0) + 132);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *H(ARG(0) + 22) = (uint16_t)ARG(2);
    ARG(1) = *W(ARG(0) + 92);
    *H(ARG(0) + 20) = 0;
    ARG(1) = (uint32_t)S16(ARG(1) + 18);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    int left = ARG(1) != 0;
    ARG(1) = 1;
    *B(ARG(0) + 11) = left ? 0 : 1;
    ARG(1) = 0xFFFD0000u;
    *W(ARG(0) + 96) = 0xFFFD0000u;
    ARG(1) = 0x80000;
    *W(ARG(0) + 100) = 0x80000;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 0xFFFE0000u;
    ARG(2) = 1;
    *W(ARG(0) + 108) = 0xFFFE0000u;
    *B(ARG(0) + 73) = 1;
    ARG(1) = 0x18; f_088616EC(c);
    frame_out_tails458(c);
}

/* (fighter): 0x088FDA00 (fighter, 1) while its +386 is set; else steps 1, 0, 7, 0, +236 = 5, facing
 * (+11) from +697, +235 = 1, +696 and +127 cleared, +573 = 0x1D, +777 = 1, its owner's (+92) +127 =
 * 0x19 and 0x088616EC (fighter, 5) (0x20 frame). */
SFA_FUNC(088FD8F0, by_386_da00_or_start_16ec_5) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    int clear = ARG(1) == 0;
    ARG(1) = 1;
    if (!clear) { f_088FDA00(c); frame_out_tails458(c); return; }
    ARG(2) = 7;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 5) = 0;
    ARG(1) = 5;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 236) = 5;
    ARG(1) = 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 696) = 0;
    ARG(2) = 0x1D;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 573) = 0x1D;
    *B(ARG(0) + 777) = 1;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 0x19;
    *B(ARG(1) + 127) = 0x19;
    ARG(1) = 5; f_088616EC(c);
    frame_out_tails458(c);
}

/* (fighter): when the byte at its script (+296) +1 is set and differs from its +82, +82 takes it, +10 one
 * up, +112 down by 0x10, and when it has an owner (+92, kept at +0x334 +16) 0x0887DD30 (fighter, the
 * value) runs with the fighter as its own owner, the owner put back after (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890EBB4, script_82_dd30_as_own_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 296);
    c->r[5] = *B(c->r[5] + 1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[5] & 0xFF;
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S16(c->r[16] + 82);
        if (c->r[5] != c->r[6]) {
            c->r[5] = *B(c->r[16] + 10);
            c->r[6] = (uint32_t)S16(c->r[16] + 112);
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            c->r[5] += 1;
            *B(c->r[16] + 10) = (uint8_t)c->r[5];
            c->r[5] = c->r[6] - 0x10;
            c->r[6] = *W(c->r[16] + 92);
            *H(c->r[16] + 112) = (uint16_t)c->r[5];
            c->r[17] = c->r[16] + 0x334;
            *W(c->r[17] + 16) = c->r[6];
            if (c->r[6] != 0) {
                c->r[5] = ARG(0);
                *W(c->r[16] + 92) = c->r[16];
                ARG(0) = c->r[16]; f_0887DD30(c);
                ARG(0) = *W(c->r[17] + 16);
                *W(c->r[16] + 92) = ARG(0);
            }
        }
    }
    tail_s0_s1_tails458(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +75 is set, its +0x334 cleared and 0x0886469C; else when
 * its +77 is set, x (+18) moved by it (its way, +11: back by one more the other way) and +77 cleared
 * (s0 kept, 0x20 frame). */
SFA_FUNC(0890F378, f1848_by_75_469c_or_nudge_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    int set = ARG(0) != 0;
    ARG(0) = c->r[16] + 0x334;
    if (set) {
        *B(ARG(0)) = 0;
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails458(c);
        return;
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = c->r[6] << 24;
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
    if (c->r[6] != 0) {
        c->r[7] = *B(c->r[16] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[7] != 0) {
            ARG(0) += c->r[6];
        } else {
            c->r[5] = ~c->r[5] & 0xFFFF;
            ARG(0) += c->r[5];
        }
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 77) = 0;
    }
    frame_s0_out_tails458(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, the byte at 0x092E124B = 0x18, 0x0886B68C
 * (fighter, 0x47 + +194) and 0x0886E3CC (9, 8) for the fighter and its owner (+92); then 0x08861848 (s0,
 * s1 kept, 0x20 frame). */
SFA_FUNC(08915C04, if_77_b68c_e3cc_both_1848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x18;
        *B(c->r[5] + 35) = 0x18;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x47; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    tail_s0_s1_tails458(c);
}

/* (fighter): 0x08861848 while 0x08929118 says so; else +7 one up, it lands (y +20 its floor +132, +73
 * cleared), x (+18) 0x60 past the x of 0x08821330's answer (0x120 when its +337 is set), 0x0887C614 and
 * 0x0886163C (fighter, 0x11) (s0 kept, 0x20 frame). */
SFA_FUNC(08924D78, f9118_land_by_1330_c614_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08929118(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails458(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 16;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_08821330(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[5] != 0 ? 0x120 : 0x60;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
    frame_s0_out_tails458(c);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08961448(Cpu *c);
void f_08987440(Cpu *c);
void f_0899B32C(Cpu *c);

static void frame_out_tails459(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 unless bit 7 of its +77 is set; then its +96 one up, every eighth time
 * 0x0887DD30 (fighter, 0xCF) and 0x0886E3CC (owner +92, 8, 4); its count at +82 one down and once it
 * runs below zero +7 one up (s0 kept, 0x20 frame). */
SFA_FUNC(08948B60, f1848_tick_96_dd30_count_82) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = *W(c->r[16] + 96) + 1;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) &= 7;
    int skip = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!skip) {
        c->r[5] = 0xCF; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8;
        c->r[6] = 4; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails459(c);
}

/* (fighter): once it is falling (+100 below zero) down to its floor (+132), it stands on it, +196 one
 * up, +74 = 1, then 0x08861848 and 0x0886DDCC; before that 0x08961448, 0x08861848 while its +77 is
 * clear, and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(0895E208, fall_land_196_or_1448) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 196);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; f_08861848(c);
            ARG(0) = c->r[16]; f_0886DDCC(c);
            frame_s0_out_tails459(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08961448(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails459(c);
}

/* (fighter): 0x08987440; once it is falling (+100 below zero) down to its floor (+132), +7 one up, it
 * stands on it, +262 and +73 cleared, 0x0887C614 and 0x088616EC (fighter, 0x34 + +194); before that
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089868A8, f7440_land_c614_16ec_34) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08987440(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 262) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; f_0887C614(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] += 0x34; f_088616EC(c);
            frame_s0_out_tails459(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails459(c);
}

/* (fighter): 0x0899B32C (fighter, 1) while its +386 is set; else steps 1, 0, 7, 0, +236 = 2, facing
 * (+11) from +697, +235 = 1, +696 and +127 cleared, +573 = 0x1C, +777 = 1, its owner's (+92) +127 =
 * 0x18 and 0x088616EC (fighter, 5) (0x20 frame). */
SFA_FUNC(0899B2A4, by_386_b32c_or_start_16ec_5) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    int clear = ARG(1) == 0;
    ARG(1) = 1;
    if (!clear) { f_0899B32C(c); frame_out_tails459(c); return; }
    ARG(2) = 7;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 5) = 0;
    ARG(1) = 2;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 236) = 2;
    ARG(1) = 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 696) = 0;
    ARG(2) = 0x1C;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 573) = 0x1C;
    *B(ARG(0) + 777) = 1;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 0x18;
    *B(ARG(1) + 127) = 0x18;
    ARG(1) = 5; f_088616EC(c);
    frame_out_tails459(c);
}

/* (fighter): x (+16) by +96; once it passes its mark (+0x334 +12 against x +18, by the sign of its +98,
 * kept at 0x08B03F96), steps 1, 0, 0, 0, +112 = 0x90 and 0x0886163C (fighter, 0); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0890EB28, slide_to_mark_163c_0) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(1) += ARG(2);
    ARG(3) = ARG(0) + 0x334;
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(3) + 12);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(3) = ARG(0) + 0x60;
    ARG(1) -= ARG(2);
    ARG(2) = (uint32_t)S16(ARG(3) + 2);
    ARG(3) = 0x08B00000u;
    ARG(1) ^= ARG(2);
    *H(ARG(3) + 16278) = (uint16_t)ARG(1);
    ARG(1) = *H(ARG(3) + 16278);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x8000;
    int past = ARG(1) != 0;
    ARG(1) = 1;
    if (!past) { f_08861848(c); frame_out_tails459(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 0;
    ARG(1) = 0x90;
    *B(ARG(0) + 7) = 0;
    *H(ARG(0) + 112) = 0x90;
    ARG(1) = 0; f_0886163C(c);
    frame_out_tails459(c);
}

/* (fighter): +656 cleared and 0x08861848; then when bit 7 of its +77 is set, +7 one up, in the air
 * (+73 = 1), +123 cleared, +104, +100, +108 cleared and +96 the word for its +194 at 0x08A66E54 its way
 * (+11) (s0 kept, 0x20 frame). */
SFA_FUNC(08923204, f1848_by_77_air_dash_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 656) = 0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *B(c->r[16] + 123) = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        c->r[6] = 0x08A66E54u;
        *W(c->r[16] + 108) = 0;
        ARG(0) <<= 2;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += c->r[6];
        ARG(0) = *W(ARG(0));
        if (c->r[5] == 0) ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
    }
    frame_s0_out_tails459(c);
}



void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);

static void frame_out_tails460(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): its step byte at +off one up, the byte at 0x092E124B = 0x16, +83 = 0x10, +698 = 1,
 * 0x0886B68C (fighter, kind), 0x0886E3CC (e1, e2) for the fighter and its owner (+92) and 0x0886DDCC
 * (s0, s1 kept, 0x20 frame). Two copies. */
static void hit_b68c_e3cc_both_at(Cpu *c, uint32_t off, uint32_t kind, uint32_t e1, uint32_t e2,
                                  const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = off == 196 ? (uint32_t)S8(c->r[16] + off) : *B(c->r[16] + off);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + off) = (uint8_t)ARG(0);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0x16;
    *B(c->r[5] + 35) = 0x16;
    ARG(0) = 0x10;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5] + 1) = 0x10;
    ARG(0) = 1;
    *B(c->r[16] + 698) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = kind; c->r[31] = b[0]; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = e1; c->r[6] = e2; c->r[31] = b[1]; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = e1; c->r[6] = e2; c->r[31] = b[2]; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c);
    tail_s0_s1_tails460(c);
}

/* (fighter): step 2, +0x3BB = -1, 0x0886CA2C (fighter, +194), then 0x08861674 (fighter, 0x1E + +194)
 * while its +508 is below 87, else +0x3BB cleared and 0x08861674 (fighter, 6 + +194) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(0893C490, ca2c_1674_by_508) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 7) = 2;
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = 0xFFFFFFFFu;
    c->r[17] = c->r[16] + 0x3B8;
    *B(c->r[17] + 3) = 0xFF;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 87;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 0x1E) & 0xFFFF; f_08861674(c);
    } else {
        *B(c->r[17] + 3) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 6) & 0xFFFF; f_08861674(c);
    }
    tail_s0_s1_tails460(c);
}

/* (fighter): 0x08861848; then unless its +77 is set, +196 one up, in the air (+73 = 1), its speeds set
 * (+96 0x40000, +100 0x48000, +104 -0x800, +108 -0x3800), 0x0886CA2C (fighter, 5) and 0x0886DDCC; else
 * 0x08861848 again and 0x0886DEC8 (s0 kept, 0x20 frame). */
SFA_FUNC(0895E174, f1848_unless_77_leap_ca2c_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DEC8(c);
        frame_s0_out_tails460(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 196) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 96) = 0x40000;
    ARG(0) = 0x48000;
    c->r[5] = 0xFFFFF800u;
    *W(c->r[16] + 100) = 0x48000;
    ARG(0) = 0xFFFFC800u;
    *W(c->r[16] + 104) = 0xFFFFF800u;
    *W(c->r[16] + 108) = 0xFFFFC800u;
    ARG(0) = c->r[16];
    c->r[5] = 5; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails460(c);
}

SFA_FUNC(0895E29C, hit_b68c_5a_e3cc_9_10) {
    static const uint32_t b[4] = { 0x0895E2F0u, 0x0895E300u, 0x0895E310u, 0x0895E318u };
    hit_b68c_e3cc_both_at(c, 196, 0x5A, 9, 0x10, b);
}

/* (fighter): its count at +0x336 one down; once it runs below zero +7 one up, +100 = -0x100000, +104 and
 * +96 cleared and 0x088616EC (fighter, 0xB); until then x (+16) 0x4000 its way (+11), y (+20) up by
 * 0x4000 and 0x08861848 (0x20 frame). */
SFA_FUNC(0890B174, count_336_drift_or_16ec_b) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x334;
    ARG(2) = (uint32_t)S8(ARG(1) + 2) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 2) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = 0xFFF00000u;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *W(ARG(0) + 100) = 0xFFF00000u;
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = 0;
        ARG(1) = 0xB; f_088616EC(c);
        frame_out_tails460(c);
        return;
    }
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) = *W(ARG(0) + 16);
    ARG(1) += ARG(2) != 0 ? 0x4000u : 0xFFFFC000u;
    *W(ARG(0) + 16) = ARG(1);
    ARG(2) = *W(ARG(0) + 20) + 0x4000;
    *W(ARG(0) + 20) = ARG(2); f_08861848(c);
    frame_out_tails460(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set and its count at +82 runs below zero; then +7 one
 * up, +96 = 0x28000 (-0x28000 when its +337 is set) and 0x0886163C (fighter, 2) (0x20 frame). */
SFA_FUNC(0890EA90, by_75_count_82_push_163c_2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { f_08861848(c); frame_out_tails460(c); return; }
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails460(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 337);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) == 0 ? 0x28000u : 0xFFFD8000u;
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = 2; f_0886163C(c);
    frame_out_tails460(c);
}

/* (fighter): a pending +77 cleared with +656 = 0x1F; then when bit 7 of its +75 is set, +7 one up, it
 * takes its owner's (+92) x (+18) and facing (+11), steps 0x70 back from it and 0x088616EC (fighter,
 * 0x1C); else 0x08861848 (0x20 frame). */
SFA_FUNC(08922E08, by_75_behind_owner_16ec_1c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int none = ARG(1) == 0;
    ARG(1) = 0x1F;
    if (!none) {
        *B(ARG(0) + 77) = 0;
        *B(ARG(0) + 656) = 0x1F;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails460(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = *W(ARG(0) + 92);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(2) = *B(ARG(2) + 11);
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) += ARG(2) != 0 ? 0xFFFFFF90u : 0x70u;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = 0x1C; f_088616EC(c);
    frame_out_tails460(c);
}



void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863114(Cpu *c);
void f_08863A50(Cpu *c);
void f_08864740(Cpu *c);
void f_0886AFB0(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_088D2D74(Cpu *c);
void f_088D2E54(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D39D0(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08912FBC(Cpu *c);

static void frame_out_tails461(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): its count at +83 one down; at zero +196 one up, its owner's (+92) +698 = 1, 0x0886B144
 * (fighter, 0x61) and its speeds set (+96 -0x20000, +100 0x50000, +104 0, +108 -0x3C00); otherwise
 * 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(0895E32C, count_83_b144_61_leap_or_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = c->r[16] + 0x52;
    ARG(0) = *W(c->r[16] + 92);
    c->r[6] = (uint32_t)S8(c->r[5] + 1) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 1) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_0886DDCC(c); frame_s0_out_tails461(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    c->r[6] = 1;
    c->r[5] += 1;
    *B(c->r[16] + 196) = (uint8_t)c->r[5];
    *B(ARG(0) + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x61; f_0886B144(c);
    *W(c->r[16] + 96) = 0xFFFE0000u;
    *W(c->r[16] + 100) = 0x50000;
    ARG(0) = 0xFFFFC400u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFC400u;
    frame_s0_out_tails461(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +77 cleared, +7 one up, x (+18) 0x18 its way (+11),
 * in the air (+73 = 1) and its speeds set (+96 0x50000, +104 -0x1000, +100 0x2E000, +108 -0x5400) (s0
 * kept, 0x20 frame). */
SFA_FUNC(0898392C, f1848_if_77_step_18_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0x18u : 0xFFFFFFE8u;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = 1;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0x50000;
        c->r[5] = 0xFFFFF000u;
        *W(c->r[16] + 104) = 0xFFFFF000u;
        ARG(0) = 0x2E000;
        c->r[5] = 0xFFFFAC00u;
        *W(c->r[16] + 100) = 0x2E000;
        *W(c->r[16] + 108) = 0xFFFFAC00u;
    }
    frame_s0_out_tails461(c);
}

/* (fighter): +7 one up, facing (+11) from +697, +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, 2 * +194, one more once its +508 passes the half for +194 at 0x08A95638) (s0
 * kept, 0x20 frame). */
SFA_FUNC(08989AF0, start_3114_ca2c_1674_by_508) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A95638u;
    c->r[6] = ARG(0) + ARG(0);
    c->r[5] = c->r[6] + c->r[5];
    c->r[5] = (uint32_t)S16(c->r[5]);
    c->r[6] = (uint32_t)S16(c->r[16] + 508);
    ARG(0) <<= 1;
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    ARG(0) &= 0xFFFF;
    if (c->r[5] != 0) ARG(0) = (ARG(0) + 1) & 0xFFFF;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails461(c);
}

/* (fighter): step 3, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, 0x18
 * (0x12 when its +78 is clear), 3 more when its +193 is set, plus +194; 0x1D becomes 0x21 unless its
 * +386 is set) (s0 kept, 0x20 frame). */
SFA_FUNC(0899E9FC, step_3_3a50_ca2c_1674_by_78) {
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
    ARG(0) = c->r[5] == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 3) & 0xFFFF;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 386);
    c->r[5] += ARG(0);
    c->r[5] &= 0xFFFF;
    if (c->r[6] == 0) {
        ARG(0) = 0x1D;
        if (c->r[5] == ARG(0)) c->r[5] = 0x21;
    }
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails461(c);
}

/* (fighter): 0x088D3EC0 unless its +77 is set, then 0x08862004; when its +238 is one more than its +11,
 * +7 one up, 0x0886B68C (fighter, 0x47 + +194), 0x088D39D0 (fighter, -0x20, 0x3E), 0x088D2E54 (fighter,
 * 0x34) and 0x088D2D74 (owner +92); then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BADAC, f2004_by_238_b68c_39d0_2e54) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_088D3EC0(c); }
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = *B(c->r[16] + 11) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 238);
    if (c->r[5] == ARG(0)) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] += 0x47;
        ARG(0) = c->r[16]; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE0u; c->r[6] = 0x3E; f_088D39D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0x34; f_088D2E54(c);
        ARG(0) = c->r[17]; f_088D2D74(c);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails461(c);
}

/* (fighter): 0x088D3EC0; 0x08864740 when bit 7 of its +75 is set; else +96 the word for its +76 at
 * 0x08AB1544 its way (+11), +76 cleared and 0x088D31AC, then unless its +373 is set, when 0x0886BB1C
 * says so +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089C050C, f3ec0_dash_by_76_31ac_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_08864740(c); frame_s0_out_tails461(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 0x08AB1544u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    ARG(0) = *W(ARG(0));
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = ARG(0);
    *B(c->r[16] + 76) = 0;
    if (c->r[5] == 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; f_088D31AC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0886BB1C(c);
        int no = c->r[2] == 0;
        ARG(0) = 0xFFFFFFFFu;
        if (!no) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
    }
    frame_s0_out_tails461(c);
}

/* (x, y): v0 = 0 unless x's owner (+92) is in the air (+73), its +573 and +702 are clear and one of the
 * first three bytes of its script (+256) is set; then 0x0886AFB0 (x, owner, y) (0x20 frame). */
SFA_FUNC(0886AD68, owner_script_afb0) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    ARG(3) = ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 73);
    c->r[8] = (uint32_t)S8(ARG(2) + 573);
    ARG(1) = ARG(1) < 1u;
    c->r[9] = (uint32_t)S8(ARG(2) + 702);
    ARG(1) = c->r[8] | ARG(1);
    c->r[8] = ARG(1) | c->r[9];
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    if (c->r[8] != 0) { c->r[2] = 0; frame_out_tails461(c); return; }
    ARG(3) = *W(ARG(2) + 256);
    c->r[8] = *B(ARG(3));
    int any = c->r[8] != 0;
    if (!any) {
        c->r[8] = *B(ARG(3) + 1);
        any = c->r[8] != 0;
        if (!any) {
            ARG(3) = *B(ARG(3) + 2);
            any = ARG(3) != 0;
        }
    }
    ARG(3) = ARG(0);
    if (!any) { c->r[2] = 0; frame_out_tails461(c); return; }
    ARG(0) = ARG(1);
    ARG(1) = ARG(2);
    ARG(2) = ARG(3); f_0886AFB0(c);
    frame_out_tails461(c);
}

/* (fighter): its count at +0x336 one down; once it runs below zero +7 one up, its speeds set (+96
 * 0x18000, +100 0x8A000, +104 0, +108 -0x6000), 0x0886B68C (fighter, 0x45) and 0x088616EC (fighter,
 * 0xA); until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0890AF68, count_336_leap_b68c_45_16ec_a) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 2);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5] + 2) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails461(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x20000;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0x18000;
    *W(c->r[16] + 100) = 0x8A000;
    ARG(0) = 0xFFFFA000u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; c->r[5] = 0x45; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; f_088616EC(c);
    frame_s0_out_tails461(c);
}

/* (fighter): 0x08912FBC; once x (+18) is within 0x60..0x120 of its mark (+108), +7 one up, +1 = 1, x
 * the mark + 0x60 (0x120 when its +337 is set), 0x0887C408 (fighter, +337, 0x20E) and 0x0886163C
 * (fighter, 0x3A); else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0890E480, f2fbc_by_mark_c408_163c_3a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08912FBC(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = *W(c->r[16] + 108);
    c->r[5] -= ARG(0);
    c->r[5] &= 0xFFFF;
    c->r[5] -= 0x60;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < 193;
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails461(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 1;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 1) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = c->r[5] != 0 ? 0x120 : 0x60;
    ARG(0) += c->r[6];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[6] = 0x20E; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 0x3A; f_0886163C(c);
    frame_s0_out_tails461(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, the byte at 0x092E124B = 0x18, 0x0886B68C
 * (fighter, 0x5C + +194), 0x0886E3CC (9, 8) for it and its owner (+92) and +82 = 0x18; then 0x08861848
 * (s0..s2 kept, 0x20 frame). */
SFA_FUNC(08915CE4, if_77_b68c_5c_e3cc_both_82) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        c->r[18] = 0x18;
        *B(ARG(0) + 35) = 0x18;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x5C; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
        *H(c->r[16] + 82) = (uint16_t)c->r[18];
    }
    ARG(0) = c->r[16]; f_08861848(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, when 0x08862004 says so, +7 one up, it lands (y +20 its floor +132,
 * +73 and +77 cleared), 0x0886E3CC (9, 8) for it and its owner (+92) and 0x088616EC (fighter, 0x48);
 * otherwise 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08917678, f2004_land_e3cc_both_16ec_48) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    int land = 0;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08862004(c);
        land = c->r[2] != 0;
    }
    if (!land) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails461(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 16;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x48; f_088616EC(c);
    tail_s0_s1_tails461(c);
}

/* (fighter): x (+16) by +96 its way (+11) toward the target x (+100) and +96 down by +104; once it passes
 * the target, +7 one up, x the target, +82 = 0x28 and +96 cleared (leaf). */
SFA_FUNC(08948AD8, slide_to_100_stop_82_28) {
    c->r[8] = *B(ARG(0) + 11);
    ARG(1) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    ARG(2) = *W(ARG(0) + 100);
    if (c->r[8] != 0) {
        ARG(1) += ARG(3);
        c->r[8] = ARG(2) - ARG(1);
        c->r[8] = (uint32_t)((int32_t)c->r[8] >> 16);
        *W(ARG(0) + 16) = ARG(1);
        ARG(1) = (uint32_t)(int32_t)(int16_t)c->r[8];
    } else {
        ARG(1) -= ARG(3);
        c->r[8] = ARG(2) - ARG(1);
        c->r[8] = (uint32_t)((int32_t)c->r[8] >> 16);
        c->r[8] = (uint32_t)(int32_t)(int16_t)c->r[8];
        *W(ARG(0) + 16) = ARG(1);
        ARG(1) = c->r[8] ^ 0xFFFF;
        ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1);
    }
    c->r[8] = *W(ARG(0) + 104);
    ARG(3) -= c->r[8];
    *W(ARG(0) + 96) = ARG(3);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(1) = *B(ARG(0) + 7);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    *H(ARG(0) + 82) = 0x28;
    *W(ARG(0) + 96) = 0;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D3A64(Cpu *c);
void f_0890CC04(Cpu *c);
void f_0890CC44(Cpu *c);
void f_0896F62C(Cpu *c);

static void frame_out_tails462(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +235 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x088D3A64 (fighter, k + +194) for +194 0..2 (s0 kept, 0x20 frame). Four copies. */
static void start_3114_ca2c_3a64_by_194_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    int pos = (int32_t)ARG(0) > 0;
    c->r[5] = (int32_t)ARG(0) < 2;
    if (!pos) {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = c->r[16];
        if (!neg) { c->r[5] = k; c->r[31] = b[2]; f_088D3A64(c); }
        frame_s0_out_tails462(c);
        return;
    }
    int one = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (one) {
        ARG(0) = c->r[16];
        c->r[5] = k + 1; c->r[31] = b[3]; f_088D3A64(c);
        frame_s0_out_tails462(c);
        return;
    }
    int two = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (two) { c->r[5] = k + 2; c->r[31] = b[4]; f_088D3A64(c); }
    frame_s0_out_tails462(c);
}

/* (fighter): 0x0896F62C; once it is past its owner (+92, x +18, the way it faces +11), +7 one up,
 * 0x0887DD30 (fighter, 0x39) and its speeds set (+96 0x2A000, +100 0x60000, +108 -0x3000); then
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0896B94C, f62c_past_owner_dd30_39_hop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896F62C(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = ARG(0) - c->r[5];
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[6] == 0 ? 0xFFFF : 0;
    ARG(0) = c->r[5] ^ ARG(0);
    ARG(0) &= 0x8000;
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x39; f_0887DD30(c);
        ARG(0) = 0x2A000;
        *W(c->r[16] + 96) = 0x2A000;
        ARG(0) = 0x60000;
        c->r[5] = 0xFFFFD000u;
        *W(c->r[16] + 100) = 0x60000;
        *W(c->r[16] + 108) = 0xFFFFD000u;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails462(c);
}

/* (fighter): +0x342 its +194, +96 = -0x20000, +104 = 0x800, step 3; when y (+22) is below 64, step 1,
 * it stands on its floor (+132), +73 cleared, +100 = 0x49800, +108 = -0x8200 and +82 = 8; then
 * 0x088616EC (fighter, 0x23) (0x20 frame). */
SFA_FUNC(08985F84, push_back_by_22_16ec_23) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    ARG(2) = ARG(0) + 0x33C;
    *B(ARG(2) + 6) = (uint8_t)ARG(1);
    ARG(1) = 0xFFFE0000u;
    ARG(2) = 0x800;
    *W(ARG(0) + 96) = 0xFFFE0000u;
    *W(ARG(0) + 104) = 0x800;
    ARG(1) = 3;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 7) = 3;
    ARG(1) = (int32_t)ARG(2) < 64;
    *W(c->r[29] + 16) = c->r[31];
    int low = ARG(1) != 0;
    ARG(1) = 1;
    if (low) {
        ARG(2) = (uint32_t)S16(ARG(0) + 132);
        *B(ARG(0) + 7) = 1;
        ARG(1) = 0;
        *H(ARG(0) + 22) = (uint16_t)ARG(2);
        *B(ARG(0) + 73) = 0;
        *H(ARG(0) + 20) = 0;
        ARG(1) = 0x49800;
        *W(ARG(0) + 100) = 0x49800;
        ARG(1) = 0xFFFF7E00u;
        ARG(2) = 8;
        *W(ARG(0) + 108) = 0xFFFF7E00u;
        *H(ARG(0) + 82) = 8;
    }
    ARG(1) = 0x23; f_088616EC(c);
    frame_out_tails462(c);
}

SFA_FUNC(089C0394, start_3114_ca2c_3a64_c_c) {
    static const uint32_t b[5] = { 0x089C03C8u, 0x089C03D4u, 0x089C03F0u, 0x089C041Cu, 0x089C042Cu };
    start_3114_ca2c_3a64_by_194_at(c, 0xC, b);
}

/* (fighter): 0x0890CC44; once it is down to its floor (+132), +73 cleared, it stands on it, 0x0887C614
 * and 0x0886469C; before that 0x0890CC04 and 0x0886E3CC (the pair of bytes for its +194 at 0x08A58184,
 * 4) for it and its owner (+92) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890B4E0, cc44_land_469c_or_cc04_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_0890CC44(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
        tail_s0_s1_tails462(c);
        return;
    }
    ARG(0) = c->r[16]; f_0890CC04(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A60000u;
    c->r[17] = c->r[5] - 0x7E7C;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 4; f_0886E3CC(c);
    tail_s0_s1_tails462(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then its owner's (+92) +568 and +698 = 1,
 * 0x0886B144 (fighter, 0x49), +7 one up, its speeds set (+96 -0x20000, +100 0x44000, +104 0, +108
 * -0x4800), in the air (+73 = 1) and 0x088616EC (fighter, 0xD) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890B634, by_75_owner_b144_49_leap_16ec_d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails462(c); return; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[17] = 1;
    *B(ARG(0) + 568) = 1;
    *B(ARG(0) + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x49; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFFFE0000u;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xFFFE0000u;
    ARG(0) = 0x44000;
    *W(c->r[16] + 100) = 0x44000;
    ARG(0) = 0xFFFFB800u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFB800u;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0xD; f_088616EC(c);
    tail_s0_s1_tails462(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D2D54(Cpu *c);
void f_088D2D74(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3968(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0893E0B0(Cpu *c);

static void tail_s0_s1_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +832 cleared, +127 = 0xE, its owner's (+92) +127 = 0x1A, 0x0887DD30 (fighter,
 * 0x68), 0x0886E3CC (fighter, 10, 0x1E) and (owner, 10, 0x3C) and 0x088616EC (fighter, 0x3F, or 0x40
 * with +193 set) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898B734, dd30_68_e3cc_pair_16ec_3f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0xE;
    *W(c->r[16] + 832) = 0;
    *B(c->r[16] + 127) = 0xE;
    ARG(0) = 0x1A;
    *B(c->r[17] + 127) = 0x1A;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x68; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x1E; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x3C; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (set) { c->r[5] = 0x40; f_088616EC(c); }
    else { c->r[5] = 0x3F; f_088616EC(c); }
    tail_s0_s1_tails463(c);
}

/* (fighter): its count at +0x3B9 one down; once it runs below zero +7 one up, 0x08861674 (fighter,
 * 0x38), +0x3BD and +77 cleared and 0x0893E0B0; until then step 1 and 0x08861674 (fighter, 0x18) when
 * bit 4 of +752 is clear, else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0893BF48, count_3b9_1674_38_e0b0_or_18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) + 0x3B8;
    c->r[5] = (uint32_t)S8(c->r[17] + 1);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[17] + 1) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x38; f_08861674(c);
        *B(c->r[17] + 5) = 0;
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; f_0893E0B0(c);
        tail_s0_s1_tails463(c);
        return;
    }
    ARG(0) = *H(c->r[16] + 752) & 0x10;
    int set = ARG(0) != 0;
    ARG(0) = 1;
    if (set) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails463(c); return; }
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x18; f_08861674(c);
    tail_s0_s1_tails463(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +591 cleared, +7 one up,
 * 0x088D36D0, 0x088D2DBC, 0x088D3960 (fighter, 0, 0), 0x088616EC (fighter, 0x17), 0x0886B68C (fighter,
 * 0x4D + +194), 0x088D3968 (fighter, -0x18, 0), 0x088D2D54 and 0x088D2D74 (owner +92); then 0x0886DDCC
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BAED0, f35d0_land_36d0_16ec_17_b68c_4d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 591) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088D36D0(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
        ARG(0) = c->r[16]; c->r[5] = 0x17; f_088616EC(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x4D; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE8u; c->r[6] = 0; f_088D3968(c);
        ARG(0) = c->r[16]; f_088D2D54(c);
        ARG(0) = c->r[17]; f_088D2D74(c);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails463(c);
}

/* (fighter): 0x088D3EC0; when its +77 is 1, +77 = -1 and 0x0886B144 (fighter, 0x2D); then unless its +76
 * is set, +7 one up, in the air (+73 = 1) and its speeds set (+96 0x30000 its way, +11; +104 0, +100
 * 0x40000, +108 -0x6000); then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BAF90, f3ec0_77_b144_2d_leap_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[17] = 1;
    int one = ARG(0) == c->r[17];
    ARG(0) = 0xFFFFFFFFu;
    if (one) {
        *B(c->r[16] + 77) = 0xFF;
        ARG(0) = c->r[16];
        c->r[5] = 0x2D; f_0886B144(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x30000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails463(c);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0890CC04(Cpu *c);
void f_0890CC44(Cpu *c);

static void frame_s0_out_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +656 cleared, +7 one up, 0x0886CA2C (fighter, 5), 0x08837098, +644 = 2, +654 = -1, +78
 * cleared, +0x3A9 = 2, +83 the byte for its +194 at 0x08A66E50, +502 = 1, +0x3A7, +0x3A8 and +237
 * cleared and 0x088616EC (fighter, 0x3A) (s0 kept, 0x20 frame). */
SFA_FUNC(08923164, start_ca2c_5_83_by_194_16ec_3a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 656) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 5; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = 2;
    c->r[5] = 0xFFFFFFFFu;
    *B(c->r[16] + 644) = 2;
    *B(c->r[16] + 654) = 0xFF;
    *B(c->r[16] + 78) = 0;
    c->r[5] = c->r[16] + 0x3A0;
    *B(c->r[5] + 9) = 2;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = 0x08A66E50u;
    ARG(0) += c->r[6];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[6] = c->r[16] + 0x53;
    *B(c->r[6]) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 502) = 1;
    *B(c->r[5] + 7) = 0;
    *B(c->r[5] + 8) = 0;
    *B(c->r[16] + 237) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x3A; f_088616EC(c);
    frame_s0_out_tails464(c);
}

/* (fighter): unless its +77 is set, +237 cleared, +7 one up, 0x0886E294, +573 the byte at 0x08A946AC for
 * its +194 (index 3 unless its +81 is set), in the air (+73 = 1) and +96, +104 the pair of words for
 * +194 at 0x08A946B0; then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08986790, unless_77_e294_573_leap_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0886E294(c);
        c->r[6] = (uint32_t)S8(c->r[16] + 81);
        c->r[5] = 3;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[6] != 0) c->r[5] = ARG(0);
        c->r[6] = 0x08A946ACu;
        c->r[5] += c->r[6];
        c->r[5] = (uint32_t)S8(c->r[5]);
        ARG(0) <<= 1;
        *B(c->r[16] + 573) = (uint8_t)c->r[5];
        c->r[5] = 0x08A90000u;
        c->r[6] = 1;
        ARG(0) <<= 2;
        c->r[5] += 0x46B0;
        *B(c->r[16] + 73) = 1;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails464(c);
}

/* (fighter): 0x0890CC44; on the way down below 0x20000 (+100) the first time (+828 clear) +828 = 1 and
 * 0x088616EC (fighter, 0x10); once +100 is below zero +7 one up, +822 = 0xA and with +194 clear +7 =
 * 0xF, +104 and +96 cleared and 0x088616EC (fighter, 0xB); otherwise 0x0890CC04 and 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(0890B040, cc44_by_rise_16ec_10_or_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_0890CC44(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = (int32_t)ARG(0) < 0x20000;
    int below = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x334;
    if (below) {
        c->r[6] = (uint32_t)S8(c->r[5] + 8);
        if (c->r[6] == 0) {
            ARG(0) = 1;
            *B(c->r[5] + 8) = 1;
            ARG(0) = c->r[16];
            c->r[5] = 0x10; f_088616EC(c);
            frame_s0_out_tails464(c);
            return;
        }
    }
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xA;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16] + 0x334;
        *B(ARG(0) + 2) = 0xA;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        int set = ARG(0) != 0;
        ARG(0) = 0xF;
        if (!set) {
            *B(c->r[16] + 7) = 0xF;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0xB; f_088616EC(c);
        }
        frame_s0_out_tails464(c);
        return;
    }
    ARG(0) = c->r[16]; f_0890CC04(c);
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails464(c);
}

/* (fighter): once bit 7 of its +75 is set, +7 one up, 0x0887C408 (fighter, +337, 0x225) and 0x088616EC
 * (fighter, 0x14); until then 0x0886E3CC (fighter, the byte for +194 at 0x08A58184, 4) and (its opponent
 * (+92), the byte after it, 4), 0x0890CC04 and 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890B584, by_75_c408_225_or_e3cc_pair) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0x225; f_0887C408(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x14; f_088616EC(c);
        tail_s0_s1_tails464(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A60000u;
    c->r[17] = 0x08A58184u;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = c->r[16]; f_0890CC04(c);
    ARG(0) = c->r[16]; f_08861848(c);
    tail_s0_s1_tails464(c);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0896F62C(Cpu *c);

static void frame_s0_out_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): y (+20) by +100 and x (+16) by +96; once y (+22) is down to its floor (+132, as unsigned
 * halves) it stands on it, +7 one up, 0x0887C614, +73 and +235 cleared, +82 = 8 and 0x0886163C (fighter,
 * 0x10); until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0893CD78, drift_land_c614_163c_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = *W(c->r[16] + 16);
    c->r[7] = *W(c->r[16] + 96);
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(c->r[16] + 20) = ARG(0);
    *W(c->r[16] + 16) = c->r[5];
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails465(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_0887C614(c);
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 235) = 0;
    ARG(0) = 8;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = 8;
    ARG(0) = c->r[16];
    c->r[5] = 0x10; f_0886163C(c);
    frame_s0_out_tails465(c);
}

/* (the tail of a fighter step, s0 the fighter, s2 its +192 before): with bit 9 of its +760 set
 * 0x08861674 (fighter, 0x1F, or 0x1E with +78 clear), else 0x08861848; then when its +192 has not
 * changed and its +76 is set, +76 cleared and x (+18) moved by +76 its way (+11); then the caller's s0..s2
 * and ra back and its 0x20 frame gone. */
SFA_FUNC(0894D644, step_tail_by_760_nudge_76) {
    ARG(0) = *H(c->r[16] + 760) & 0x200;
    if (ARG(0) != 0) {
        ARG(1) = (uint32_t)S8(c->r[16] + 78);
        ARG(0) = ARG(1) == 0 ? 0x1E : 0x1F;
        ARG(1) = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; f_08861674(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 192);
    if (ARG(0) != c->r[18]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 76);
        ARG(1) = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        if (ARG(1) != 0) {
            ARG(1) = *B(c->r[16] + 11);
            if (ARG(1) == 0) ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 16) >> 16);
            ARG(1) = (uint32_t)S16(c->r[16] + 18);
            *B(c->r[16] + 76) = 0;
            ARG(0) = ARG(1) + ARG(0);
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): 0x0896F62C; once y (+22) is down to its floor (+132, as unsigned halves), +7 = 4, it stands
 * on it, +16 and +73 cleared, it turns round (+11), x (+18) the x of 0x08821330's answer + the half for
 * its +337 at 0x08A8DD98 and 0x0886163C (fighter, 0x37); before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0896B9E0, f62c_land_turn_by_1330_163c_37) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_0896F62C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int above = c->r[5] != 0;
    c->r[5] = 4;
    if (above) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails465(c); return; }
    *B(c->r[16] + 7) = 4;
    c->r[5] = *B(c->r[16] + 11);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 16) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[5] ^ 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = 0x08A8DD98u;
    ARG(0) += ARG(0);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] += c->r[6];
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = 0x37; f_0886163C(c);
    frame_s0_out_tails465(c);
}

/* (fighter): when its script's (+296) +1 differs from the low byte of its +82, that byte is kept at
 * 0x08B03FA4 and in +82; when nonzero, +10 one up and with an opponent (+92, kept at +832) 0x0887DD30
 * (fighter, that byte) with +92 pointing at itself for the call (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0897AF00, by_script_1_dd30_self) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 296);
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    ARG(0) = *B(ARG(0) + 1);
    c->r[5] &= 0xFF;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    int same = ARG(0) == c->r[5];
    c->r[5] = ARG(0);
    if (same) { tail_s0_s1_tails465(c); return; }
    ARG(0) = 0x08B00000u;
    *B(0x08B03FA4u) = (uint8_t)c->r[5];
    c->r[5] = *B(*W(c->r[16] + 296) + 1) & 0xFF;
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    if (c->r[5] == 0) { tail_s0_s1_tails465(c); return; }
    c->r[5] = *B(0x08B03FA4u);
    c->r[6] = *B(c->r[16] + 10);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    c->r[6] = *W(c->r[16] + 92);
    *B(c->r[16] + 10) = (uint8_t)c->r[5];
    c->r[17] = c->r[16] + 0x334;
    *W(c->r[17] + 12) = c->r[6];
    if (c->r[6] == 0) { tail_s0_s1_tails465(c); return; }
    *W(c->r[16] + 92) = c->r[16];
    c->r[5] = *B(0x08B03FA4u);
    ARG(0) = c->r[16]; f_0887DD30(c);
    ARG(0) = *W(c->r[17] + 12);
    *W(c->r[16] + 92) = ARG(0);
    tail_s0_s1_tails465(c);
}

/* (fighter): +82 one down; once below zero +7 one up, +1 = 1, placed 0x198 (-0x18 with its +337 clear)
 * past the x of 0x08821330's answer and 0x58 above its floor (+132), +96 and +100 = 0x30000, +108 =
 * -0x4445 and in the air (+73 = 1) (s0 kept, 0x20 frame). */
SFA_FUNC(089898F0, count_82_place_by_1330_hop) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = c->r[5] & 0x8000;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 1;
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        ARG(0) += c->r[5] != 0 ? 0x198u : 0xFFFFFFE8u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 0x30000;
        ARG(0) += 0x58;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *W(c->r[16] + 96) = 0x30000;
        ARG(0) = 0xFFFFBBBBu;
        *W(c->r[16] + 100) = 0x30000;
        c->r[5] = 1;
        *W(c->r[16] + 108) = 0xFFFFBBBBu;
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out_tails465(c);
}



void f_08821330(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_08867708(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887CD7C(Cpu *c);
void f_0887CF24(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_0893D0E8(Cpu *c);
void f_0893D1B0(Cpu *c);
void f_0893D5B8(Cpu *c);
void f_0893D964(Cpu *c);
void f_0893DA50(Cpu *c);
void f_0893DAF8(Cpu *c);
void f_0894CC44(Cpu *c);
void f_08961448(Cpu *c);
void f_08987404(Cpu *c);

/* The tail of a fighter's input check (s0 the fighter): the first of four moves that 0x08867708 finds
 * (fighter, its input slot, kind) and whose own check answers; then a fifth check after 0x0886A264 and
 * a sixth after 0x0886A2D8; then the caller's s0 and ra back and its 0x20 frame gone. Two copies. */
typedef struct {
    uint32_t off[4], kind[4];
    void (*try_[6])(Cpu *);
    uint32_t ra[12];
} InputTail;

static void frame_s0_out_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

static void input_tail_moves_at(Cpu *c, const InputTail *t) {
    c->r[5] = c->r[16] + t->off[0];
    for (int k = 0; k < 4; k++) {
        ARG(0) = c->r[16];
        c->r[6] = t->kind[k]; c->r[31] = t->ra[2 * k]; f_08867708(c);
        int found = c->r[2] != 0;
        if (k < 3) c->r[5] = c->r[16] + t->off[k + 1];
        if (found) {
            ARG(0) = c->r[16]; c->r[31] = t->ra[2 * k + 1]; t->try_[k](c);
            if (c->r[2] != 0) goto out;
            if (k < 3) c->r[5] = c->r[16] + t->off[k + 1];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = t->ra[8]; f_0886A264(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = t->ra[9]; t->try_[4](c);
        if (c->r[2] != 0) goto out;
    }
    ARG(0) = c->r[16]; c->r[31] = t->ra[10]; f_0886A2D8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = t->ra[11]; t->try_[5](c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +82 one down; once below zero +7 one up, it turns round (+11), its opponent's (+92) +698
 * = 1, in the air (+73 = 1), 0x0886B144 (fighter, 0x44), its speeds set (+96 0x18000, -0x18000 facing
 * right, +104 0, +100 0x50000, +108 -0x5000) and 0x0886163C (fighter, 0x30) (s0 kept, 0x20 frame). */
SFA_FUNC(08915D7C, count_82_turn_leap_163c_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    c->r[6] = ARG(0) - 1;
    c->r[5] = c->r[6] << 16;
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { frame_s0_out_tails466(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    c->r[6] = *B(c->r[16] + 11);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = 1;
    *B(ARG(0) + 698) = 1;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x44; f_0886B144(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0xFFFE8000u : 0x18000u;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x50000;
    c->r[5] = 0xFFFFB000u;
    *W(c->r[16] + 100) = 0x50000;
    *W(c->r[16] + 108) = 0xFFFFB000u;
    ARG(0) = c->r[16];
    c->r[5] = 0x30; f_0886163C(c);
    frame_s0_out_tails466(c);
}

/* (fighter): +7 = 1, +955 = -1, 0x0886CA2C (fighter, +194); then from a +508 of 87, +7 = 2, 0x08861674
 * (fighter, +194 + 9) and +955 cleared; before that 0x08861674 (fighter, +194 + 0x21 with +386 at -1,
 * else + 0x49) (s0..s2 kept, 0x20 frame). */
SFA_FUNC(0893C624, start_by_508_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *B(c->r[16] + 7) = 1;
    c->r[18] = 0xFFFFFFFFu;
    c->r[17] = c->r[16] + 0x3B8;
    *B(c->r[17] + 3) = 0xFF;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < 87;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] == 0) {
        c->r[5] = 2;
        ARG(0) += 9;
        *B(c->r[16] + 7) = 2;
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; f_08861674(c);
        *B(c->r[17] + 3) = 0;
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        int neg = c->r[5] == c->r[18];
        c->r[5] = ARG(0) + 0x21;
        if (neg) {
            c->r[5] &= 0xFFFF;
            ARG(0) = c->r[16]; f_08861674(c);
        } else {
            c->r[5] = (ARG(0) + 0x49) & 0xFFFF;
            ARG(0) = c->r[16]; f_08861674(c);
        }
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 unless its +77 is 2; then 0x08961448, and when that answers below zero and y
 * (+22) is down to its floor (+132), it stands on it, +196 one up, +73 cleared, 0x0886B68C (fighter,
 * 0x5B), 0x0886E3CC (fighter, 9, 0x10) and (its opponent (+92), 9, 0x10), +74 = 1 and 0x08861848; then
 * 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0895DF54, by_1448_land_b68c_5b_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = c->r[16]; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 196);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x5B; f_0886B68C(c);
            ARG(0) = c->r[16];
            c->r[5] = 9;
            c->r[6] = 0x10; f_0886E3CC(c);
            ARG(0) = c->r[17];
            c->r[5] = 9;
            c->r[6] = 0x10; f_0886E3CC(c);
            ARG(0) = 1;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails466(c);
}

/* Its inputs at +872, +880, +864 and +888 for 0x13, 0x14, 1 and 0xB. */
SFA_FUNC(0893D000, input_tail_moves_7708) {
    static const InputTail t = {
        { 0x368, 0x370, 0x360, 0x378 }, { 0x13, 0x14, 1, 0xB },
        { f_0893DA50, f_0893DAF8, f_0893D964, f_0893D1B0, f_0893D5B8, f_0893D0E8 },
        { 0x0893D010u, 0x0893D020u, 0x0893D038u, 0x0893D048u, 0x0893D060u, 0x0893D070u,
          0x0893D088u, 0x0893D098u, 0x0893D0A8u, 0x0893D0B8u, 0x0893D0C8u, 0x0893D0D8u } };
    input_tail_moves_at(c, &t);
}

/* (fighter): +82 two down and it shakes about its spot at +104/+108 (the high halves) by the half pair
 * for +82's low four bits at 0x08A7904C; once +82 is zero +7 one up, it is back on the spot, 0x0894CC44
 * (fighter, 0x11), +10 cleared, 0x0887CF24 (fighter, fighter + 10) and 0x0886163C (fighter, 0x31);
 * until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089489A4, shake_about_104_cc44_163c_31) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 2;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    c->r[6] = (uint32_t)S16(c->r[16] + 82);
    c->r[7] = 0x08A7904Cu;
    ARG(0) = c->r[6] & 0xF;
    ARG(0) += ARG(0);
    c->r[5] = *W(c->r[16] + 104);
    c->r[7] = ARG(0) + c->r[7];
    c->r[8] = (uint32_t)S16(c->r[7]);
    ARG(0) = *W(c->r[16] + 108);
    c->r[8] = c->r[5] + c->r[8];
    *H(c->r[16] + 18) = (uint16_t)c->r[8];
    c->r[7] = (uint32_t)S16(c->r[7] + 2);
    *W(c->r[29] + 20) = c->r[31];
    c->r[7] = ARG(0) + c->r[7];
    *H(c->r[16] + 22) = (uint16_t)c->r[7];
    if (c->r[6] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails466(c); return; }
    c->r[6] = *B(c->r[16] + 7);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x11; f_0894CC44(c);
    *B(c->r[16] + 10) = 0;
    c->r[5] = c->r[16] + 0xA;
    ARG(0) = c->r[16]; f_0887CF24(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x31; f_0886163C(c);
    frame_s0_out_tails466(c);
}

/* (fighter): with its +912 set, +83 one down and below zero +7 one up, x (+18) the x of 0x08821330's
 * answer (+0x180 facing left), its speeds set (+96 0x60000, +100 0, +104 0, +108 -0x2800), 0x0887C408
 * (fighter, +337, 0x211) and 0x0886163C (fighter, 0x22) (s0 kept, 0x20 frame). */
SFA_FUNC(0896B898, by_390_count_83_place_163c_22) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 0x390);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { frame_s0_out_tails466(c); return; }
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) >= 0) { frame_s0_out_tails466(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    if (c->r[5] == 0) ARG(0) += 0x180;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *W(c->r[16] + 96) = 0x60000;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFFD800u;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *W(c->r[16] + 108) = 0xFFFFD800u;
    ARG(0) = c->r[16];
    c->r[6] = 0x211; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x22; f_0886163C(c);
    frame_s0_out_tails466(c);
}

/* (fighter): 0x08987404; falling (+100 negative) to within 0x20 of its floor (+132) it lands (y on the
 * floor, +73 cleared) and 0x08864740; else from y 64 on with +238 set, +7 one up, +591 = 1, 0x0887D144,
 * 0x0886D468, 0x088370D8 and 0x088616EC (fighter, 0x21); otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0898595C, after_7404_land_4740_or_rise_16ec_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08987404(c);
    c->r[5] = *W(c->r[16] + 100);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        c->r[6] = c->r[5] - 0x20;
        c->r[6] = (int32_t)c->r[6] < (int32_t)ARG(0);
        int high = c->r[6] != 0;
        ARG(0) = (int32_t)ARG(0) < 64;
        if (!high) {
            ARG(0) = 0;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; f_08864740(c);
            frame_s0_out_tails466(c);
            return;
        }
    } else {
        ARG(0) = (int32_t)ARG(0) < 64;
    }
    int go = 0;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 238);
        go = ARG(0) != 0;
    }
    if (!go) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails466(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 591) = 1;
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x21; f_088616EC(c);
    frame_s0_out_tails466(c);
}

/* (fighter): +7 one up, 0x08821330, it faces right (+11 = 1) when (by bits 0..1 of its +362) bit 1 is
 * set, or with both clear it is not past 0xC0 right of that answer's x, else left; 0x0887CD7C, +237 = 1
 * with +81 set (else -1), 0x0887FD2C (fighter, 0x29 with bit 7 of +386 set, else -0x24, 0x72) and
 * 0x088616EC (fighter, 0x22) (s0 kept, 0x20 frame). */
SFA_FUNC(08985E90, face_by_362_cd7c_fd2c_16ec_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; f_08821330(c);
    ARG(0) = *H(c->r[16] + 362);
    c->r[5] = c->r[2];
    c->r[6] = ARG(0) & 3;
    *B(c->r[16] + 11) = 0;
    if (c->r[6] != 0) {
        ARG(0) &= 2;
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (!none) *B(c->r[16] + 11) = 1;
    } else {
        ARG(0) = (uint32_t)S16(c->r[5] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        if (!past) *B(c->r[16] + 11) = 1;
    }
    ARG(0) = c->r[16]; f_0887CD7C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) = c->r[5] != 0 ? 1u : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    ARG(0) = (int32_t)c->r[5] < 0 ? 0x29u : 0xFFFFFFDCu;
    c->r[5] = ARG(0);
    c->r[6] = 0x72;
    ARG(0) = c->r[16]; f_0887FD2C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x22; f_088616EC(c);
    frame_s0_out_tails466(c);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_out_tails467(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) by +96 its way (+11), y (+20) by +100 and +100 by +108; once y (+22) is down to its
 * floor (+132) +7 one up, it stands on it, +73 cleared, 0x0887C614 and 0x0886163C (fighter, the step);
 * until then 0x08861848 (s0 kept, 0x20 frame). Two copies. */
static void arc_land_c614_163c_at(Cpu *c, uint32_t step, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[7] = *B(c->r[16] + 11);
    c->r[6] = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 100);
    c->r[7] = *W(c->r[16] + 108);
    c->r[5] += c->r[6];
    *W(c->r[16] + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); frame_s0_out_tails467(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0887C614(c);
    ARG(0) = c->r[16];
    c->r[5] = step; c->r[31] = b[2]; f_0886163C(c);
    frame_s0_out_tails467(c);
}

/* (fighter): once bit 7 of its +75 is set, +7 one up, its speeds set (+96 -0x20000, +104 0x800, +108
 * -0x8200), +834 one down and while it lasts +7 = 2, +100 = 0x49800 and 0x088616EC (fighter, 0x23), then
 * +100 = 0x93000, +108 = -0x4100 and 0x088616EC (fighter, 0x24); until then 0x08861848 (0x20 frame). */
SFA_FUNC(089861A8, by_75_leap_by_342_16ec) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails467(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = 0xFFFE0000u;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x800;
    *W(ARG(0) + 96) = 0xFFFE0000u;
    *W(ARG(0) + 104) = 0x800;
    ARG(1) = 0xFFFF7E00u;
    *W(ARG(0) + 108) = 0xFFFF7E00u;
    ARG(1) = ARG(0) + 0x33C;
    ARG(2) = (uint32_t)S8(ARG(1) + 6) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 6) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    int out = (int32_t)ARG(1) < 0;
    ARG(1) = 0x90000;
    if (out) {
        ARG(1) = 0x93000;
        ARG(2) = 0xFFFFBF00u;
        *W(ARG(0) + 100) = 0x93000;
        *W(ARG(0) + 108) = 0xFFFFBF00u;
        ARG(1) = 0x24; f_088616EC(c);
    } else {
        ARG(1) = 2;
        *B(ARG(0) + 7) = 2;
        ARG(1) = 0x49800;
        *W(ARG(0) + 100) = 0x49800;
        ARG(1) = 0x23; f_088616EC(c);
    }
    frame_out_tails467(c);
}

SFA_FUNC(0898998C, arc_land_c614_163c_11) {
    static const uint32_t b[3] = { 0x089899F8u, 0x08989A24u, 0x08989A30u };
    arc_land_c614_163c_at(c, 0x11, b);
}

/* (the tail of a fighter step; a1 the level, s0 the fighter): by the level, 0x088D3A64 (fighter, the
 * step): below 2, with bit 1 of +290 set +7 = 2, +100 0x40000, +108 -0x8000 and 0x1E, else +7 = 6, +828
 * cleared and 8 (9 from a +508 of 48); at 2, +7 = 4 and 0xA (+7 = 3 and 0xB from a +508 of 48); above,
 * 0; then the caller's s0, s1 and ra back and its 0x20 frame gone. */
SFA_FUNC(089C3560, step_tail_by_level_3a64) {
    int32_t n = (int32_t)c->r[5];
    ARG(0) = n < 2;
    int low = ARG(0) != 0;
    ARG(0) = n < 3;
    if (low) {
        ARG(0) = *H(c->r[16] + 290) & 2;
        int set = ARG(0) != 0;
        ARG(0) = 2;
        if (set) {
            *B(c->r[16] + 7) = 2;
            ARG(0) = 0x40000;
            c->r[5] = 0xFFFF8000u;
            *W(c->r[16] + 100) = 0x40000;
            *W(c->r[16] + 108) = 0xFFFF8000u;
            ARG(0) = 0x1E;
        } else {
            c->r[5] = (uint32_t)S16(c->r[16] + 508);
            c->r[5] = (int32_t)c->r[5] < 48;
            int under = c->r[5] != 0;
            ARG(0) = 6;
            *B(c->r[16] + 7) = 6;
            ARG(0) = under ? 8 : 9;
            *W(c->r[16] + 828) = 0;
        }
        c->r[5] = ARG(0);
    } else if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)ARG(0) < 48;
        int under = ARG(0) != 0;
        ARG(0) = 3;
        if (under) {
            ARG(0) = 4;
            *B(c->r[16] + 7) = 4;
            ARG(0) = 0xA;
        } else {
            *B(c->r[16] + 7) = 3;
            ARG(0) = 0xB;
        }
        c->r[5] = ARG(0);
    } else {
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_088D3A64(Cpu *c);
void f_08923864(Cpu *c);

static void frame_out_tails468(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at step 0 (+7) +7 = 1, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C
 * (fighter, 2) and 0x08861674 (fighter, 0xA); at step 1 with its +77 set +7 = 2 and x (+18) 0x10 its way,
 * then 0x08861848; at step 2 0x0886469C once bit 7 of +75 is set, else 0x08861848 (s0 kept, 0x20
 * frame). Two copies. */
static void steps_ca2c_2_1674_a_nudge_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[6] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[6];
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
        ARG(0) = c->r[16];
        c->r[5] = 2; c->r[31] = b[1]; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xA; c->r[31] = b[2]; f_08861674(c);
        frame_s0_out_tails468(c);
        return;
    }
    int one = ARG(0) == c->r[5];
    c->r[5] = 2;
    if (one) {
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        int none = c->r[5] == 0;
        ARG(0) += 1;
        if (!none) {
            c->r[5] = *B(c->r[16] + 11);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            ARG(0) += c->r[5] != 0 ? 0x10u : 0xFFFFFFF0u;
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861848(c);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = b[4]; f_0886469C(c); }
        else { ARG(0) = c->r[16]; c->r[31] = b[5]; f_08861848(c); }
    }
    frame_s0_out_tails468(c);
}

/* (fighter): when its +77 is clear, +237 cleared, +7 one up, 0x0886E294, +573 the byte at 0x08A957E0 for
 * its answer, in the air (+73 = 1) and its speeds the four words for +194 at 0x08A957B0 (+96, +104,
 * +100, +108; +96 and +104 turned round facing left); then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0898BE14, by_77_e294_leap_by_194_57b0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0886E294(c);
        ARG(0) = 0x08A957E0u;
        ARG(0) = *B(c->r[2] + ARG(0));
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 4;
        c->r[5] = 0x08A957B0u;
        c->r[6] = 1;
        *B(c->r[16] + 73) = 1;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = c->r[5];
        c->r[5] = *W(ARG(0) + 8);
        c->r[6] = *B(c->r[16] + 11);
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = *W(ARG(0) + 12);
        *W(c->r[16] + 108) = ARG(0);
        if (c->r[6] == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails468(c);
}

/* (fighter): +7 one up, +235 = 1, it faces its +697 (+11), 0x08863114, 0x0886CA2C (fighter, +194),
 * then by +194: 0 0x088D3A64 (fighter, 0xF), 1 (fighter, 0x10), 2 +7 = 2, +96 0x30000 its way, +104 0
 * and (fighter, 0x11) (s0 kept, 0x20 frame). */
SFA_FUNC(089C043C, face_ca2c_3a64_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    int32_t k = (int32_t)ARG(0);
    c->r[5] = k < 2;
    if (k > 0) {
        ARG(0) = k < 3;
        if (c->r[5] != 0) {
            ARG(0) = c->r[16];
            c->r[5] = 0x10; f_088D3A64(c);
        } else {
            int two = ARG(0) != 0;
            ARG(0) = 2;
            if (two) {
                *B(c->r[16] + 7) = 2;
                *W(c->r[16] + 96) = 0x30000;
                ARG(0) = *B(c->r[16] + 11);
                *W(c->r[16] + 104) = 0;
                if (ARG(0) == 0) {
                    ARG(0) = 0 - *W(c->r[16] + 96);
                    *W(c->r[16] + 96) = ARG(0);
                }
                ARG(0) = c->r[16];
                c->r[5] = 0x11; f_088D3A64(c);
            }
        }
    } else {
        ARG(0) = c->r[16];
        if (k == 0) { c->r[5] = 0xF; f_088D3A64(c); }
    }
    frame_s0_out_tails468(c);
}

SFA_FUNC(089092E0, steps_ca2c_2_1674_a_nudge) {
    static const uint32_t b[6] = { 0x08909318u, 0x08909324u, 0x08909330u, 0x08909378u, 0x089093ACu, 0x0890939Cu };
    steps_ca2c_2_1674_a_nudge_at(c, b);
}

/* (fighter): 0x08923864 unless its +77 is 2; at +77 = 1, +7 one up, 0x0886B144 (fighter, 0x4C with its
 * opponent's (+92) +698 set, else 0x4D), +100 cleared and its push (+96 -0x10000 and +104 0x500 facing
 * right, else 0x10000 and -0x500); then 0x08861848 and 0x0886E3CC (opponent, 7, 4) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08923798, by_77_b144_4c_push_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) { ARG(0) = c->r[16]; f_08923864(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 698);
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (set) { c->r[5] = 0x4C; f_0886B144(c); }
        else { c->r[5] = 0x4D; f_0886B144(c); }
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 100) = 0;
        if (ARG(0) != 0) {
            ARG(0) = 0xFFFF0000u;
            c->r[5] = 0x500;
        } else {
            ARG(0) = 0x10000;
            c->r[5] = 0xFFFFFB00u;
        }
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[17];
    c->r[5] = 7;
    c->r[6] = 4; f_0886E3CC(c);
    tail_s0_s1_tails468(c);
}

/* (fighter): +7 one up, +96 and +100 six 256ths of the way to its opponent (+92) (+100 plus 0x8C000),
 * +104 0, +108 -0x7000, facing the opponent (+11) and x (+18) 0x39 that way, y (+22) 0x13 up, and
 * 0x088616EC (fighter, 0x12) (0x20 frame). */
SFA_FUNC(08985AD4, leap_at_opponent_16ec_12) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = *W(ARG(0) + 92);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = *W(ARG(2) + 16);
    ARG(3) = *W(ARG(0) + 16);
    ARG(1) -= ARG(3);
    ARG(3) = ARG(1) + ARG(1);
    ARG(1) += ARG(3);
    ARG(1) += ARG(1);
    ARG(3) = (uint32_t)((int32_t)ARG(1) >> 8);
    *W(ARG(0) + 96) = ARG(3);
    ARG(1) = *W(ARG(2) + 20);
    ARG(2) = *W(ARG(0) + 20);
    ARG(1) -= ARG(2);
    ARG(2) = ARG(1) + ARG(1);
    ARG(1) += ARG(2);
    ARG(1) += ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 8);
    ARG(2) = 0x90000;
    *W(ARG(0) + 100) = ARG(1);
    ARG(2) = 0x8C000;
    ARG(1) += ARG(2);
    *W(ARG(0) + 100) = ARG(1);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) = 0xFFFF9000u;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 108) = 0xFFFF9000u;
    *B(ARG(0) + 11) = 0;
    ARG(1) = ARG(2) + 0x13;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0xFFFFFFC7u;
    if ((int32_t)ARG(3) >= 0) {
        ARG(1) = 1;
        *B(ARG(0) + 11) = 1;
        ARG(1) = 0x39;
    }
    ARG(3) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = ARG(3) + ARG(1);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = 0x12; f_088616EC(c);
    frame_out_tails468(c);
}

/* (fighter): +7 one up, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194), then
 * 0x08861674 (fighter, +194 * 2 + 6, one more when the half for +194 at 0x08A9563E is below its +508), or
 * at +194 = 1 with bit 1 of +290 set +7 = 2 and (fighter, 0x1E) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08989B9C, face_ca2c_1674_by_563e_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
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
    ARG(0) = 0x08A9563Eu;
    c->r[6] = (c->r[5] << 1) + 6;
    c->r[7] = c->r[5] + c->r[5] + ARG(0);
    ARG(0) = c->r[6] & 0xFFFF;
    c->r[6] = (uint32_t)S16(c->r[7]);
    c->r[7] = (uint32_t)S16(c->r[16] + 508);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
    if (c->r[6] != 0) ARG(0) = (ARG(0) + 1) & 0xFFFF;
    int one = c->r[5] == c->r[17];
    c->r[5] = ARG(0);
    if (one) {
        c->r[5] = *H(c->r[16] + 290) & 2;
        int set = c->r[5] != 0;
        c->r[5] = ARG(0);
        if (set) {
            ARG(0) = 2;
            *B(c->r[16] + 7) = 2;
            ARG(0) = 0x1E;
            c->r[5] = 0x1E;
        }
    }
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails468(c);
}

/* (fighter): when its +77 is set, +77 cleared, the round's byte at 0x092E124B = 0x18 and 0x0886B68C
 * (fighter, 0x5B); then once bit 7 of +75 is set +7 one up, in the air (+73 = 1), 0x0886B144 (fighter,
 * 0x5A), its speeds set (+96 0x20000 and +104 -0x500, the other way facing right, +100 0x40000, +108
 * -0x5000) and 0x0886163C (fighter, 0x14); until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08917714, by_77_b68c_5b_by_75_leap_163c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = 0x092E1228u;
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x18;
        *B(c->r[5] + 35) = 0x18;
        ARG(0) = c->r[16];
        c->r[5] = 0x5B; f_0886B68C(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails468(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x5A; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 11);
    if (ARG(0) != 0) {
        ARG(0) = 0xFFFE0000u;
        c->r[5] = 0x500;
    } else {
        ARG(0) = 0x20000;
        c->r[5] = 0xFFFFFB00u;
    }
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = 0x40000;
    c->r[5] = 0xFFFFB000u;
    *W(c->r[16] + 100) = 0x40000;
    *W(c->r[16] + 108) = 0xFFFFB000u;
    ARG(0) = c->r[16];
    c->r[5] = 0x14; f_0886163C(c);
    frame_s0_out_tails468(c);
}

/* (fighter): +7 = 3, it faces right (+11) when (by bits 0..1 of its +362) bit 1 is set, or with both
 * clear it is not past 0xC0 right of 0x08821330's answer; when y (+22) is under 64 it lands on its floor
 * (+20 cleared), +7 = 1, +96 = -0x1000, +104 0, +100 0x60000, +108 -0x8000, +82 = 8; then 0x088616EC
 * (fighter, 0x19) (s0 kept, 0x20 frame). */
SFA_FUNC(08984F6C, face_by_362_low_bounce_16ec_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    *B(c->r[16] + 7) = 3;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = *H(c->r[16] + 362);
    c->r[5] = c->r[2];
    c->r[6] = ARG(0) & 3;
    *B(c->r[16] + 11) = 0;
    if (c->r[6] != 0) {
        ARG(0) &= 2;
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (!none) *B(c->r[16] + 11) = 1;
    } else {
        ARG(0) = (uint32_t)S16(c->r[5] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        if (!past) *B(c->r[16] + 11) = 1;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < 64;
    int low = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (low) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 1;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = 0xFFFFF000u;
        *B(c->r[16] + 7) = 1;
        *W(c->r[16] + 96) = 0xFFFFF000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        c->r[5] = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0x60000;
        ARG(0) = 8;
        *W(c->r[16] + 108) = 0xFFFF8000u;
        *H(c->r[16] + 82) = 8;
        ARG(0) = c->r[16];
    }
    c->r[5] = 0x19; f_088616EC(c);
    frame_s0_out_tails468(c);
}



void f_08821330(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0890CC04(Cpu *c);
void f_0890CC44(Cpu *c);

static void frame_s0_out_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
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
    c->r[16] = ARG(0); c->r[31] = b[0]; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886469C(c);
        frame_s0_out_tails469(c);
        return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { c->r[31] = b[2]; f_08861848(c); frame_s0_out_tails469(c); return; }
    c->r[5] = n; c->r[31] = b[3]; f_0886AE04(c);
    if (c->r[2] == 0) {
        if (clear82) *H(c->r[16] + 82) = 0;
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = fail; c->r[31] = b[4]; f_088616EC(c);
        frame_s0_out_tails469(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[5]; f_08821330(c);
        if (!clear82) *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        int beyond = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        *B(c->r[16] + 11) = beyond ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        if (c->r[5] != 0) *B(c->r[16] + 11) = (ARG(0) & 2) == 0 ? 1 : 0;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    c->r[5] = move; c->r[31] = b[6]; f_088616EC(c);
    frame_s0_out_tails469(c);
}

/* (fighter): 0x0890CC44; above its floor (+132) 0x0890CC04; down on it +7 one up, 0x0887DD30 (fighter,
 * 0x46), 0x0886E3CC (fighter, the byte for +194 at 0x08A58184, 4) and (its opponent (+92), the byte after
 * it, 4), +73 cleared, on the floor, the round's byte at 0x092E124B and its +822 = 0xA and 0x088616EC
 * (fighter, 8) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890AE94, cc44_land_dd30_46_e3cc_pair) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_0890CC44(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0890CC04(c); tail_s0_s1_tails469(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x46; f_0887DD30(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A60000u;
    c->r[17] = 0x08A58184u;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0xA;
    c->r[6] = c->r[16] + 0x334;
    *B(c->r[5] + 35) = 0xA;
    *B(c->r[6] + 2) = 0xA;
    ARG(0) = c->r[16];
    c->r[5] = 8; f_088616EC(c);
    tail_s0_s1_tails469(c);
}

/* (fighter): with bit 7 of its +75 set +82 counts down, 0x088616EC (fighter, 0x20) until zero and then
 * +7 one up and (fighter, 0x22); else when its +77 is set +77 cleared, the round's byte at 0x092E124B =
 * 0x18, 0x0886B68C (fighter, +194 + 0x57) and 0x0886E3CC (fighter, 9, 8) and (its opponent (+92), 9, 8),
 * then 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08917040, by_75_count_82_or_77_hits) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int left = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (left) {
            c->r[5] = 0x20; f_088616EC(c);
        } else {
            c->r[5] = *B(c->r[16] + 7);
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x22; f_088616EC(c);
        }
        tail_s0_s1_tails469(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 0x092E0000u;
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x18;
        c->r[5] = 0x092E1228u;
        *B(c->r[5] + 35) = 0x18;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x57; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 8; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    tail_s0_s1_tails469(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x4B) answers, +7
 * = 3, it faces right (+11) when (with +373 set) it is past 0xC0 right of 0x08821330's answer (as
 * unsigned halves), or (with +373 clear and bits 0..1 of +362 set) bit 1 is set, and 0x088616EC
 * (fighter, 0); else +7 one up and 0x088616EC (fighter, 0x34) (s0 kept, 0x20 frame). */
SFA_FUNC(08923448, by_75_a6d4_4b_face_16ec_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails469(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = 0x4B; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 3;
    if (!got) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x34; f_088616EC(c);
        frame_s0_out_tails469(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (ARG(0) + 0xC0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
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
    ARG(0) = c->r[16];
    c->r[5] = 0; f_088616EC(c);
    frame_s0_out_tails469(c);
}

/* (fighter): +7 one up, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, +194 * 2, one more when (with +373 set or +386 not 1) the half for +194 at
 * 0x08A9BEB0 is below its +508, or (+373 clear, +386 at 1) bit 0 of +290 is clear) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(0899E478, face_ca2c_1674_by_beb0_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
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
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = (c->r[5] << 1) & 0xFFFF;
    int by290 = 0;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by290 = c->r[6] == c->r[17];
    }
    c->r[6] = 0x08AA0000u;
    int more;
    if (by290) {
        c->r[5] = *H(c->r[16] + 290) & 1;
        more = c->r[5] == 0;
    } else {
        c->r[6] = 0x08A9BEB0u;
        c->r[5] = (uint32_t)S16(c->r[5] + c->r[5] + c->r[6]);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        more = c->r[5] != 0;
    }
    c->r[5] = ARG(0);
    if (more) {
        ARG(0) = (ARG(0) + 1) & 0xFFFF;
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails469(c);
}

/* (fighter): the special 0x5A (fail 0x46, else 0x47). */
SFA_FUNC(0891753C, special_5a_face_47) {
    static const uint32_t b[7] = { 0x08917550u, 0x08917560u, 0x08917578u, 0x08917588u,
                                   0x089175A8u, 0x089175C0u, 0x0891761Cu };
    special_ae04_face_at(c, 0x5A, 0x46, 0, 0x47, b);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0890CC04(Cpu *c);
void f_0890CC44(Cpu *c);
void f_08987440(Cpu *c);

static void frame_s0_out_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): +7 = 3, +192 = 2, +235 = 1, 0x08863A50 and 0x0886CA2C (fighter, +194); the move 0x12 (0x18
 * in the air, +78), 3 more with +193 set, plus the side +194, by 0x08861674; on the ground with +386
 * negative, +193 clear and side 2 it restarts at step 1.0.5.0 with +96 = 0x18000 (s0, s1 kept, 0x20
 * frame). */
static void start_move_12_18_side_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 2;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = c->r[5] == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = b[2]; f_08861674(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) != 0) { tail_s0_s1_tails470(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 386);
    if ((int32_t)ARG(0) >= 0) { tail_s0_s1_tails470(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) != 0) { tail_s0_s1_tails470(c); return; }
    int two = (uint32_t)S8(c->r[16] + 194) == c->r[17];
    ARG(0) = 1;
    if (!two) { tail_s0_s1_tails470(c); return; }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 5;
    *B(c->r[16] + 7) = 0;
    ARG(0) = 0x18000;
    *W(c->r[16] + 96) = 0x18000;
    tail_s0_s1_tails470(c);
}

/* Two copies: the fighter (a0): 0x08987440; on reaching the floor +132 +7 one up, the shake (+35 of
 * 0x092E1228), y the floor (+20 and +73 cleared), the opponent's (+92) +698 = 1, 0x0886B68C (fighter,
 * the side's byte of the list) and 0x0886E3CC (_, 4) for it and the opponent with the side's two bytes
 * at 0x08A93D88 (s0, s1 kept, 0x20 frame). */
static void land_shake_b68c_3d88_at(Cpu *c, uint32_t shake, uint32_t list, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = b[0]; f_08987440(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { tail_s0_s1_tails470(c); return; }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(0x092E1228u + 35) = (uint8_t)shake;
    *H(c->r[16] + 22) = *H(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *B(*W(c->r[16] + 92) + 698) = 1;
    c->r[5] = (uint32_t)S8((uint32_t)S8(c->r[16] + 194) + list);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886B68C(c);
    c->r[17] = 0x08A93D88u;
    c->r[5] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17]);
    ARG(0) = c->r[16];
    c->r[6] = 4; c->r[31] = b[2]; f_0886E3CC(c);
    c->r[6] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17] + 1);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = c->r[6];
    c->r[6] = 4; c->r[31] = b[3]; f_0886E3CC(c);
    tail_s0_s1_tails470(c);
}

/* (fighter): the same start as 0x089584C8. */
SFA_FUNC(089B07FC, start_move_12_18_side_b) {
    static const uint32_t b[3] = { 0x089B0830u, 0x089B083Cu, 0x089B0874u };
    start_move_12_18_side_at(c, b);
}

/* (fighter): on reaching the floor +132 +7 one up, the shake (+35 of 0x092E1228 = 0x1E), y the floor
 * (+20 and +73 cleared), the opponent's (+92) +698 = 1, 0x0886B68C (fighter, +194 + 0x5C) and 0x0886E3CC
 * (_, 4) for it and the opponent with the side's two bytes at 0x08A93D88; then 0x08987440 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0898510C, land_shake_e3cc_3d88) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(0x092E1228u + 35) = 0x1E;
        *H(c->r[16] + 22) = *H(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        *B(*W(c->r[16] + 92) + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0x5C; f_0886B68C(c);
        c->r[17] = 0x08A93D88u;
        c->r[5] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17]);
        ARG(0) = c->r[16];
        c->r[6] = 4; f_0886E3CC(c);
        c->r[6] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17] + 1);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = c->r[6];
        c->r[6] = 4; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08987440(c);
    tail_s0_s1_tails470(c);
}

/* (fighter): +7 one up, +235 = 1, +11 = +697, 0x08863114 and 0x0886CA2C (fighter, +194); side 2 with
 * +193 clear and bit 1 of +290 set dashes (+7 = 2, speed (0x90000, -0x9000), the move 0x1E); else the
 * move (+194 * 2 + 0x18, plus 6 with +193 set) / 2, both by 0x08861674 (s0 kept, 0x20 frame). */
SFA_FUNC(0896C1B8, start_move_half_or_dash) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) == 0) {
        c->r[6] = 2;
        if (c->r[5] == c->r[6]) {
            c->r[6] = *H(c->r[16] + 290) & 2;
            if (c->r[6] != 0) {
                ARG(0) = 2;
                *B(c->r[16] + 7) = 2;
                *W(c->r[16] + 96) = 0x90000;
                *W(c->r[16] + 104) = 0xFFFF7000u;
                ARG(0) = c->r[16];
                c->r[5] = 0x1E; f_08861674(c);
                frame_s0_out_tails470(c);
                return;
            }
        }
    }
    c->r[5] = ((c->r[5] << 1) + 0x18) & 0xFFFF;
    if (ARG(0) != 0) c->r[5] = (c->r[5] + 6) & 0xFFFF;
    c->r[5] = ((uint32_t)((int32_t)c->r[5] >> 1)) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails470(c);
}

/* (fighter): 0x0890CC44; below up speed 0x20000 with +0x33C clear it is set and the move 0xF; else, once
 * falling, +7 one up, +100 = -0x80000, 0x0887C408 (fighter, +337, 0x20A), 0x0886E3CC (_, 4) for it and
 * the opponent (+92) with the side's two bytes at 0x08A58184 and the move 7; then 0x0890CC04 and
 * 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890ADA8, rise_then_fall_8184) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_0890CC44(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = (int32_t)ARG(0) < (int32_t)0x20000;
    int low = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x334;
    if (low) {
        c->r[6] = (uint32_t)S8(c->r[5] + 8);
        if (c->r[6] == 0) {
            ARG(0) = 1;
            *B(c->r[5] + 8) = 1;
            ARG(0) = c->r[16];
            c->r[5] = 0xF; f_088616EC(c);
            tail_s0_s1_tails470(c);
            return;
        }
    }
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *W(c->r[16] + 100) = 0xFFF80000u;
        ARG(0) = c->r[16];
        c->r[6] = 0x20A; f_0887C408(c);
        c->r[17] = 0x08A58184u;
        c->r[5] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17]);
        ARG(0) = c->r[16];
        c->r[6] = 4; f_0886E3CC(c);
        c->r[6] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17] + 1);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = c->r[6];
        c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 7; f_088616EC(c);
    }
    ARG(0) = c->r[16]; f_0890CC04(c);
    ARG(0) = c->r[16]; f_08861848(c);
    tail_s0_s1_tails470(c);
}

/* (fighter): the landing with shake 0x1E and the list at 0x08A9465C. */
SFA_FUNC(089860CC, land_shake_1e_465c) {
    static const uint32_t b[4] = { 0x089860E4u, 0x08986154u, 0x08986174u, 0x08986194u };
    land_shake_b68c_3d88_at(c, 0x1E, 0x08A9465Cu, b);
}

/* (fighter): the landing with shake 0x3C and the list at 0x08A94660. */
SFA_FUNC(089862B4, land_shake_3c_4660) {
    static const uint32_t b[4] = { 0x089862CCu, 0x0898633Cu, 0x0898635Cu, 0x0898637Cu };
    land_shake_b68c_3d88_at(c, 0x3C, 0x08A94660u, b);
}



void f_08822EAC(Cpu *c);
void f_08837098(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886AAE8(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08873BF0(Cpu *c);
void f_0887C408(Cpu *c);

static void frame_out_tails471(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* |a| < lim on halves, the way the code does it (the negation also kept to a half). */
static uint32_t half_abs_below(uint32_t d, int32_t lim) {
    d = (uint32_t)(int32_t)(int16_t)d;
    if ((int32_t)d < 0) d = (uint32_t)(int32_t)(int16_t)(0 - d);
    return (int32_t)d < lim;
}

/* (fighter, target, slot): with the target on the ground (+73), not busy (+135) and no pause (+14 of
 * 0x092E1228), and its +256 entry with any of its first three bytes set and a fourth (n), the hit check
 * 0x08873BF0 (fighter, target, the fighter's +224 row for the slot (0x20 bytes), the target's +220 box n
 * (8 bytes)) and on a hit 0x0886AAE8 (fighter, target, that row) with r2 = 1; else r2 = 0 (s0..s2 kept,
 * 0x20 frame). */
SFA_FUNC(088D32F4, grab_check_3bf0_aae8) {
    c->r[29] -= 0x20;
    c->r[7] = (uint32_t)S8(c->r[5] + 73);
    c->r[8] = (uint32_t)S8(0x092E1228u + 14);
    c->r[9] = (uint32_t)S8(c->r[5] + 135);
    c->r[7] = c->r[8] | c->r[7];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[7] |= c->r[9];
    c->r[17] = ARG(0);
    c->r[16] = c->r[5];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = c->r[6];
    int ok = c->r[7] == 0;
    if (ok) {
        ARG(0) = *W(c->r[16] + 256);
        c->r[5] = *B(ARG(0));
        if (c->r[5] == 0) c->r[5] = *B(ARG(0) + 1);
        if (c->r[5] == 0) c->r[5] = *B(ARG(0) + 2);
        ok = c->r[5] != 0;
        if (ok) { ARG(0) = *B(ARG(0) + 3); ok = ARG(0) != 0; }
    }
    if (ok) {
        c->r[5] = *W(c->r[17] + 224);
        c->r[7] = *W(c->r[16] + 220);
        ARG(0) <<= 2;
        c->r[18] <<= 5;
        ARG(0) += ARG(0);
        c->r[18] = c->r[5] + c->r[18];
        c->r[7] += ARG(0);
        ARG(0) = c->r[17];
        c->r[5] = c->r[16];
        c->r[6] = c->r[18]; f_08873BF0(c);
        int hit = c->r[2] != 0;
        ARG(0) = c->r[17];
        if (hit) {
            c->r[5] = c->r[16];
            c->r[6] = c->r[18]; f_0886AAE8(c);
            c->r[2] = 1;
        } else {
            c->r[2] = 0;
        }
    } else {
        c->r[2] = 0;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with the opponent (+92) within 160 across and
 * 96 up and +537 clear +7 one up and the move 0x1B; else +7 = 3, +656 = 0x1F, +573 = 8 and the move
 * 0x1C (0x20 frame). */
SFA_FUNC(08922D20, grab_if_near_1b_1c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) {
        f_08861848(c);
        frame_out_tails471(c);
        return;
    }
    ARG(2) = *W(ARG(0) + 92);
    ARG(3) = (uint32_t)S16(ARG(2) + 18);
    ARG(1) = half_abs_below((uint32_t)S16(ARG(0) + 18) - ARG(3), 161);
    int near = 0;
    if (ARG(1) != 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 537);
        if (ARG(1) == 0) {
            ARG(2) = (uint32_t)S16(ARG(2) + 22);
            ARG(1) = half_abs_below((uint32_t)S16(ARG(0) + 22) - ARG(2), 97);
            near = ARG(1) != 0;
        }
    }
    if (near) {
        ARG(2) = *B(ARG(0) + 7) + 1;
        ARG(1) = 0x1B;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        f_088616EC(c);
        frame_out_tails471(c);
        return;
    }
    ARG(2) = 0x1F;
    *B(ARG(0) + 7) = 3;
    ARG(1) = 8;
    *B(ARG(0) + 656) = 0x1F;
    *B(ARG(0) + 573) = 8;
    ARG(1) = 0x1C; f_088616EC(c);
    frame_out_tails471(c);
}

/* (fighter): at step 0 +7 = 1, +262 and +235 = 1 (on the ground +254 one down), +696 cleared and, unless
 * +0x33C is set, a new object 0x08822EAC (0x20, +338) it owns and holds (+88 both ways) with +1 = 1 and
 * its +12..+14, the move 0x2A (0x29 without one) by 0x088616EC; at step 1 0x0886469C once bit 7 of +75
 * is set, else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08986420, start_spawn_20_move_2a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) != 0) {
        if (ARG(0) == c->r[17]) {
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); }
            else { ARG(0) = c->r[16]; f_08861848(c); }
        }
        tail_s0_s1_tails471(c);
        return;
    }
    *B(c->r[16] + 7) = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 80);
    *B(c->r[16] + 262) = 1;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254) - 1;
        *B(c->r[16] + 254) = (uint8_t)ARG(0);
    }
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 696) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 0x33C);
    c->r[17] = 0x29;
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 338) & 0xFF;
        ARG(0) = 0x20; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 1;
            *W(ARG(0) + 88) = c->r[16];
            *B(ARG(0) + 12) = *B(c->r[16] + 12);
            c->r[17] = 0x2A;
            *B(ARG(0) + 13) = *B(c->r[16] + 13);
            c->r[5] = *B(c->r[16] + 14);
            *B(ARG(0) + 14) = (uint8_t)c->r[5];
            *W(c->r[16] + 88) = ARG(0);
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; f_088616EC(c);
    tail_s0_s1_tails471(c);
}

/* (fighter): +7 one up, +11 = +697, +235 = 1, 0x08863114 and 0x0886CA2C (fighter, +194); then the move
 * +194 * 2 + 6 by 0x08861674, one more when +373 is set or +386 is not 1 and the side's half at
 * 0x08A8DD9C is below +508, else when bit 0 of +290 is clear (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0896C084, start_move_6_by_dd9c) {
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
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 1;
    uint32_t ra;
    int strong;
    if (S8(c->r[16] + 373) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17]) {
        c->r[5] = *H(c->r[16] + 290) & 1;
        strong = c->r[5] == 0;
        ra = strong ? 0x0896C104u : 0x0896C118u;
    } else {
        c->r[6] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
        c->r[5] = *H(ARG(0) + 0x08A8DD9Cu);
        strong = (int32_t)c->r[5] < (int32_t)c->r[6];
        ra = strong ? 0x0896C168u : 0x0896C154u;
    }
    c->r[5] = (ARG(0) + (strong ? 7 : 6)) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = ra; f_08861674(c);
    tail_s0_s1_tails471(c);
}

/* (fighter): +7 one up, +262 = 1, turned (+11) and moved 0x50 its new way, +0x340 and +123 cleared,
 * +0x33E the side's half at 0x08A945F4, the speeds from the side's row of four words at 0x08A945C4,
 * 0x0886CA2C (fighter, 7), 0x08837098, 0x0887C408 (fighter, +337, 0x20E) and the move 0x1D (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089852A4, turn_launch_45c4_1d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 11) ^ 1;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[6] = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5] != 0 ? 0x50 : 0xFFFFFFB0u;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = c->r[16] + 0x33C;
    *H(c->r[16] + 18) = (uint16_t)(c->r[5] + ARG(0));
    *B(c->r[6] + 4) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = 0x08A945F4u;
    *B(c->r[16] + 123) = 0;
    c->r[5] = (uint32_t)S16(ARG(0) * 2 + c->r[7]);
    *H(c->r[6] + 2) = (uint16_t)c->r[5];
    c->r[5] = (ARG(0) << 4) + 0x08A945C4u;
    *W(c->r[16] + 96) = *W(c->r[5]);
    *W(c->r[16] + 100) = *W(c->r[5] + 4);
    *W(c->r[16] + 104) = *W(c->r[5] + 8);
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) = c->r[16];
    c->r[5] = 7;
    *W(c->r[16] + 108) = c->r[6];
    f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x20E; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x1D; f_088616EC(c);
    frame_s0_out_tails471(c);
}

/* (fighter): +192 = 2, +7 = 3, +235 = 1, 0x08863A50 and 0x0886CA2C (fighter, +194); over 0x50 above the
 * floor, rising (+78 positive), +193 set, side 1 and bit 2 of +290 restart at step 1.0.5.0 with the move
 * 0x21; else the move side + 0x12 (0x18 with +78 set), 3 more with +193 set, by 0x08861674 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(088F6F9C, start_air_12_18_or_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[5] = 3;
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 0x50;
    c->r[7] = (int32_t)ARG(0) < (int32_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int special = c->r[7] != 0 && (int32_t)c->r[6] > 0 && ARG(0) != 0 && c->r[5] == c->r[17];
    if (special) { c->r[7] = *H(c->r[16] + 290) & 4; special = c->r[7] != 0; }
    if (special) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 5;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x21; f_08861674(c);
        tail_s0_s1_tails471(c);
        return;
    }
    c->r[7] = c->r[6];
    c->r[6] = c->r[7] != 0 ? 0x18 : 0x12;
    c->r[7] = ARG(0);
    ARG(0) = c->r[7] != 0 ? c->r[6] + 3 : c->r[6];
    c->r[5] = (ARG(0) + c->r[5]) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails471(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): with +75 positive (or bit 7 clear) 0x08861848; else with 0x0886A6D4
 * (fighter, n0, or n1 with +193 set) failing +7 one up and the fail move; else +7 = 3, it faces away from the 0x08821330 object when beyond its
 * x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 set faces left), and the move m0 (m1 with +193
 * set) (s0 kept, 0x20 frame). */
static void special_face_two_moves_at(Cpu *c, int bit7, uint32_t n0, uint32_t n1, uint32_t fail,
                                        uint32_t m0, uint32_t m1, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (bit7 ? (c->r[5] & 0x80) == 0 : (int32_t)c->r[5] > 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out_tails472(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? n1 : n0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = fail; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails472(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        else *B(c->r[16] + 11) = 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[6] = ARG(0) & 3;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (c->r[6] != 0) {
            int left = (ARG(0) & 2) != 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = left ? 1 : 0;
        }
    }
    int air = c->r[5] != 0;
    ARG(0) = c->r[16];
    c->r[5] = air ? m1 : m0; c->r[31] = air ? b[4] : b[5]; f_088616EC(c);
    frame_s0_out_tails472(c);
}

/* (fighter): the special 0x26 / 0x27 with the moves 3 / 4. */
SFA_FUNC(089A5018, special_26_27_face_3_4) {
    static const uint32_t b[6] = { 0x089A5038u, 0x089A505Cu, 0x089A507Cu, 0x089A5098u, 0x089A5110u, 0x089A5100u };
    special_face_two_moves_at(c, 0, 0x26, 0x27, 1, 3, 4, b);
}

/* (fighter): with 0x08862004 holding it lands (y the floor +132, 0x0887C614, +73 and +20 cleared) and
 * 0x0886469C; until bit 7 of +75 is set 0x08861848; then the special 0x0886AE04 (fighter, 0x4C), failing
 * with +7 one up and the move 0x34; else +7 = 3, it faces away from the 0x08821330 object when beyond its
 * x + 0xC0 (as halves, with +373 set) or by bits 0..1 of +362, +100 cleared and the move 1 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(08923624, land_or_special_4c_face_1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) = c->r[16];
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        f_0887C614(c);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_0886469C(c);
        tail_s0_s1_tails472(c);
        return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { f_08861848(c); tail_s0_s1_tails472(c); return; }
    c->r[5] = 0x4C; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x34; f_088616EC(c);
        tail_s0_s1_tails472(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    c->r[17] = 1;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
        ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        *B(c->r[16] + 11) = ARG(0) != 0 ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) *B(c->r[16] + 11) = ARG(0) != 0 ? 0 : 1;
    }
    *W(c->r[16] + 100) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 1; f_088616EC(c);
    tail_s0_s1_tails472(c);
}



void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861BCC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864D40(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D34F4(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_out_tails473(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): with +75 not negative just 0x08861848; at +194 = 2 the 0x13 step (+96 0x80000,
 * +104 0, 0x0887C408 with +337 and 0x225, the two bytes of the given table at +194 by 0x0886E3CC for the
 * fighter and its +92, then step 0x2E), otherwise 0x0886B144 (0x44), the next step at +7 with speeds
 * (-0x20000, 0x44000, 0, -0x4800), +73 set and step 0xD (s0, s1 and ra kept at +16, 0x20 frame). */
static void thrown_step_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        c->r[31] = b[0]; f_08861848(c);
    } else if ((uint32_t)S8(c->r[16] + 194) == 2) {
        *B(c->r[16] + 7) = 0x13;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = c->r[16]; c->r[6] = 0x225;
        c->r[31] = b[1]; f_0887C408(c);
        c->r[17] = table;
        ARG(0) = (uint32_t)S8(c->r[16] + 194) + c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16]; c->r[6] = 4;
        c->r[31] = b[2]; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194) + c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = c->r[6]; c->r[6] = 4;
        c->r[31] = b[3]; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x2E;
        c->r[31] = b[4]; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[5] = 0x44;
        c->r[31] = b[5]; f_0886B144(c);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *W(c->r[16] + 96) = 0xFFFE0000u;
        *W(c->r[16] + 100) = 0x44000;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFB800u;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0xD;
        c->r[31] = b[6]; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with bit 2 of +290 and under 0x30 above the floor it restarts at step 1.0.5.0 with
 * 0x0886CA2C (fighter, 2) and the move +194 + 0x31; else 0x0886CA2C (fighter, +194) and the move side +
 * 0xF (0x15 in the air, +78), 0x18 more unless the side's half at 0x08A743CE is below +508, by
 * 0x08861674 (s0 kept, 0x20 frame). */
SFA_FUNC(0893CBDC, start_move_f_15_by_43ce) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 290);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 4;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
        c->r[5] = ((uint32_t)S16(c->r[16] + 132) + 0x30) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int near = ARG(0) == 0;
        ARG(0) = 1;
        if (near) {
            *B(c->r[16] + 4) = 1;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 5;
            *B(c->r[16] + 7) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 2; f_0886CA2C(c);
            c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x31) & 0xFFFF;
            ARG(0) = c->r[16]; f_08861674(c);
            frame_s0_out_tails473(c);
            return;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0) != 0 ? 0x15 : 0xF;
    c->r[7] = 0x08A70000u;
    ARG(0) = c->r[6] + c->r[6];
    c->r[7] = ARG(0) + 0x08A743CEu;
    c->r[8] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
    c->r[7] = *H(c->r[7]);
    c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[8];
    ARG(0) = c->r[5];
    if (c->r[7] == 0) ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[5] + 0x18);
    c->r[5] = (ARG(0) + c->r[6]) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails473(c);
}

/* (fighter): the intro steps (+6): 0 → +11 = +697 and 0x0886163C (fighter, 0); 1 → on with no pause
 * (+28 of 0x092E1228) and 0x08861848; 2 → +82 = 0x78 and the move 0x28 (0x29 with +76 of 0x092E1228 set);
 * 3 → +82 counts down and at zero sets the fighter's bit (+337) in +11 of 0x092E1228, with 0x08861848
 * (0x20 frame). */
SFA_FUNC(08948D80, intro_steps_28_29) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 1;
    if (ARG(2) == 0) {
        ARG(1) = 1;
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 6) = 1;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        ARG(1) = 0; f_0886163C(c);
        frame_out_tails473(c);
        return;
    }
    ARG(3) = 2;
    if (ARG(2) == ARG(1)) {
        ARG(1) = (uint32_t)S8(0x092E1228u + 28);
        int wait = ARG(1) != 0;
        ARG(1) = ARG(2) + 1;
        if (!wait) *B(ARG(0) + 6) = (uint8_t)ARG(1);
        f_08861848(c);
        frame_out_tails473(c);
        return;
    }
    if (ARG(2) == ARG(3)) {
        ARG(3) = 3;
        ARG(1) = ARG(2) + 1;
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
        ARG(2) = 0x78;
        ARG(1) = 0x092E1228u;
        *H(ARG(0) + 82) = 0x78;
        ARG(1) = (uint32_t)S8(ARG(1) + 76);
        int alt = ARG(1) != 0;
        ARG(1) = alt ? 0x29 : 0x28; c->r[31] = alt ? 0x08948E34u : 0x08948E20u; f_0886163C(c);
        frame_out_tails473(c);
        return;
    }
    ARG(3) = 3;
    if (ARG(2) != ARG(3)) { frame_out_tails473(c); return; }
    ARG(2) = (uint32_t)S16(ARG(0) + 82);
    int zero = ARG(2) == 0;
    ARG(2) -= 1;
    if (!zero) {
        ARG(3) = ARG(2) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)((int32_t)ARG(3) >> 16);
        int left = ARG(2) != 0;
        ARG(3) = 0x092E0000u;
        if (!left) {
            ARG(2) = (uint32_t)S8(ARG(0) + 337);
            ARG(3) += 0x1228;
            c->r[8] = (uint32_t)S8(ARG(3) + 11);
            ARG(1) = ARG(1) << (ARG(2) & 31);
            ARG(1) |= c->r[8];
            *B(ARG(3) + 11) = (uint8_t)ARG(1);
        }
    }
    f_08861848(c);
    frame_out_tails473(c);
}

/* (fighter): 0x08861BCC with its opponent (+92) pressed 3 down (and, every fourth frame by +820, 0xC
 * back up with 0x0886B68C (fighter, 0x6F) and 0x0886E3CC (9, 4) for both); the wait +82 one down and
 * when out +7 one up, 0x0886DDCC, 0x0886B144 (fighter, +194 + 0x70), the move 0x28 and 0x0886E3CC (9, 8)
 * for both; else 0x08861848 unless +52 of 0x092E1228 is set (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089A4E20, press_opp_then_release_28) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08861BCC(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 22) - 3;
    *H(c->r[17] + 22) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[16] + 820) - 1;
    *W(c->r[16] + 820) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        *W(c->r[16] + 820) = 3;
        c->r[5] = (uint32_t)S16(c->r[17] + 22) + 0xC;
        ARG(0) = c->r[16];
        *H(c->r[17] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x6F; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 4; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int waiting = (int32_t)ARG(0) >= 0;
    ARG(0) = 0x092E0000u;
    if (waiting) {
        ARG(0) = (uint32_t)S8(0x092E1228u + 52);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
        tail_s0_s1_tails473(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7) + 1;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    f_0886DDCC(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0x70;
    ARG(0) = c->r[16]; f_0886B144(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x28; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 8; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 9;
    c->r[6] = 8; f_0886E3CC(c);
    tail_s0_s1_tails473(c);
}

/* (fighter): the thrown step with its table at 0x08A58184. */
SFA_FUNC(0890B3D0, thrown_step_8184) {
    static const uint32_t b[7] = { 0x0890B3F4u, 0x0890B430u, 0x0890B450u, 0x0890B470u, 0x0890B47Cu,
                                   0x0890B48Cu, 0x0890B4CCu };
    thrown_step_at(c, 0x08A58184u, b);
}

/* (fighter): +656 cleared; a +123 hit clears itself and runs the +0x3A9 count down, step 0x3B when it
 * goes below 0; then the +83 timer run down: while it lasts and +11 is not +238 - 1 the x speed (+96) is
 * added, 0x08864D40, +78 flipped and added into +13, and 0x08861848; at its end (or at +11 = +238 - 1)
 * the next step at +7, 0x08864D40, the y half (+20) 0 and +22 from +132, +73 clear and step 0x3C. */
SFA_FUNC(0892328C, hit_then_slide_step) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *B(ARG(0) + 656) = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 123) = 0;
        c->r[5] = c->r[16] + 0x3A0;
        ARG(0) = (uint32_t)S8(c->r[5] + 9);
        if ((int32_t)ARG(0) >= 0) {
            ARG(0) -= 1;
            *B(c->r[5] + 9) = (uint8_t)ARG(0);
            if ((int8_t)ARG(0) < 0) {
                ARG(0) = c->r[16]; c->r[5] = 0x3B;
                f_088616EC(c);
            }
        }
    }
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    int ended = (int8_t)c->r[5] < 0;
    if (!ended) {
        ARG(0) = (uint32_t)S8(c->r[16] + 238) - 1;
        c->r[5] = *B(c->r[16] + 11);
        ended = ARG(0) == c->r[5];
    }
    if (!ended) {
        c->r[6] = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 16) + c->r[6];
        *W(c->r[16] + 16) = c->r[5];
        ARG(0) = c->r[16];
        f_08864D40(c);
        c->r[5] = *B(c->r[16] + 13);
        *B(c->r[16] + 78) = (uint8_t)((uint32_t)S8(c->r[16] + 78) ^ 1);
        c->r[6] = (uint32_t)S8(c->r[16] + 78);
        c->r[5] += c->r[6];
        *B(c->r[16] + 13) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        f_08861848(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        f_08864D40(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x3C;
        f_088616EC(c);
    }
    frame_s0_out_tails473(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; at 1 a landing (+73 clear, 0x088D36D0, 0x088D2DBC,
 * 0x088D3960 with 0, 0 and 0x0886469C); otherwise a +77 hit (cleared) moves +18 by 4, 8 or 12 (+194 0,
 * 1, 2) the facing way and, when 0x0886AE04 takes step +194 + 0x4D, the next step at +7, 0x088D34F4 (4),
 * step 0x16 and 0x0886DDCC. */
SFA_FUNC(089BABF0, land_or_shove_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    c->r[17] = 1;
    if (c->r[2] == c->r[17]) {
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_088D36D0(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0;
        f_088D3960(c);
        ARG(0) = c->r[16]; f_0886469C(c);
        tail_s0_s1_tails473(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 77) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if ((int32_t)c->r[6] > 0) c->r[5] = c->r[6] == 1 ? 8 : c->r[6] == 2 ? 0xC : 0;
        else if (c->r[6] == 0) c->r[5] = 4;
        c->r[7] = *B(c->r[16] + 11);
        ARG(0) = c->r[7] == 0 ? ARG(0) - c->r[5] : ARG(0) + c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        c->r[5] = c->r[6] + 0x4D;
        ARG(0) = c->r[16]; f_0886AE04(c);
        if (c->r[2] == c->r[17]) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[5] = 4;
            f_088D34F4(c);
            ARG(0) = c->r[16]; c->r[5] = 0x16;
            f_088616EC(c);
            ARG(0) = c->r[16]; f_0886DDCC(c);
        }
    }
    tail_s0_s1_tails473(c);
}



void f_08821330(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_089A648C(Cpu *c);

static void frame_s0_out_tails474(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +373 and +491 bit 8 the reset (+4 1, +5 0, +6 7, +7 0, +236 5, +235 1, +196 0) and
 * 0x089A648C; otherwise step 3 with +235 set, 0x08863A50, 0x0886CA2C (+194) and 0x08861674 with +194 plus
 * 0x12 (0x18 in the air, +78; 3 more with +193), or 0x1E for +194 2 in the air without +193 with pad +290
 * bit 4. */
SFA_FUNC(089A5B9C, crouch_or_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] != 0 && (S8(c->r[16] + 491) & 8)) {
        c->r[5] = 1;
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 5;
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 196) = 0;
        c->r[5] = 5;
        ARG(0) = c->r[16]; f_089A648C(c);
        frame_s0_out_tails474(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    c->r[7] = c->r[6];
    if (c->r[6] != 0 && c->r[5] == 0 && (*H(c->r[16] + 290) & 4) && ARG(0) == 2) {
        ARG(0) = 0x1E;
    } else {
        c->r[6] = c->r[7] != 0 ? 0x18 : 0x12;
        c->r[7] = c->r[5];
        c->r[5] = c->r[7] != 0 ? (uint32_t)(int32_t)(int16_t)(c->r[6] + 3) : c->r[6];
        ARG(0) = (uint32_t)(uint16_t)(c->r[5] + ARG(0));
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails474(c);
}

/* (fighter): 0x08861848 until +75 bit 0x80; then 0x0886A6D4 with 0x41 (0x43 with +193): when it fails
 * the next step and 0x44; otherwise the facing +11 set (towards the 0x08821330 partner past 0xC0 with
 * +373, else from the +362 pad bits, swapped with +193) and step 3 with 1, or with +193 step 5 with 0. */
SFA_FUNC(08917228, start_turn_41) {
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
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x43 : 0x41;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[5] = 0x44;
        f_088616EC(c);
        frame_s0_out_tails474(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 1 : 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
    } else {
        ARG(0) = *H(c->r[16] + 362) & 3;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) {
            ARG(0) = c->r[5] != 0 ? (ARG(0) ^ 3) & 2 : ARG(0) & 2;
            *B(c->r[16] + 11) = ARG(0) != 0 ? 0 : 1;
        }
    }
    if (c->r[5] != 0) {
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[16]; c->r[5] = 0;
        f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16]; c->r[5] = 1;
        f_088616EC(c);
    }
    frame_s0_out_tails474(c);
}

/* (fighter): with pad +290 bit 4 at +194 2 from at least 48 up the air restart (+4 1, +6 5, 0x0886CA2C
 * (2), step 0x30); otherwise 0x0886CA2C (+194) and 0x08861674 with +194 plus 0x24 (0x2A in the air)
 * when the +194 half of 0x08A743C8 is not under +508, else plus 0xC (0x12) with +386 at -1, else 0x40
 * (0x43). */
SFA_FUNC(0893C9A4, attack_by_508) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *H(c->r[16] + 290) & 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] != 0 && ARG(0) == 2
        && !((int32_t)((uint32_t)S16(c->r[16] + 22) & 0xFFFF) < (int32_t)(((uint32_t)S16(c->r[16] + 132) + 0x30) & 0xFFFF))) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 5;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16]; c->r[5] = 2;
        f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x30;
        f_08861674(c);
        frame_s0_out_tails474(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[7] = c->r[6] != 0 ? 0x12 : 0xC;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[8] = *H(ARG(0) + ARG(0) + 0x08A743C8u);
    c->r[9] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
    if (!((int32_t)c->r[8] < (int32_t)c->r[9])) {
        c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[7] + 0x18) + ARG(0);
    } else if ((uint32_t)S8(c->r[16] + 386) == 0xFFFFFFFFu) {
        c->r[5] = c->r[7] + ARG(0);
    } else {
        c->r[5] = (c->r[6] != 0 ? 0x43 : 0x40) + ARG(0);
    }
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails474(c);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out_tails475(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): the round intro by its +6 phase: 0 faces +697 and starts 0 (0x0886163C); 1 moves on once
 * +36 and +28 of 0x092E1228 are clear, with 0x08861848; 2 sets 60 at +82 and starts the +692 - 1 move of
 * 0x08A7906C (or the one for +32 of 0x08E75910 & 15) + 0x23; 3 runs +82 down, its end setting the bit of
 * +337 in +11 of 0x092E1228, with 0x08861848. */
SFA_FUNC(08948C44, intro_phases_b) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 1;
    if (ARG(1) == 0) {
        ARG(1) += 1;
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        ARG(1) = 0;
        f_0886163C(c);
    } else if (ARG(1) == 1) {
        ARG(3) = 2;
        ARG(2) = 0x092E1228u;
        if (S8(ARG(2) + 36) == 0) {
            ARG(2) = (uint32_t)S8(ARG(2) + 28);
            ARG(1) += 1;
            if (ARG(2) == 0) *B(ARG(0) + 6) = (uint8_t)ARG(1);
        }
        f_08861848(c);
    } else if (ARG(1) == 2) {
        ARG(3) = 3;
        ARG(2) = (uint32_t)S8(ARG(0) + 692);
        *B(ARG(0) + 6) = 3;
        ARG(1) = ARG(2) & 0xFFFF;
        *H(ARG(0) + 82) = 0x3C;
        if (ARG(1) != 0) ARG(1) = (ARG(1) - 1) & 0xFFFF;
        else ARG(1) = *B(0x08E75910u + 32) & 0xF;
        ARG(2) = 0x08A7906Cu;
        ARG(1) = (*B(ARG(1) + ARG(2)) + 0x23) & 0xFFFF;
        f_0886163C(c);
    } else {
        ARG(3) = 3;
        if (ARG(1) == 3) {
            ARG(1) = (uint32_t)S16(ARG(0) + 82);
            if (ARG(1) != 0) {
                ARG(1) -= 1;
                *H(ARG(0) + 82) = (uint16_t)ARG(1);
                if ((int16_t)ARG(1) == 0) {
                    ARG(3) = 0x092E1228u;
                    ARG(1) = ARG(2) << ((uint32_t)S8(ARG(0) + 337) & 31);
                    *B(ARG(3) + 11) = (uint8_t)((uint32_t)S8(ARG(3) + 11) | ARG(1));
                }
            }
            f_08861848(c);
        }
    }
    frame_out_tails475(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863A50(Cpu *c);
void f_08864740(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0887C614(Cpu *c);
void f_08902528(Cpu *c);
void f_08987440(Cpu *c);

static void tail_s0_s1_tails476(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): step 0 is the next step with +262 set, +696 clear and step +194 + 0x2B; step 1
 * 0x08861848 and, once +77 is clear, the next step in the air with the speeds of the +194 row of
 * 0x08A94664, and 0x08861848; step 2 0x08987440 and, landing (coming down onto the floor +132), the next
 * step with +262/+73 clear, 0x0887C614 and step +194 + 0x2E, else 0x08861848; step 3 0x08864740 with +75
 * negative, else 0x0886DB2C and 0x08861848. */
SFA_FUNC(08986510, leap_steps_4664) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 696) = 0;
        c->r[5] += 0x2B;
        ARG(0) = c->r[16]; f_088616EC(c);
    } else if (ARG(0) == c->r[17]) {
        c->r[5] = 2;
        ARG(0) = c->r[16]; f_08861848(c);
        if (S8(c->r[16] + 77) == 0) {
            *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
            ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 4) + 0x08A94664u;
            *B(c->r[16] + 73) = 1;
            *W(c->r[16] + 96) = *W(ARG(0));
            *W(c->r[16] + 104) = *W(ARG(0) + 4);
            *W(c->r[16] + 100) = *W(ARG(0) + 8);
            *W(c->r[16] + 108) = *W(ARG(0) + 12);
        }
        ARG(0) = c->r[16]; f_08861848(c);
    } else if (ARG(0) == 2) {
        c->r[5] = 3;
        ARG(0) = c->r[16]; f_08987440(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        if ((int32_t)*W(c->r[16] + 100) < 0 && !((int32_t)ARG(0) < (int32_t)(uint32_t)S16(c->r[16] + 22))) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 7) = (uint8_t)(c->r[5] + 1);
            *B(c->r[16] + 262) = 0;
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; f_0887C614(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0x2E;
            ARG(0) = c->r[16]; f_088616EC(c);
        } else {
            ARG(0) = c->r[16]; f_08861848(c);
        }
    } else if (ARG(0) == 3) {
        if (S8(c->r[16] + 75) < 0) {
            ARG(0) = c->r[16]; f_08864740(c);
        } else {
            ARG(0) = c->r[16]; f_0886DB2C(c);
            ARG(0) = c->r[16]; f_08861848(c);
        }
    } else {
        c->r[5] = 3;
    }
    tail_s0_s1_tails476(c);
}

/* (fighter): +192 2 and +235 1; with +373, a negative +386 and +491 bit 8 the 7 move (+4 1, +6 7,
 * +236 2) by 0x08902528; otherwise step 3 with 0x08863A50, then, for +193 set and +194 1 with the
 * +290 low nibble 4, the 5 move (+4 1, +6 5) with look 1, +123 / +199 clear and action 0x20 (0x21 by
 * +78); else the look from the +194 half of 0x08A5146C and action 0x12 (0x18 by +78, +3 with +193)
 * + +194 (s0, s1 and ra kept at +16). */
SFA_FUNC(089017A8, fighter_pick_action_192) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    int seven = 0;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        if ((int32_t)c->r[5] < 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 491) & 8;
            seven = c->r[5] != 0;
            c->r[5] = 1;
        }
    }
    if (seven) {
        *B(c->r[16] + 4) = 1;
        c->r[5] = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = (uint8_t)ARG(0);
        *B(c->r[16] + 235) = (uint8_t)c->r[17];
        ARG(0) = c->r[16]; f_08902528(c);
        tail_s0_s1_tails476(c);
        return;
    }
    ARG(0) = 3;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] != 0 && ARG(0) == c->r[17]) {
        c->r[5] = *H(c->r[16] + 290) & 0xF;
        c->r[6] = 4;
        if (c->r[5] == c->r[6]) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 5;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 5;
            *B(c->r[16] + 7) = 0;
            ARG(0) = c->r[16]; c->r[5] = 1;
            f_0886CA2C(c);
            *B(c->r[16] + 123) = 0;
            *B(c->r[16] + 199) = 0;
            c->r[5] = (uint32_t)S8(c->r[16] + 78);
            ARG(0) = c->r[5] != 0 ? 0x21 : 0x20;
            c->r[5] = ARG(0) & 0xFFFF;
            ARG(0) = c->r[16]; f_08861674(c);
            tail_s0_s1_tails476(c);
            return;
        }
    }
    c->r[5] = 0x08A5146Cu;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0));
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = c->r[6] == 0 ? 0x12 : 0x18;
    c->r[7] = (uint32_t)S8(c->r[16] + 193);
    c->r[6] = c->r[5];
    if (c->r[7] != 0) {
        c->r[5] += 3;
        c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    }
    c->r[5] = (c->r[6] + ARG(0)) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails476(c);
}



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886AC80(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_0894CC44(Cpu *c);

/* (fighter): the 0x61 counter stance: step 0 sets it up (+543 8, 0x0887D144, 0x0886D468, 0x088370D8,
 * action 0x37); 1 on +77 its guard sound (0x0887FD2C 12 / 0x41, +237 1 or -1 by +81); 2 once +77
 * clears (+573 5 without +81, +123 clear); 3 a hit (+75) 0x0886469C, a +123 1 catch by 0x0886AC80
 * (0x61) the next step with action 0x38; 4 on +77 0x0886B144 (0x61), else 0x0886DDCC; 5 a hit
 * 0x08864740, a +77 one step 20 forward; the waits with 0x08861848 (s0 and ra kept at +16). */
SFA_FUNC(08986974, counter_stance_61) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = 8;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 543) = 8;
        ARG(0) = c->r[16]; f_0887D144(c);
        ARG(0) = c->r[16]; f_0886D468(c);
        ARG(0) = c->r[16]; f_088370D8(c);
        ARG(0) = c->r[16]; c->r[5] = 0x37;
        f_088616EC(c);
    } else if (ARG(0) == 1) {
        c->r[6] = 8;
        c->r[7] = (uint32_t)S8(c->r[16] + 77);
        *B(c->r[16] + 543) = 8;
        if (c->r[7] != 0) {
            ARG(0) += 1;
            c->r[6] = (uint32_t)S8(c->r[16] + 81);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            if (c->r[6] != 0) *B(c->r[16] + 237) = (uint8_t)c->r[5];
            else { ARG(0) = 0xFFFFFFFFu; *B(c->r[16] + 237) = 0xFF; }
            ARG(0) = c->r[16]; c->r[5] = 0xC; c->r[6] = 0x41;
            f_0887FD2C(c);
        }
        ARG(0) = c->r[16]; f_08861848(c);
    } else if (ARG(0) == 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        ARG(0) += 1;
        if (c->r[5] == 0) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 81);
            *B(c->r[16] + 237) = 0;
            if (ARG(0) != 0) *B(c->r[16] + 573) = 0;
            else { ARG(0) = 5; *B(c->r[16] + 573) = 5; }
            *B(c->r[16] + 123) = 0;
        }
        ARG(0) = c->r[16]; f_08861848(c);
    } else if (ARG(0) == 3) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = c->r[16]; f_0886469C(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 123);
            int catch_it = ARG(0) == c->r[5];
            ARG(0) = c->r[16];
            if (!catch_it) {
                f_08861848(c);
            } else {
                c->r[5] = 0x61;
                f_0886AC80(c);
                if (c->r[2] == 0) {
                    ARG(0) = c->r[16]; f_08861848(c);
                } else {
                    c->r[5] = *B(c->r[16] + 7) + 1;
                    ARG(0) = c->r[16];
                    *B(c->r[16] + 7) = (uint8_t)c->r[5];
                    c->r[5] = 0x38;
                    f_088616EC(c);
                }
            }
        }
    } else if (ARG(0) == 4) {
        c->r[5] = 5;
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7);
            *B(c->r[16] + 77) = 0;
            *B(c->r[16] + 7) = (uint8_t)(ARG(0) + 1);
            ARG(0) = c->r[16]; c->r[5] = 0x61;
            f_0886B144(c);
        } else {
            ARG(0) = c->r[16]; f_0886DDCC(c);
        }
    } else if (ARG(0) == 5) {
        c->r[5] = 5;
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = c->r[16]; f_08864740(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) != 0) {
                c->r[5] = *B(c->r[16] + 11);
                *B(c->r[16] + 77) = 0;
                ARG(0) = (uint32_t)S16(c->r[16] + 18);
                ARG(0) += c->r[5] != 0 ? 0xFFFFFFECu : 0x14;
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
            }
        }
    } else {
        c->r[5] = 5;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): r2 1 when its special move (+236) may start: first, under 8 with a colour (+386 not -1),
 * the move's character (0x13 for +491 bit 5, else 0x11) is set by 0x0894CC44 unless it is already
 * +338; then by the move and that character: 0 and 1 for 0x11 (0 picking +193 by +290 bits 5 / 6 / 7),
 * 2 colour 0 or 0x13, 3 a colour for 0x13, 4 / 5 / 6 colour 0 / not 1 / not 1 with 0x11 / 0x11 / 0x13
 * and +366 48 on, 7 colour 0 with 0x13 and +366 5 on, 8 a colour, 9 with +254, 0xA..0xC always
 * (s0..s2 and ra kept at +16). */
SFA_FUNC(08949C44, special_move_allowed) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0;
    c->r[6] = 0xFFFFFFFFu;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 236);
    if (c->r[5] != c->r[6] && (int32_t)ARG(0) < 8) {
        c->r[6] = (uint32_t)S8(c->r[16] + 491) & 0x10;
        c->r[5] = c->r[6] != 0 ? 0x13 : 0x11;
        c->r[6] = (uint32_t)S8(c->r[16] + 338);
        c->r[17] = c->r[5];
        c->r[5] &= 0xFF;
        if (c->r[6] != c->r[17]) {
            ARG(0) = c->r[16]; f_0894CC44(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 236);
        }
    }
    c->r[5] = 1;
    uint32_t col = 0;
    switch (ARG(0)) {
    case 0:
        if (c->r[17] == 0x11) {
            ARG(0) = *H(c->r[16] + 290);
            if (ARG(0) & 0x10) *B(c->r[16] + 193) = 0;
            else if (ARG(0) & 0x20) *B(c->r[16] + 193) = 1;
            else if (ARG(0) & 0x40) *B(c->r[16] + 193) = 2;
            c->r[18] = 1;
        }
        break;
    case 1:
        if (c->r[17] == 0x11) c->r[18] = 1;
        break;
    case 2:
        col = (uint32_t)S8(c->r[16] + 386);
        if (col == 0 || c->r[17] == 0x13) c->r[18] = 1;
        break;
    case 3:
        col = (uint32_t)S8(c->r[16] + 386);
        if ((int32_t)col >= 0 && c->r[17] == 0x13) c->r[18] = 1;
        break;
    case 4:
        col = (uint32_t)S8(c->r[16] + 386);
        if (col == 0 && c->r[17] == 0x11 && !(S16(c->r[16] + 366) < 48)) c->r[18] = 1;
        break;
    case 5:
        col = (uint32_t)S8(c->r[16] + 386);
        if (col != 1 && c->r[17] == 0x11 && !(S16(c->r[16] + 366) < 48)) c->r[18] = 1;
        break;
    case 6:
        col = (uint32_t)S8(c->r[16] + 386);
        if (col != 1 && c->r[17] == 0x13 && !(S16(c->r[16] + 366) < 48)) c->r[18] = 1;
        break;
    case 7:
        col = (uint32_t)S8(c->r[16] + 386);
        if (col == 0 && c->r[17] == 0x13 && !(S16(c->r[16] + 366) < 5)) c->r[18] = 1;
        break;
    case 8:
        col = (uint32_t)S8(c->r[16] + 386);
        if ((int32_t)col >= 0) c->r[18] = 1;
        break;
    case 9:
        if (S8(c->r[16] + 254) != 0) c->r[18] = 1;
        break;
    case 0xA: case 0xB: case 0xC:
        c->r[18] = 1;
        break;
    default:
        break;
    }
    (void)col;
    c->r[2] = c->r[18];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_089195F4(Cpu *c);
void f_08986034(Cpu *c);

/* A call made inside a frame of its own: the frame (size bytes, ra kept at ra_at) opened, fn called
 * (returning to back) and the frame closed. */
static void framed_call(Cpu *c, uint32_t size, uint32_t ra_at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + ra_at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + ra_at);
    c->r[29] += size;
}

/* A step that counts its state byte (+at) on and runs fn (obj, the new count) from a 0x20 frame. */
static void bump_then(Cpu *c, uint32_t at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + at);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] += 1;
    *B(ARG(0) + at) = (uint8_t)c->r[5];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the fighter's 196s cleared (0x089195F4). */
SFA_FUNC(08919454, fighter_clear_196s) { framed_call(c, 0x20, 16, f_089195F4, 0x08919464u); }

/* (fighter): 0 unless +536 is clear, then the 196s cleared (0x089195F4). */
SFA_FUNC(0891942C, clear_196s_unless_536) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 536);
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = 0;
    if (ARG(1) == 0) { f_089195F4(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0 when +386 is negative, else the 196s cleared (0x089195F4). */
SFA_FUNC(08919470, clear_196s_unless_386) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = 0;
    if ((int32_t)ARG(1) >= 0) { f_089195F4(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the state (+7) stepped on (0x08986034). */
SFA_FUNC(08986010, state7_step_drop) { bump_then(c, 7, f_08986034, 0x08986028u); }



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886D678(Cpu *c);
void f_089221A0(Cpu *c);
void f_08922F24(Cpu *c);
void f_089233D8(Cpu *c);
void f_089235B4(Cpu *c);
void f_0893C37C(Cpu *c);
void f_0893C51C(Cpu *c);
void f_0896C084(Cpu *c);
void f_08987064(Cpu *c);
void f_0899E9C4(Cpu *c);
void f_089B0694(Cpu *c);

/* By the object's state byte (+at, read signed or not into a1): zero runs first, else next (from a
 * 0x20 frame). */
static void by_state(Cpu *c, uint32_t at, int sgn, void (*first)(Cpu *), uint32_t b1,
                     void (*next)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = sgn ? (uint32_t)S8(ARG(0) + at) : *B(ARG(0) + at);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = b1; first(c); }
    else { c->r[31] = b2; next(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* +696 set to 1, then by the state byte (+at, a2): zero runs first, else next. */
static void mark_696_by(Cpu *c, uint32_t at, int sgn, void (*first)(Cpu *), uint32_t b1,
                        void (*next)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[6] = sgn ? (uint32_t)S8(ARG(0) + at) : *B(ARG(0) + at);
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 696) = (uint8_t)c->r[5];
    if (c->r[6] == 0) { c->r[31] = b1; first(c); }
    else { c->r[31] = b2; next(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): first 0x08922F24, then 0x089221A0. */
SFA_FUNC(08922EE8, state7_2f24_21a0) { by_state(c, 7, 0, f_08922F24, 0x08922F04u, f_089221A0, 0x08922F18u); }

/* (fighter): 0x089233D8 while +192 is clear, else 0x089235B4. */
SFA_FUNC(0892339C, by_192_33d8_35b4) { by_state(c, 192, 1, f_089233D8, 0x089233B8u, f_089235B4, 0x089233CCu); }

/* (obj): first 0x0896C084, then 0x0886D678. */
SFA_FUNC(0896C048, state7_c084_d678) { by_state(c, 7, 0, f_0896C084, 0x0896C064u, f_0886D678, 0x0896C078u); }

/* (fighter): +696 set, then 0x0893C37C while +193 is clear, else 0x0893C51C. */
SFA_FUNC(0893C33C, mark_by_193_c37c_c51c) { mark_696_by(c, 193, 1, f_0893C37C, 0x0893C35Cu, f_0893C51C, 0x0893C370u); }

/* (fighter): the countdown (+82) stepped; at 0 the fighter leaves play (+591 / +237 clear) by
 * 0x08987064. */
SFA_FUNC(08986F78, countdown_leave) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        *B(ARG(0) + 591) = 0;
        *B(ARG(0) + 237) = 0;
        f_08987064(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08861848 and 0x0899E9C4, then 0x0886469C once the owner is gone (+75 negative). */
SFA_FUNC(0899E984, step_then_free_if_gone) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = c->r[16]; f_0899E9C4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +696 set, then first 0x089B0694, then 0x0886D678. */
SFA_FUNC(089B0654, mark_state7_0694_d678) { mark_696_by(c, 7, 0, f_089B0694, 0x089B0674u, f_0886D678, 0x089B0688u); }



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_089195F4(Cpu *c);
void f_0897AF00(Cpu *c);
void f_08985070(Cpu *c);
void f_089874A4(Cpu *c);
void f_08989CF4(Cpu *c);

/* A countdown (+82) stepped; when it is done (dec: below 0, else at 0) the state (+at) steps on and
 * fn (obj, state) runs. */
static void countdown_step(Cpu *c, uint32_t at, int below0, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    int done = below0 ? (int32_t)c->r[5] < 0 : c->r[5] == 0;
    if (done) {
        c->r[6] = *B(ARG(0) + at) + 1;
        *B(ARG(0) + at) = (uint8_t)c->r[6];
        c->r[31] = back; fn(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* An object's state handler (the table at tab by its +at, signed or not) called, then after. */
static void state_table(Cpu *c, uint32_t at, int sgn, uint32_t tab, uint32_t back,
                        void (*after)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = sgn ? (uint32_t)S8(c->r[16] + at) : *B(c->r[16] + at);
    c->r[5] = tab;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = b2; after(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the countdown; at 0 the state (+7) steps on (0x08985070). */
SFA_FUNC(08985034, countdown_7_5070) { countdown_step(c, 7, 0, f_08985070, 0x08985064u); }

/* (fighter): the 196s cleared (0x089195F4) when +251 or +254 is set, else 0. */
SFA_FUNC(089195A4, clear_196s_if_251_254) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_089195F4(c); }
    else {
        ARG(1) = (uint32_t)S8(ARG(0) + 254);
        c->r[2] = 0;
        if (ARG(1) != 0) { f_089195F4(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897AF00 and 0x08861848; with +77 above 0 the state (+7) steps on and move 0x41
 * (0x0886163C). */
SFA_FUNC(0897AC80, af00_then_move41) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0897AF00(c);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) > 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x41; f_0886163C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its state handler (0x08A94588), then 0x089874A4. */
SFA_FUNC(08984F24, state_table_4588) { state_table(c, 7, 0, 0x08A94588u, 0x08984F54u, f_089874A4, 0x08984F5Cu); }

/* (obj): its state handler (0x08A94628), then 0x089874A4. */
SFA_FUNC(08985E48, state_table_4628) { state_table(c, 7, 0, 0x08A94628u, 0x08985E78u, f_089874A4, 0x08985E80u); }

/* (obj): its state handler (0x08A95778), then 0x08989CF4. */
SFA_FUNC(0898B9EC, state_table_5778) { state_table(c, 7, 0, 0x08A95778u, 0x0898BA1Cu, f_08989CF4, 0x0898BA24u); }



void f_08861848(Cpu *c);
void f_089195F4(Cpu *c);
void f_08985D1C(Cpu *c);
void f_08987118(Cpu *c);
void f_08987404(Cpu *c);
void f_089A1FD4(Cpu *c);

/* (obj): 0x089A1FD4 and 0x08861848; with +77 set the state (+7) steps on and y (+22) drops 8. */
SFA_FUNC(0899E7A8, a1fd4_drop_8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089A1FD4(c);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 8;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0 at +386 1; else the 196s cleared (0x089195F4) with at least 48 gauge (+366), 0
 * otherwise. */
SFA_FUNC(08919498, clear_196s_if_stock) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    ARG(2) = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == ARG(2)) c->r[2] = 0;
    else {
        ARG(1) = (uint32_t)S16(ARG(0) + 366);
        ARG(1) = (int32_t)ARG(1) < 48;
        c->r[2] = 0;
        if (ARG(1) == 0) { f_089195F4(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08987118 and 0x08987404; within 32 of its floor (+132 - 32 < +22) 0x08861848, else
 * 0x08985D1C. */
SFA_FUNC(08985CC0, near_floor_or_5d1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08987118(c);
    ARG(0) = c->r[16]; f_08987404(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) -= 32;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    int near = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (near) { f_08861848(c); }
    else { f_08985D1C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089195F4(Cpu *c);
void f_0897AF00(Cpu *c);
void f_0898B0F0(Cpu *c);
void f_0898BCDC(Cpu *c);
void f_089CA098(Cpu *c);
void f_089CA224(Cpu *c);

/* (fighter): the 196s cleared (0x089195F4) when +386 is clear, the gauge (+366) is 48 or more and
 * the flag at +at is clear; 0 otherwise. */
static void clear_196s_if(Cpu *c, uint32_t at, int sgn, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = 0;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 366);
        c->r[5] = (int32_t)c->r[5] < 48;
        if (c->r[5] == 0) {
            c->r[5] = sgn ? (uint32_t)S8(ARG(0) + at) : *B(ARG(0) + at);
            c->r[2] = 0;
            if (c->r[5] == 0) { c->r[31] = back; f_089195F4(c); }
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the 196s cleared with a stock and +536 clear. */
SFA_FUNC(089194EC, clear_196s_if_536) { clear_196s_if(c, 536, 0, 0x0891953Cu); }

/* (fighter): the 196s cleared with a stock and +540 clear. */
SFA_FUNC(08919548, clear_196s_if_540) { clear_196s_if(c, 540, 1, 0x08919598u); }

/* (obj): 0x08861848; 0x0898BCDC with +77; then 0x0886469C once the owner is gone, else
 * 0x0898B0F0. */
SFA_FUNC(0898BC7C, by_77_bcdc_then) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0898BCDC(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    else { ARG(0) = c->r[16]; f_0898B0F0(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its owner record (0x089CA224 by +840's low byte), 0x088D3EC0 and 0x089CA098; once the
 * owner is gone (+75 negative) the record's +125 cleared and 0x0886469C. */
SFA_FUNC(089C7E58, owner_rec_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 840);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) &= 0xFF;
    f_089CA224(c);
    c->r[17] = c->r[2];
    ARG(0) = c->r[16]; f_088D3EC0(c);
    ARG(0) = c->r[16]; f_089CA098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[17] + 125) = 0;
        ARG(0) = c->r[16]; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897AF00; once the owner is gone the state (+7) on, +82 cleared and move 2, else
 * 0x08861848. */
SFA_FUNC(0897ABB0, af00_gone_move2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0897AF00(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *H(c->r[16] + 82) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 2; f_0886163C(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +543 8, 0x0887D144, 0x0886D468, 0x088370D8, 0x0898BCDC and move
 * 0x30 + +194 (0x088616EC). */
SFA_FUNC(0898BB50, step7_move30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 8;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 543) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0898BCDC(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x30) & 0xFFFF;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_0886D440(Cpu *c);
void f_0887C614(Cpu *c);
void f_089A1FD4(Cpu *c);

/* The state (+7) on with fld cleared, 0x0886D440 and 0x088370D8, then move 0x2B, or 0x2F with +73. */
static void step7_clear_2b_2f(Cpu *c, uint32_t fld, uint32_t b1, uint32_t b2, uint32_t b2b, uint32_t b2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + fld) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    int alt = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (alt) { c->r[5] = 0x2F; c->r[31] = b2f; f_0886163C(c); }
    else { c->r[5] = 0x2B; c->r[31] = b2b; f_0886163C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on with the voice (+656) cleared, then move 0x2B / 0x2F. */
SFA_FUNC(08922FC8, step7_quiet_2b_2f) { step7_clear_2b_2f(c, 656, 0x08922FF0u, 0x08922FF8u, 0x08923020u, 0x08923010u); }

/* (obj): 0x089A1FD4; at or below the floor the state (+7) on, y at the floor, speed / pull and +73
 * cleared and 0x0887C614. */
SFA_FUNC(0899E7F8, a1fd4_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089A1FD4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) <<= 16;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *W(c->r[16] + 20) = ARG(0);
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0897FD20(Cpu *c);

/* (fighter): 0x0897FD20; within 16..368 right of the nearest (0x08821330) the state (+7) on and
 * move 0x40, else 0x08861848. */
SFA_FUNC(0897AB40, near_move40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0897FD20(c);
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ((ARG(0) - c->r[5]) - 16) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 353;
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x40; f_0886163C(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C408(Cpu *c);
void f_0890EBB4(Cpu *c);
void f_08913018(Cpu *c);
void f_0897AF00(Cpu *c);
void f_0897FD20(Cpu *c);

/* (fighter): 0x0890EBB4 and 0x08913018; once falling (+100 sign) the state (+7) on, +10 0xFF, +82
 * 24 and voice 0x220; then 0x08861848. */
SFA_FUNC(0890E92C, fall_voice220) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0890EBB4(c);
    ARG(0) = c->r[16]; f_08913018(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFF;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 10) = (uint8_t)c->r[5];
        ARG(0) = 0x18;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0x220; f_0887C408(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897FD20; within 64..320 right of the nearest the state (+7) on and move 0x40, else
 * 0x08861848. */
SFA_FUNC(0897AC10, near_move40_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0897FD20(c);
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ((ARG(0) - c->r[5]) - 64) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 257;
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x40; f_0886163C(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897AF00, +74 set to 1 when negative; once the owner is gone the state (+7) on and
 * move 2, else 0x08861848. */
SFA_FUNC(0897AAD0, af00_74_gone_move2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0897AF00(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 74) & 0x80;
    int neg = ARG(0) != 0;
    ARG(0) = 1;
    if (neg) *B(c->r[16] + 74) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 2; f_0886163C(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_089870B0(Cpu *c);
void f_089870D8(Cpu *c);
void f_08987404(Cpu *c);
void f_089B0784(Cpu *c);

/* (obj): 0x089870D8 when 0x089870B0 is set; else its countdown (+82): at 0 the state (+7) on with
 * +82 20, otherwise 0x08987404 and 0x08861848. */
SFA_FUNC(08986E0C, by_70b0_countdown) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089870B0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_089870D8(c); }
    else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 0x14;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
        } else {
            ARG(0) = c->r[16]; f_08987404(c);
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless in play (+373) its x (+16) moved by its speed (+96) when +752 has bit 1 or 0
 * (bit 0 reversed), toward its facing; then 0x089B0784. */
SFA_FUNC(089B070C, drift_by_752) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *H(ARG(0) + 752);
        ARG(3) = ARG(1) & 2;
        ARG(2) = *W(ARG(0) + 96);
        int move = 1;
        if (ARG(3) == 0) {
            ARG(1) &= 1;
            if (ARG(1) == 0) move = 0;
            else ARG(2) = 0 - ARG(2);
        }
        if (move) {
            ARG(1) = *B(ARG(0) + 11);
            if (ARG(1) == 0) ARG(2) = 0 - ARG(2);
            ARG(1) = *W(ARG(0) + 16) + ARG(2);
            *W(ARG(0) + 16) = ARG(1);
            f_089B0784(c);
        } else { f_089B0784(c); }
    } else { f_089B0784(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0897FD20(Cpu *c);
void f_0899E9C4(Cpu *c);
void f_089A1FD4(Cpu *c);
void f_089A5304(Cpu *c);

/* (fighter): its state handler (+7) from 0x08A9D740 and 0x089A5304, or at +192 2 from 0x08A9D754
 * and 0x0886DDCC. */
SFA_FUNC(089A4F74, state_tables_by_192) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    int two = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    c->r[5] = two ? 0x08A9D754u : 0x08A9D740u;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    if (two) {
        rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; f_089A5304(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897FD20; within 96..288 of the nearest it restarts (+4 1, +5..+7 0, x from +108)
 * into move 0, else 0x08861848. */
SFA_FUNC(0897AD90, near_restart) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0897FD20(c);
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ((ARG(0) - c->r[5]) - 0x60) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 193;
    int near = ARG(0) != 0;
    ARG(0) = 1;
    if (near) {
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 5) = 0;
        ARG(0) = *W(c->r[16] + 108);
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0; f_0886163C(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): without +77 0x08861848 and 0x0899E9C4; 0x089A1FD4; at or below the floor the state (+7)
 * on, y at the floor and motion / +73 cleared. */
SFA_FUNC(0899E908, step_a1fd4_land) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0899E9C4(c);
    }
    ARG(0) = c->r[16]; f_089A1FD4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) <<= 16;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *W(c->r[16] + 20) = ARG(0);
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0;
        *B(c->r[16] + 73) = 0;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0886DDCC(Cpu *c);
void f_088D2D94(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (obj): 0x088D3EC0; with +76 clear the state (+7) on, the speeds set (x 4 by facing, y step -0.5,
 * +100 4), 0x088D2D94 and 0x088D2E04 (obj, 9); then 0x0886DDCC. */
SFA_FUNC(089BAE4C, launch_d2e04) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x40000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = 0xFFFF8000u;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; f_088D2D94(c);
        ARG(0) = c->r[16]; c->r[5] = 9; f_088D2E04(c);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_089238A8(Cpu *c);

/* (fighter): out on +76 with the +83 timer 30 (ground gdx / glk, airborne adx / alk), then fn;
 * then 0x08861848. */
static void out76_b83(Cpu *c, uint32_t gdx, uint32_t glk, uint32_t gb, uint32_t adx, uint32_t alk,
                      uint32_t ab, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = c->r[16] + 0x53;
        c->r[5] = 0x1E;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        int ground = ARG(0) == 0;
        ARG(0) = c->r[16];
        if (ground) { c->r[5] = gdx; c->r[6] = glk; c->r[31] = gb; f_088823E0(c); }
        else { c->r[5] = adx; c->r[6] = alk; c->r[31] = ab; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08923030, out76_38a8) { out76_b83(c, 0, 0x59, 0x0892309Cu, 0xFFFFFFE3u, 0x56, 0x08923088u, f_089238A8, 0x089230A4u, 0x089230ACu); }



void f_08861848(Cpu *c);
void f_08938C40(Cpu *c);

/* (obj): with +80 set 0x08938C40; else the state (+7) on, airborne, thrown (+100 8, y -0.5, x 2 and
 * step 1/16 by facing) and 0x08861848. */
SFA_FUNC(08938BB4, throw_by_facing) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08938C40(c); }
    else {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = 1;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = (uint8_t)ARG(2);
        ARG(1) = 0x80000;
        *W(ARG(0) + 100) = ARG(1);
        ARG(2) = 0xFFFF8000u;
        ARG(1) = *B(ARG(0) + 11);
        *W(ARG(0) + 108) = ARG(2);
        if (ARG(1) == 0) {
            ARG(1) = 0x20000;
            ARG(2) = 0x1000;
        } else {
            ARG(1) = 0xFFFE0000u;
            ARG(2) = 0xFFFFF000u;
        }
        *W(ARG(0) + 96) = ARG(1);
        *W(ARG(0) + 104) = ARG(2);
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088D32F4(Cpu *c);

/* (obj, arg): 0 unless its owner (+92) is free (target's +5, +702, +543, +573, +270, +135, +73 all
 * clear) and 0x092E1236 is clear; then 0x088D32F4 (obj, owner, arg). */
SFA_FUNC(088D33E0, owner_free_32f4) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    c->r[8] = *W(ARG(2) + 296);
    ARG(3) = ARG(1);
    c->r[8] = *B(c->r[8] + 5);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    int busy = c->r[8] != 0;
    if (!busy) { ARG(3) = (uint32_t)S8(ARG(2) + 702); busy = ARG(3) != 0; }
    if (!busy) { ARG(3) = (uint32_t)S8(ARG(2) + 543); busy = ARG(3) != 0; }
    if (!busy) { ARG(3) = (uint32_t)S8(ARG(2) + 573); busy = ARG(3) != 0; }
    if (!busy) { ARG(3) = (uint32_t)S8(ARG(2) + 270); busy = ARG(3) != 0; }
    if (!busy) { ARG(3) = (uint32_t)S8(ARG(2) + 135); busy = ARG(3) != 0; }
    if (!busy) { ARG(3) = (uint32_t)S8(ARG(2) + 73); busy = ARG(3) != 0; ARG(3) = 0x092E0000u; }
    if (!busy) {
        ARG(3) = (uint32_t)S8(ARG(3) + 0x1228 + 14);
        busy = ARG(3) != 0;
        ARG(3) = ARG(0);
    }
    if (busy) c->r[2] = 0;
    else {
        ARG(0) = ARG(1);
        ARG(1) = ARG(2);
        ARG(2) = ARG(3); f_088D32F4(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0892EACC(Cpu *c);
void f_0899E750(Cpu *c);

/* (fighter): unless +386 is -1, state 3 and 0x0899E750; else with +77 set state 4, airborne, +77
 * cleared and thrown (+100 3, y -0x3800, x 2 back with step 1/64 by facing); then 0x08861848. */
SFA_FUNC(0899E6B8, throw_back_e750) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    ARG(2) = 0xFFFFFFFFu;
    *W(c->r[29] + 16) = c->r[31];
    int off = ARG(1) == ARG(2);
    ARG(1) = 3;
    if (!off) {
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        f_0899E750(c);
    } else {
        ARG(1) = (uint32_t)S8(ARG(0) + 77);
        int go = ARG(1) != 0;
        ARG(1) = 4;
        if (go) {
            ARG(2) = 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(1);
            *B(ARG(0) + 73) = (uint8_t)ARG(2);
            *B(ARG(0) + 77) = 0;
            ARG(1) = 0x30000;
            *W(ARG(0) + 100) = ARG(1);
            ARG(2) = 0xFFFFC800u;
            ARG(1) = *B(ARG(0) + 11);
            *W(ARG(0) + 108) = ARG(2);
            if (ARG(1) == 0) {
                ARG(1) = 0xFFFE0000u;
                ARG(2) = 0x400;
            } else {
                ARG(1) = 0x20000;
                ARG(2) = 0xFFFFFC00u;
            }
            *W(ARG(0) + 96) = ARG(1);
            *W(ARG(0) + 104) = ARG(2);
        }
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0892EACC; landing (y at the floor) state 7, grounded, x set 0x60 (0x120 for the
 * second character) past 0x08821330's, move 3; else 0x08861848. */
SFA_FUNC(08929F08, land_beside_m3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_0892EACC(c);
    c->r[17] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)c->r[17] < (int32_t)ARG(0);
    int above = ARG(0) != 0;
    ARG(0) = 7;
    if (above) { ARG(0) = c->r[16]; f_08861848(c); }
    else {
        c->r[5] = c->r[17] << 16;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0;
        *W(c->r[16] + 20) = c->r[5];
        c->r[5] = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 16) = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[17] = 0x60;
        if (ARG(0) != 0) c->r[17] = 0x120;
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17] + c->r[5];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = 3; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A14(Cpu *c);
void f_088D2D34(Cpu *c);
void f_088D2DE4(Cpu *c);
void f_088D3488(Cpu *c);
void f_088D34F4(Cpu *c);
void f_08989CF4(Cpu *c);
void f_08989D2C(Cpu *c);
void f_08989DA4(Cpu *c);
void f_089A4D58(Cpu *c);

/* (fighter): with +192 set +696 set and 0x08989D2C (state 0) or 0x08989DA4; else +696 cleared, the
 * state's (+7) handler from 0x08A95620 (0x08A95628 with +193 set) and 0x08989CF4. */
SFA_FUNC(08989A40, by_state_9cf4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *B(c->r[16] + 7);
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        *B(c->r[16] + 696) = 0;
        int alt = c->r[5] != 0;
        ARG(0) <<= 2;
        c->r[5] = alt ? 0x08A95628u : 0x08A95620u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = alt ? 0x08989AACu : 0x08989A84u; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = alt ? 0x08989AB4u : 0x08989A8Cu; f_08989CF4(c);
    } else {
        c->r[5] = 1;
        *B(c->r[16] + 696) = (uint8_t)c->r[5];
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08989D2C(c); }
        else { ARG(0) = c->r[16]; f_08989DA4(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089A4D58 (obj, owner); once falling (+100 negative) the state (+7) on, the owner's facing
 * (+11 ^ 3), +261 -1 and x 45 to its side, and 0x08861A14 (0x2E, 2); else 0x08861848. */
SFA_FUNC(089A4CBC, fall_place_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = c->r[17]; f_089A4D58(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[17] + 11) ^ 3;
        *B(c->r[17] + 11) = (uint8_t)ARG(0);
        *B(c->r[17] + 261) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) ARG(0) += 0xFFFFFFD3u;
        else ARG(0) += 0x2D;
        *H(c->r[17] + 18) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x2E; c->r[6] = 2; f_08861A14(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, target): +840 the target's character, 0x088D3488; state 2, +235 set, +127 8 and the
 * target's 0x7F, +573 0x35 on both, 0x088D34F4 (4), 0x088D2DE4 (target), 0x088D2D34 and move 0xA
 * (+236 2) or 0xB. */
SFA_FUNC(089C7EB8, grab_target_ab) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    *W(c->r[16] + 840) = c->r[5];
    f_088D3488(c);
    ARG(0) = 2;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 8;
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *B(c->r[16] + 127) = (uint8_t)ARG(0);
    ARG(0) = 0x7F;
    *B(c->r[17] + 127) = (uint8_t)ARG(0);
    ARG(0) = 0x35;
    *B(c->r[16] + 573) = (uint8_t)ARG(0);
    *B(c->r[17] + 573) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 4; f_088D34F4(c);
    ARG(0) = c->r[17]; f_088D2DE4(c);
    ARG(0) = c->r[16]; f_088D2D34(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 236);
    c->r[5] = 2;
    int two = ARG(0) == c->r[5];
    ARG(0) = c->r[16];
    if (two) { c->r[5] = 0xA; f_088616EC(c); }
    else { c->r[5] = 0xB; f_088616EC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886AAE8(Cpu *c);
void f_0886B2DC(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08985514(Cpu *c);
void f_08985550(Cpu *c);
void f_08985594(Cpu *c);
void f_089855D4(Cpu *c);
void f_08987440(Cpu *c);
void f_089A4D58(Cpu *c);
void f_089CA098(Cpu *c);
void f_089CA224(Cpu *c);

/* (obj): 0x089A4D58 (obj, owner); once the owner sinks to 116 below the floor it is held there, the
 * state (+7) on, +82 from the 0x08A9D73C table by +194, +820 3 and move 0x27; else 0x08861848. */
SFA_FUNC(089A4D7C, sink_owner_m27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = c->r[17]; f_089A4D58(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 0x74;
    c->r[5] = (uint32_t)S16(c->r[17] + 22);
    c->r[6] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); }
    else {
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x08A9D73Cu;
        ARG(0) = c->r[5] + ARG(0);
        ARG(0) = (uint32_t)S8(ARG(0));
        c->r[5] = 3;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        *W(c->r[16] + 820) = c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x27; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its held target from 0x089CA224 (+840), 0x088D3EC0, 0x089CA098; with +76 the target drops
 * 8; with +77 the state (+7) on, the target released (+573 cleared), 0x0886AAE8 (+224's +0x4C0) and
 * 0x0886B2DC (0x26) with its +127 cleared; else the target's +127 0x7F. */
SFA_FUNC(089C7DAC, hold_release) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 840);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) &= 0xFF; f_089CA224(c);
    c->r[17] = c->r[2];
    ARG(0) = c->r[16]; f_088D3EC0(c);
    ARG(0) = c->r[16]; f_089CA098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[17] + 22) + 8;
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int go = ARG(0) != 0;
    ARG(0) = 0x7F;
    if (go) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = c->r[17];
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[17] + 573) = 0;
        c->r[6] = *W(c->r[16] + 224);
        ARG(0) = c->r[16];
        c->r[6] += 0x4C0; f_0886AAE8(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17];
        c->r[6] = 0x26; f_0886B2DC(c);
        *B(c->r[17] + 127) = 0;
    } else *B(c->r[17] + 127) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): below its +830 floor the climb stops; 0x089855D4, 0x08987440; then by +123 0x08985550,
 * by +648 or its +238 bit for the facing 0x08985514, else 0x08985594 below x speed 5. */
SFA_FUNC(0898538C, pick_5514) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 0x33C + 2);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { *W(c->r[16] + 108) = 0; *W(c->r[16] + 100) = 0; }
    ARG(0) = c->r[16]; f_089855D4(c);
    ARG(0) = c->r[16]; f_08987440(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08985550(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 648);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08985514(c); goto done; }
    ARG(0) = *B(c->r[16] + 11);
    c->r[5] = (uint32_t)S8(c->r[16] + 238);
    c->r[6] = 1;
    ARG(0) = c->r[6] << (ARG(0) & 31);
    ARG(0) = c->r[5] & ARG(0);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08985514(c); goto done; }
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = 0x50000;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08985594(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0898AEEC(Cpu *c);
void f_0898AF18(Cpu *c);

/* (fighter): with +77 and +832 set (+262 cleared) 0x0898AF18 at 2 or 0x0898AEEC; else with +76 it is
 * cleared and one of four 0x08A95764 sounds by 0x08821368; then +75's top bit gives 0x0886E3CC (0, 1)
 * and 0x0886469C, else 0x08861848. */
SFA_FUNC(0898B7D4, hit_sound_or) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *W(c->r[16] + 832);
        *B(c->r[16] + 262) = 0;
        if (ARG(0) != 0) {
            c->r[5] = 2;
            if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; f_0898AF18(c); }
            else { ARG(0) = c->r[16]; f_0898AEEC(c); }
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        *B(c->r[16] + 76) = 0;
        c->r[17] = (uint32_t)S8(c->r[16] + 337);
        f_08821368(c);
        ARG(0) = c->r[2] & 3;
        c->r[5] = 0x08A95764u;
        ARG(0) += ARG(0);
        ARG(0) += c->r[5];
        c->r[6] = *H(ARG(0));
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; f_0887C408(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    {
        int hit = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (hit) {
            c->r[5] = 0; c->r[6] = 1; f_0886E3CC(c);
            ARG(0) = c->r[16]; f_0886469C(c);
        } else { f_08861848(c); }
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0893C624(Cpu *c);

/* (fighter): facing from +697, +235 set, 0x08863114; unless +373 is set or +386 is -1 (0x0893C624) the
 * state (+7) on, +955 cleared, 0x0886CA2C (+194) and 0x08861674 (+194 + 0x49 with +290 bit 0, else
 * +194 + 9 with state 2 and +955 -1). */
SFA_FUNC(0893C550, move_by_194_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    c->r[5] = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int other = ARG(0) != 0;
    if (!other) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        c->r[18] = 0xFFFFFFFFu;
        other = ARG(0) == c->r[18];
    }
    if (other) { ARG(0) = c->r[16]; f_0893C624(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[17] = c->r[16] + 0x3B8;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[17] + 3) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; f_0886CA2C(c);
        c->r[5] = *H(c->r[16] + 290) & 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] != 0) {
            c->r[5] = (ARG(0) + 0x49) & 0xFFFF;
            ARG(0) = c->r[16]; f_08861674(c);
        } else {
            c->r[5] = (ARG(0) + 9) & 0xFFFF;
            ARG(0) = c->r[16]; f_08861674(c);
            ARG(0) = 2;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[17] + 3) = (uint8_t)c->r[18];
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}


void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0896BFF8(Cpu *c);

/* (fighter): the state (+7) on, facing from +697, +235 set, 0x08863114, 0x0886CA2C (+194); then
 * 0x0896BFF8 (with +373 or +386 not 1 when +508 is below 81, else with +290 bit 0), otherwise
 * 0x08861674 (+194 * 2 + 1). */
SFA_FUNC(0896BF14, pick_bff8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int far = ARG(0) != 0;
    if (!far) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        far = ARG(0) != c->r[17];
    }
    if (far) {
        ARG(0) = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 81;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0896BFF8(c); }
        else {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = (c->r[5] + c->r[5] + 1) & 0xFFFF;
            f_08861674(c);
        }
    } else {
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0896BFF8(c); }
        else {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = (c->r[5] + c->r[5] + 1) & 0xFFFF;
            f_08861674(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_0893C490(Cpu *c);
void f_08987004(Cpu *c);
void f_089870B0(Cpu *c);
void f_089870D8(Cpu *c);

/* (fighter): facing from +697, +235 set, 0x08863114; with +373 clear and +386 not -1 the state (+7)
 * on, +955 cleared, 0x0886CA2C (+194) and 0x08861674 (+194 + 6, or with +290 bit 0 the state on
 * again, +955 -1 and +194 + 0x1E); otherwise 0x0893C490. */
SFA_FUNC(0893C3B0, pick_c490) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    c->r[5] = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int other = ARG(0) != 0;
    if (!other) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        c->r[18] = 0xFFFFFFFFu;
        other = ARG(0) == c->r[18];
    }
    if (other) { ARG(0) = c->r[16]; f_0893C490(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[17] = c->r[16] + 0x3B8;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[17] + 3) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; f_0886CA2C(c);
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[17] + 3) = (uint8_t)c->r[18];
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = (c->r[5] + 0x1E) & 0xFFFF; f_08861674(c);
        } else {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = (c->r[5] + 6) & 0xFFFF; f_08861674(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): on 0x089870B0 0x089870D8; else the +82 count: at its end +235 set and with +833 clear
 * 0x08987004, otherwise +591 set, the state (+7) on, 0x0887D144, 0x0886D468, 0x088370D8, +237 (1, or
 * -1 with +81 clear), +82 50, 0x0887FD2C (-25 or 40 for +386 negative, 0x65) and move 0x21. */
SFA_FUNC(08986E88, count_then_fd2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_089870B0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_089870D8(c); goto done; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[17] = 1;
    if (ARG(0) != 0) goto done;
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    ARG(0) = c->r[16] + 0x33C;
    ARG(0) = (uint32_t)S8(ARG(0) + 5);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08987004(c); goto done; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 591) = (uint8_t)c->r[17];
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 81);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 0xFFFFFFFFu;
        *B(c->r[16] + 237) = clear ? (uint8_t)ARG(0) : (uint8_t)c->r[17];
    }
    ARG(0) = 0x32;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    ARG(0) = 0xFFFFFFE7u;
    if ((int32_t)c->r[5] < 0) ARG(0) = 0x28;
    c->r[5] = ARG(0);
    c->r[6] = 0x65;
    ARG(0) = c->r[16]; f_0887FD2C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x21; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c);
void f_0886E3CC(Cpu *c);

/* (obj): with +77 set it is cleared (+827 -1 when clear) and on 0x0886B68C (0x42) the 0x41 ending,
 * else +82 on and 0x0886E3CC (9, 4) for both; then 0x0886B880 and with +82 set the ending (0x0886B144
 * (0x41), state 2, move 2) when the owner's +698 is clear or 0x0886B954 is set; else 0x08861848. */
SFA_FUNC(089173D0, hit_or_b144_41) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16] + 0x334;
        c->r[5] = (uint32_t)S8(ARG(0) + 7);
        int set = c->r[5] != 0;
        c->r[5] = 0xFFFFFFFFu;
        if (!set) *B(ARG(0) + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x42; f_0886B68C(c);
        int hit = c->r[2] != 0;
        ARG(0) = c->r[16];
        if (hit) goto ending;
        c->r[5] = (uint32_t)S16(c->r[16] + 82);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_0886B880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    {
        int clear = ARG(0) == 0;
        ARG(0) = c->r[16];
        if (clear) goto ending;
    }
    ARG(0) = c->r[16]; f_0886B954(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
    ARG(0) = c->r[16];
ending:
    c->r[5] = 0x41; f_0886B144(c);
    ARG(0) = 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 2; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08861674(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0893C9A4(Cpu *c);
void f_0893CBDC(Cpu *c);

/* (fighter): with +373 clear and +386 not -1, 0x08861674 with move 0x40 (0x43 for +78 set) + +194
 * by the +290 bits: bit 3 as is; bit 2 for +194 2 at most 0x30 above the floor a jump (state
 * 1/0/5/0, 0x0886CA2C (2), move 0x30); bit 0 0x24 (0x2A); then 0x0886CA2C (+194); otherwise
 * 0x0893C9A4. */
SFA_FUNC(0893C88C, pick_move_40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int other = c->r[5] != 0;
    if (!other) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        c->r[5] = 0xFFFFFFFFu;
        other = ARG(0) == c->r[5];
    }
    if (other) { ARG(0) = c->r[16]; f_0893C9A4(c); goto done; }
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[7] = *H(c->r[16] + 290);
    c->r[5] = 0x40;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[6] != 0) c->r[5] = 0x43;
    c->r[8] = c->r[7] & 8;
    {
        int b3 = c->r[8] != 0;
        c->r[8] = c->r[7] & 4;
        if (b3) { c->r[5] += ARG(0); goto pick; }
    }
    {
        int b2 = c->r[8] != 0;
        c->r[7] &= 1;
        if (b2) {
            c->r[6] = 2;
            if (ARG(0) != c->r[6]) { c->r[5] += ARG(0); goto pick; }
            c->r[6] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
            c->r[7] = ((uint32_t)S16(c->r[16] + 132) + 0x30) & 0xFFFF;
            c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
            int below = c->r[6] != 0;
            c->r[5] += ARG(0);
            if (below) goto pick;
            ARG(0) = 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            ARG(0) = 5;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            *B(c->r[16] + 7) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 2; f_0886CA2C(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x30; f_08861674(c);
            goto done;
        }
    }
    {
        int b0 = c->r[7] != 0;
        c->r[5] += ARG(0);
        if (b0) {
            c->r[5] = c->r[6] != 0 ? 0x2A : 0x24;
            c->r[5] += ARG(0);
        }
    }
pick:
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): as 0x0893C88C with moves 0xF (0x15 for +78 set), bit 0 + 0x18 and the jump move
 * +194 + 0x31; otherwise 0x0893CBDC. */
SFA_FUNC(0893CACC, pick_move_f) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int other = c->r[5] != 0;
    if (!other) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        c->r[5] = 0xFFFFFFFFu;
        other = ARG(0) == c->r[5];
    }
    if (other) { ARG(0) = c->r[16]; f_0893CBDC(c); goto done; }
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = 0xF;
    ARG(0) = *H(c->r[16] + 290);
    if (c->r[5] != 0) c->r[6] = 0x15;
    c->r[7] = ARG(0) & 8;
    c->r[5] = c->r[6];
    if (c->r[7] == 0) {
        c->r[7] = ARG(0) & 4;
        int b2 = c->r[7] != 0;
        ARG(0) &= 1;
        if (b2) {
            ARG(0) = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
            c->r[6] = ((uint32_t)S16(c->r[16] + 132) + 0x30) & 0xFFFF;
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
            int below = ARG(0) != 0;
            ARG(0) = 1;
            if (!below) {
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
                ARG(0) = 5;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = (uint8_t)ARG(0);
                *B(c->r[16] + 7) = 0;
                ARG(0) = c->r[16];
                c->r[5] = 2; f_0886CA2C(c);
                c->r[5] = (uint32_t)S8(c->r[16] + 194);
                ARG(0) = c->r[16];
                c->r[5] = (c->r[5] + 0x31) & 0xFFFF; f_08861674(c);
                goto done;
            }
        } else {
            int b0 = ARG(0) != 0;
            ARG(0) = c->r[6] + 0x18;
            if (b0) c->r[5] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        }
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; f_08861674(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088F6F9C(Cpu *c);
void f_088F802C(Cpu *c);

/* (fighter): airborne: with +290 bit 1 and +366 at least 48 and no +228 move a jump attack
 * (state 1/0/8/0, +236 9), else with +193 set (state 1/0/7/0, +236 3), else with no +228 move and
 * at least 48 above its floor (state 1/0/7/0, +236 4); each with +235 set and 0x088F802C; otherwise
 * +490 bits 0..3 flipped to 1001 and 0x088F6F9C. */
SFA_FUNC(088F7094, air_attack_pick) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 73);
    *W(c->r[29] + 16) = c->r[31];
    uint32_t st6 = 0, st236 = 0;
    int go = 0;
    if (ARG(1) != 0) {
        ARG(1) = *H(ARG(0) + 290) & 2;
        if (ARG(1) != 0) {
            ARG(1) = (uint32_t)S16(ARG(0) + 366);
            ARG(1) = (int32_t)ARG(1) < 48;
            if (ARG(1) == 0) {
                ARG(1) = *W(ARG(0) + 228);
                if (ARG(1) == 0) { go = 1; st6 = 8; st236 = 9; }
            }
        } else {
            ARG(1) = (uint32_t)S8(ARG(0) + 193);
            int b = ARG(1) != 0;
            ARG(1) = 1;
            if (b) { go = 1; st6 = 7; st236 = 3; }
            else {
                ARG(1) = *W(ARG(0) + 228);
                if (ARG(1) == 0) {
                    ARG(1) = (uint32_t)S16(ARG(0) + 132) + 0x30;
                    ARG(2) = (uint32_t)S16(ARG(0) + 22);
                    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
                    if (ARG(1) != 0) { go = 1; st6 = 7; st236 = 4; }
                }
            }
        }
    }
    if (go) {
        ARG(1) = 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)st6;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)st236;
        ARG(1) = 1;
        *B(ARG(0) + 235) = (uint8_t)ARG(1); f_088F802C(c);
    } else {
        ARG(1) = ARG(0);
        ARG(0) = (uint32_t)S8(ARG(1) + 490) ^ 0xB;
        *B(ARG(1) + 490) = (uint8_t)ARG(0);
        ARG(2) = (uint32_t)S8(ARG(1) + 490);
        ARG(0) = ARG(1);
        ARG(2) |= 9;
        *B(ARG(1) + 490) = (uint8_t)ARG(2); f_088F6F9C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08867C30(Cpu *c);
void f_0886B100(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_088D38C4(Cpu *c);
void f_08985D1C(Cpu *c);
void f_08987118(Cpu *c);
void f_08987404(Cpu *c);

/* (obj): 0x08861848 unless +77 is set; on +77 with its owner's +228 move at step 3+: airborne it is
 * thrown (step 5, x 2 (mirrored for +337 set), y 4 falling 0x4000, +82 32) and the obj goes to
 * state 0x1C with 0x088D38C4 (0, 0x58), 0x0887C408 (+337, 0) and 0x08861724 (2); grounded +77 is
 * cleared; with +77 clear and +75 negative the state on, the move's step on and 0x0886163C (0x24). */
SFA_FUNC(0896BC44, throw_owner_move) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[5] + 228);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) >= 0) goto done;
        ARG(0) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[17] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[17] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0x24; f_0886163C(c);
        goto done;
    }
    ARG(0) = *B(c->r[17] + 5);
    ARG(0) = (int32_t)ARG(0) < 3;
    if (ARG(0) != 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[17] + 73);
    c->r[5] = 1;
    {
        int ground = ARG(0) != c->r[5];
        ARG(0) = 5;
        if (ground) { *B(c->r[16] + 77) = 0; goto done; }
    }
    *B(c->r[17] + 5) = (uint8_t)ARG(0);
    ARG(0) = 0x20000;
    *W(c->r[17] + 96) = ARG(0);
    *W(c->r[17] + 104) = 0;
    ARG(0) = 0x40000;
    c->r[5] = 0xFFFFC000u;
    *W(c->r[17] + 100) = ARG(0);
    *W(c->r[17] + 108) = c->r[5];
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    if (ARG(0) != 0) {
        ARG(0) = 0 - *W(c->r[17] + 96);
        *W(c->r[17] + 96) = ARG(0);
    }
    ARG(0) = 0x20;
    *H(c->r[17] + 82) = (uint16_t)ARG(0);
    ARG(0) = 0x1C;
    c->r[5] = 4;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[6] = 0x58; f_088D38C4(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 2; f_08861724(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): unless +760 bits 4..6 are clear and 0x08867C30 (0x35) is not set: the state (+7) on,
 * and with +290 set and 0x0886B100 (0x3F) a special (state 1/0/8/11, facing from +697, +236 10)
 * with 0x0886E3CC (the 0x08A93D88 entry, 4) for its owner, else move +194 + 0x25; otherwise
 * 0x08987118, 0x08987404 and once within 32 of its floor landed with 0x08985D1C, else 0x08861848. */
SFA_FUNC(08985B8C, special_or_land_5d1c) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 760);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x70;
    *W(c->r[29] + 20) = c->r[31];
    {
        int dir = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!dir) {
            c->r[5] = 0x35; f_08867C30(c);
            if (c->r[2] == 0) {
                ARG(0) = c->r[16]; f_08987118(c);
                ARG(0) = c->r[16]; f_08987404(c);
                ARG(0) = (uint32_t)S16(c->r[16] + 132);
                c->r[5] = (uint32_t)S16(c->r[16] + 22);
                c->r[6] = ARG(0) - 0x20;
                c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
                if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
                c->r[5] = *B(c->r[16] + 7);
                c->r[6] = 0;
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                *H(c->r[16] + 22) = (uint16_t)ARG(0);
                *B(c->r[16] + 73) = 0;
                ARG(0) = 0;
                *H(c->r[16] + 20) = 0;
                ARG(0) = c->r[16]; f_08985D1C(c);
                goto done;
            }
        }
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *H(c->r[16] + 290);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 0x3F; f_0886B100(c);
        int no = c->r[2] == 0;
        ARG(0) = 1;
        if (!no) {
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            ARG(0) = 8;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            c->r[5] = 0xB;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            *B(c->r[16] + 235) = 0;
            ARG(0) = 0xA;
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            *B(c->r[16] + 236) = (uint8_t)ARG(0);
            ARG(0) = c->r[5] + 0x08A93D88u;
            c->r[6] = *W(c->r[16] + 92);
            c->r[5] = *B(ARG(0) + 1);
            ARG(0) = c->r[6];
            c->r[6] = 4; f_0886E3CC(c);
            goto done;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x25; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_08821368(Cpu *c);
void f_089870B0(Cpu *c);
void f_089870D8(Cpu *c);

/* (obj): on 0x089870B0 0x089870D8; else the +82 count and at its end the state (+7) on and a
 * homing step toward a random (0x08821368) 0x08A94738 offset by the 0x08A94718 table from its
 * owner: the distance scaled by 2..8 (at 128 / 64 apart) into x/y speed, +82 the frames. */
SFA_FUNC(08986CE0, home_to_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_089870B0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_089870D8(c); goto done; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) != 0) goto done;
    ARG(0) = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0); f_08821368(c);
    ARG(0) = (c->r[2] & 0x1F) + 0x08A94718u;
    ARG(0) = *B(ARG(0));
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) <<= 1;
    ARG(0) += ARG(0);
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    c->r[7] = 0x08A94738u;
    c->r[5] = (uint32_t)S16(c->r[5] + 132);
    ARG(0) += c->r[7];
    c->r[7] = (uint32_t)S16(ARG(0));
    ARG(0) = (uint32_t)S16(ARG(0) + 2);
    c->r[7] = c->r[6] + c->r[7];
    c->r[6] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = c->r[5] + ARG(0);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[7] -= c->r[6];
    c->r[6] = ARG(0) - c->r[5];
    c->r[5] = c->r[7];
    if ((int32_t)c->r[5] < 0) c->r[5] = 0 - c->r[7];
    c->r[8] = 0x80;
    c->r[9] = (int32_t)c->r[5] < 128;
    ARG(0) = 1;
    if (c->r[9] != 0) {
        c->r[8] = 0x40;
        c->r[5] = (int32_t)c->r[5] < 64;
        ARG(0) = 2;
        if (c->r[5] != 0) { c->r[8] = 0x20; ARG(0) = 3; }
    }
    c->r[5] = c->r[7] & 0xFFFF;
    c->r[9] = 0xFFFF0000u;
    c->r[5] <<= (ARG(0) & 31);
    c->r[7] &= c->r[9];
    c->r[10] = c->r[6] & 0xFFFF;
    c->r[5] |= c->r[7];
    ARG(0) = c->r[10] << (ARG(0) & 31);
    c->r[6] &= c->r[9];
    ARG(0) |= c->r[6];
    c->r[5] <<= 8;
    *H(c->r[16] + 82) = (uint16_t)c->r[8];
    ARG(0) <<= 8;
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = 0;
    *W(c->r[16] + 104) = 0;
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887E3E0(Cpu *c);
void f_0890CC04(Cpu *c);
void f_0890CC44(Cpu *c);

/* (fighter): 0x0890CC44; above its floor 0x0890CC04; landing the state (+7) on, three 0x0887E3E0
 * dusts, 0x0886E3CC (.., 16) for itself and its owner from the 0x08A58184 pair, grounded,
 * 0x092E124B / +822 0x1C (12 for +194 2), 0x0886B68C (the 0x08A583F8 entry by +194; set gives the
 * big shake 0x30/0x20 unless +194 2) and move 12. */
SFA_FUNC(0890B204, land_dust_shake) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0); f_0890CC44(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0890CC04(c); goto done; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x60; c->r[6] = 0x24; f_0887E3E0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x80; c->r[6] = 0x10; f_0887E3E0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x40; c->r[6] = 0x10; f_0887E3E0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[17] = 0x08A58184u;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 0x10; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 0x10; f_0886E3CC(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    c->r[19] = 0x092E1228u;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = 0x1C;
    *B(c->r[19] + 35) = (uint8_t)c->r[5];
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[18] = 2;
    c->r[17] = c->r[16] + 0x334;
    ARG(0) = 0x08A583F8u;
    if (c->r[6] == c->r[18]) c->r[5] = 0xC;
    *B(c->r[17] + 2) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] += c->r[5];
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = *H(ARG(0));
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886B68C(c);
    {
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            int two = ARG(0) == c->r[18];
            ARG(0) = c->r[16];
            if (!two) {
                ARG(0) = 0x30;
                *B(c->r[17] + 2) = (uint8_t)ARG(0);
                ARG(0) = 0x20;
                *B(c->r[19] + 35) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
            }
        }
    }
    c->r[5] = 0xC; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_088616EC(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08942FDC(Cpu *c);

/* The 08942E10 1/0/5/0 start: +4..+7 set and 0x0886CA2C (a, 1). */
static void start_105(Cpu *c) {
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 5;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 5;
    *B(c->r[16] + 7) = 0;
}

/* (a): +7 3, +192 2, +235 1, 0x08863A50 and 0x0886CA2C (+194); by +78 and +290 bits 3/2 with
 * +193/+194 either a 1/0/5/0 start and 0x088616EC (0x37 or 0x40 + k - 1, 0x34, or 0x35 + k), or
 * 0x08942FDC (a, k). */
SFA_FUNC(08942E10, land_recover_pick) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 2;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[17] = (uint32_t)S8(c->r[16] + 194) & 0xFF;
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = *H(c->r[16] + 290);
    if (c->r[5] == 0) {
        ARG(0) &= 0x8;
        int bit = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (bit && S8(c->r[16] + 193) == 0 && c->r[17] != 0) {
            start_105(c);
            *B(c->r[16] + 199) = (uint8_t)c->r[18];
            ARG(0) = c->r[16];
            c->r[5] = 1; f_0886CA2C(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 386);
            c->r[18] = (int32_t)ARG(0) < 0 ? 0x40 : 0x37;
            ARG(0) = (c->r[18] + c->r[17] - 1) << 16;
            c->r[5] = (uint32_t)((int32_t)ARG(0) >> 16) & 0xFFFF;
            ARG(0) = c->r[16]; f_088616EC(c);
            goto out;
        }
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; f_08942FDC(c);
        goto out;
    }
    ARG(0) &= 0x4;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; f_08942FDC(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16];
        if (c->r[17] != c->r[18]) {
            c->r[5] = c->r[17]; f_08942FDC(c);
            goto out;
        }
        start_105(c);
        *B(c->r[16] + 199) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 1; f_0886CA2C(c);
        c->r[5] = 0x34;
        ARG(0) = c->r[16]; f_088616EC(c);
        goto out;
    }
    ARG(0) = c->r[16];
    if (c->r[17] == c->r[18]) {
        c->r[5] = c->r[17]; f_08942FDC(c);
        goto out;
    }
    start_105(c);
    ARG(0) = c->r[16];
    c->r[5] = 1; f_0886CA2C(c);
    ARG(0) = (c->r[17] + 0x35) << 16;
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 16) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}


void f_08861F68(Cpu *c);
void f_08862004(Cpu *c);
void f_0886731C(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D3140(Cpu *c);
void f_088D31EC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3A64(Cpu *c);
void f_088D3ABC(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (a): in the air (+193) 0x088D3EC0, 0x088D31EC without a +76 cue and on landing (0x088D35D0 1)
 * +7 on, 0x088D36D0, 0x0886731C, +82 7 when +828 was -1, the 0x100000 bounce and 0x088D3140,
 * 0x088D3A64 (0x20), 0x088D2DBC and 0x088D3960 (0, 0); on the ground with +194 clear, +123, the
 * +832/+760 bit 6, +76 and +752 low 2 the +194 2 start (0x0886CA2C, 0x088D3A64 0x24); else
 * 0x088D3EC0, 0x08862004 and on landing 0x088D3ABC, 0x088D2DBC, 0x088D3960 (0, 0), or with +327
 * on the ground a 0x0886BB1C turn (0x08861F68 and the 1/0/3/3 start, +567 -1). */
SFA_FUNC(089C05A8, hop_land_steps) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_088D3EC0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 76);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_088D31EC(c); }
        ARG(0) = c->r[16]; f_088D35D0(c);
        if (c->r[2] != c->r[17]) goto out;
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 696) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088D36D0(c);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 235) = 0;
        *W(c->r[16] + 832) = 0;
        ARG(0) = c->r[16]; f_0886731C(c);
        ARG(0) = *W(c->r[16] + 828);
        c->r[5] = 0xFFFFFFFFu;
        {
            int was = ARG(0) == c->r[5];
            ARG(0) = 7;
            *W(c->r[16] + 828) = 0;
            *H(c->r[16] + 82) = was ? 7 : 0;
        }
        *B(c->r[16] + 235) = 0;
        ARG(0) = 0x100000;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = c->r[16]; f_088D3140(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x20; f_088D3A64(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0;
        c->r[6] = 0; f_088D3960(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 832);
            ARG(0) = ARG(0) == 0 ? *H(c->r[16] + 760) : ARG(0) & 0xFFFF;
            ARG(0) &= 0x40;
            if (ARG(0) != 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 76);
                if (ARG(0) != 0) {
                    c->r[5] = *H(c->r[16] + 752);
                    ARG(0) = 2;
                    c->r[5] &= 0xF;
                    if (c->r[5] == ARG(0)) {
                        *B(c->r[16] + 194) = 2;
                        c->r[5] = (uint32_t)S8(c->r[16] + 194);
                        *B(c->r[16] + 123) = 0;
                        *B(c->r[16] + 235) = (uint8_t)c->r[17];
                        ARG(0) = c->r[16]; f_0886CA2C(c);
                        ARG(0) = c->r[16];
                        c->r[5] = 0x24; f_088D3A64(c);
                        goto out;
                    }
                }
            }
        }
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    if (c->r[2] == c->r[17]) {
        ARG(0) = c->r[16]; f_088D3ABC(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0;
        c->r[6] = 0; f_088D3960(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 327);
    if (ARG(0) == 0) goto out;
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) goto out;
    ARG(0) = c->r[16]; f_0886BB1C(c);
    if (c->r[2] == 0) goto out;
    ARG(0) = c->r[16]; f_08861F68(c);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 3;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 3;
    c->r[5] = 0xFFFFFFFFu;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 567) = 0xFF;
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);
void f_088D3A30(Cpu *c);

static void t_call1(Cpu *c, uint32_t a, void (*fn)(Cpu *), uint32_t back) { ARG(0) = a; c->r[31] = back; fn(c); }

static void t_call2(Cpu *c, uint32_t a, uint32_t b, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; c->r[5] = b; c->r[31] = back; fn(c);
}

static void t_call3(Cpu *c, uint32_t a, uint32_t b, uint32_t d, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; c->r[5] = b; c->r[6] = d; c->r[31] = back; fn(c);
}

/* The caller's 0x20 frame popped: s0 .. s(n-1) from +16 on, then ra. */
static void pop20(Cpu *c, int n) {
    for (int k = 0; k < n; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 16 + 4 * n);
    c->r[29] += 0x20;
}

/* Tail of a three-in-a-row hit (s0 the fighter, s1 the other): when the other's frame +1 is set,
 * the 0x088D3A30 (-40, 0x3C) push, 0x0887E14C, action 0x13, the step on and both fighters' +127
 * and +605 timers 0xD; then +127 counts down, 0x08861848 at 0. */
SFA_FUNC(08925584, three_in_a_row_tail) {
    uint32_t x = c->r[16], y = c->r[17];
    if (*B(*W(y + 296) + 1) != 0) {
        t_call3(c, x, 0xFFFFFFD8u, 0x3C, f_088D3A30, 0x089255A0u);
        t_call1(c, x, f_0887E14C, 0x089255A8u);
        t_call2(c, x, 0x13, f_088616EC, 0x089255B4u);
        *B(x + 3) = (uint8_t)(*B(x + 3) + 1);
        *B(x + 127) = 0xD;
        *B(y + 127) = 0xD;
        *B(x + 605) = 0xD;
        *B(y + 605) = 0xD;
    }
    int32_t t = S8(x + 127);
    if (t != 0) *B(x + 127) = (uint8_t)(t - 1);
    else t_call1(c, x, f_08861848, 0x08925658u);
    pop20(c, 2);
}



void f_0887E14C(Cpu *c);

/* (x): x's step +7 on, then 0x0887E14C (the 656 flag cleared first in the third). */
static void step_on_then_7e14c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[31] = back; f_0887E14C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08922C40, step_on_7e14c_clear656) {
    *B(ARG(0) + 656) = 0;
    step_on_then_7e14c(c, 0x08922C5Cu);
}



void f_0886D678(Cpu *c);
void f_089173D0(Cpu *c);
void f_0896BF14(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b, else
 * `a`. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0896BED8, pick_7_6bf14) {
    ARG(1) = *B(ARG(0) + 7);
    ra20_pick(c, ARG(1) != 0, f_0896BF14, 0x0896BEF4u, f_0886D678, 0x0896BF08u);
}

/* (x): the step on and the +240 timer 0x60, +82 and the +827 flag cleared, then 0x089173D0. */
SFA_FUNC(08917398, step_on_timer_60) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1;
    ARG(2) = 0x60;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *H(ARG(0) + 240) = 0x60;
    *H(ARG(0) + 82) = 0;
    ARG(1) = ARG(0) + 0x334;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(1) + 7) = 0;
    f_089173D0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails539(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): with +77 set it is cleared and the step on (0x0887E14C), else 0x08861848. */
SFA_FUNC(0898BA34, flag77_clear_step) {
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    int set = ARG(1) != 0;
    if (set) {
        ARG(1) = *B(ARG(0) + 7);
        *B(ARG(0) + 77) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    ra20_pick_tails539(c, set, f_08861848, 0x0898BA50u, f_0887E14C, 0x0898BA6Cu);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);
void f_088D3A30(Cpu *c);
void f_088F6F9C(Cpu *c);
void f_088F7094(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails540(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): 0x088F7094 on the 2P side +373 with +386 clear and +491's 0x8, else 0x088F6F9C. */
SFA_FUNC(088F6F44, side_flag8_pick_b) {
    int b = S8(ARG(0) + 373) != 0 && S8(ARG(0) + 386) == 0 && (S8(ARG(0) + 491) & 8) != 0;
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    if (ARG(1) != 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 386);
        if (ARG(1) == 0) ARG(1) = (uint32_t)S8(ARG(0) + 491) & 8;
    }
    ra20_pick_tails540(c, !b, f_088F7094, 0x088F6F7Cu, f_088F6F9C, 0x088F6F90u);
}

/* (x, s1 the other): the three-in-a-row move by its step +3: 0 the hit (when the other's frame
 * +1 is set: the -40 / 0x3C push, 0x0887E14C, action 0x13, step on, both +127 / +605 0xD), 1 a
 * +75 0x40 hit (action 0x23, +82 0x48, step on), 2 the +82 wait (action 0xB at 0, step on), 3 a
 * +75 0x80 hit ends it (steps 1, 0, 0, 0, +591 cleared, action 0); then the +127 countdown,
 * 0x08861848 at 0. */
SFA_FUNC(0892552C, three_in_a_row_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    uint32_t s = *B(x + 3);
    c->r[17] = *W(x + 92);
    uint32_t y = c->r[17];
    if (s == 0) {
        if (*B(*W(y + 296) + 1) != 0) {
            ARG(0) = x; c->r[5] = 0xFFFFFFD8u; c->r[6] = 0x3C;
            f_088D3A30(c);
            call_x(c, x, f_0887E14C, 0x089255A8u);
            c->r[5] = 0x13;
            call_x(c, x, f_088616EC, 0x089255B4u);
            *B(x + 3) = (uint8_t)(*B(x + 3) + 1);
            *B(x + 127) = 0xD;
            *B(y + 127) = 0xD;
            *B(x + 605) = 0xD;
            *B(y + 605) = 0xD;
        }
    } else if (s == 1) {
        if (S8(x + 75) & 0x40) {
            c->r[5] = 0x23;
            call_x(c, x, f_0886163C, 0x089255ECu);
            uint32_t st = *B(x + 3);
            *H(x + 82) = 0x48;
            *B(x + 3) = (uint8_t)(st + 1);
        }
    } else if (s == 2) {
        int32_t t = S16(x + 82) - 1;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t <= 0) {
            c->r[5] = 0xB;
            call_x(c, x, f_0886163C, 0x08925628u);
            *B(x + 3) = (uint8_t)(*B(x + 3) + 1);
        }
    } else if (s == 3) {
        if (S8(x + 75) & 0x80) {
            *B(x + 4) = 1;
            *B(x + 5) = 0;
            *B(x + 6) = 0;
            *B(x + 7) = 0;
            *B(x + 591) = 0;
            c->r[5] = 0;
            call_x(c, x, f_0886163C, 0x08925680u);
            c->r[16] = *W(c->r[29] + 16);
            c->r[17] = *W(c->r[29] + 20);
            c->r[31] = *W(c->r[29] + 24);
            c->r[29] += 0x20;
            return;
        }
    }
    int32_t w = S8(x + 127);
    if (w != 0) *B(x + 127) = (uint8_t)(w - 1);
    else call_x(c, x, f_08861848, 0x08925658u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0896BED8(Cpu *c);
void f_0896C048(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails541(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0896BE9C, pick_193_6bed8) {
    ARG(1) = (uint32_t)S8(ARG(0) + 193);
    *B(ARG(0) + 696) = 0;
    ra20_pick_tails541(c, ARG(1) != 0, f_0896BED8, 0x0896BEB8u, f_0896C048, 0x0896BECCu);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887E14C(Cpu *c);
void f_0893C88C(Cpu *c);
void f_0893CACC(Cpu *c);
void f_0896BE9C(Cpu *c);
void f_0896C17C(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails542(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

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

static void call_x_tails542(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a hit (+75) sets the step 1, clears +123 and takes action 2; else the +77 clear and
 * 0x08861848. */
static void hit_action_2_at(Cpu *c, uint32_t ra_act, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if (c->r[5] & 0x80) {
        *B(x + 7) = 1;
        *B(x + 123) = 0;
        c->r[5] = 2;
        call_x_tails542(c, x, f_088616EC, ra_act);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails542(c, x, f_0887E14C, ra_flag); }
        call_x_tails542(c, x, f_08861848, ra_run);
    }
    frame_x_out(c);
}

/* (x): +7 3, +235 1, +192 2, 0x08863A50, 0x0886CA2C (+194), then 0x0893CACC (+193 set) or
 * 0x0893C88C. */
SFA_FUNC(0893C81C, move_start_235) {
    uint32_t x = frame_x_in(c);
    c->r[5] = 1;
    *B(x + 7) = 3;
    *B(x + 235) = 1;
    *B(x + 192) = 2;
    call_x_tails542(c, x, f_08863A50, 0x0893C84Cu);
    c->r[5] = (uint32_t)S8(x + 194);
    call_x_tails542(c, x, f_0886CA2C, 0x0893C858u);
    if (S8(x + 193) != 0) call_x_tails542(c, x, f_0893CACC, 0x0893C87Cu);
    else call_x_tails542(c, x, f_0893C88C, 0x0893C86Cu);
    frame_x_out(c);
}

SFA_FUNC(0898F970, hit_action_2_b) { hit_action_2_at(c, 0x0898F9A4u, 0x0898F9C4u, 0x0898F9CCu); }

SFA_FUNC(089950C8, hit_action_2_c) { hit_action_2_at(c, 0x089950FCu, 0x0899511Cu, 0x08995124u); }

/* (x): by +192, 0x0896C17C (set) or 0x0896BE9C. */
SFA_FUNC(0896BE60, pick_192_6be9c) {
    ARG(1) = (uint32_t)S8(ARG(0) + 192);
    ra20_pick_tails542(c, ARG(1) != 0, f_0896BE9C, 0x0896BE7Cu, f_0896C17C, 0x0896BE90u);
}



void f_08861848(Cpu *c);
void f_0886DC78(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails543(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): the byte timer +83 down; at 0 the landing (+73) and 0x0886DC78, else 0x08861848. */
static void timer83_land(Cpu *c, uint32_t ra_land, uint32_t ra_run) {
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    *B(c->r[5]) = (uint8_t)c->r[6];
    int done = (int8_t)c->r[6] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        if (c->r[5] != 0) {
            *B(ARG(0) + 4) = 1;
            *B(ARG(0) + 5) = 0;
            *B(ARG(0) + 6) = 3;
            *B(ARG(0) + 7) = 1;
            c->r[6] = 3;
        }
        c->r[5] = 1;
    }
    ra20_pick_tails543(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}

SFA_FUNC(089230BC, timer83_land_a) { timer83_land(c, 0x08923110u, 0x08923124u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887E14C(Cpu *c);
void f_0894071C(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails547(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails547(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails547(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails547(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a +77 of 1 runs 0x0894071C; else the step 2 with +656 cleared. */
SFA_FUNC(0893BFEC, flag77_1_or_step2) {
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    ARG(2) = 1;
    int one = ARG(1) == 1;
    ARG(1) = 2;
    if (!one) {
        c->r[29] -= 0x20;
        *W(c->r[29] + 16) = c->r[31];
        *B(ARG(0) + 7) = 2;
        *B(ARG(0) + 656) = 0;
        c->r[31] = *W(c->r[29] + 16);
        c->r[29] += 0x20;
        return;
    }
    ra20_pick_tails547(c, 0, f_0894071C, 0x0893C020u, f_0894071C, 0x0893C020u);
}

/* (x): step 0: a hit (+75) steps on with action 8, else the +77 clear and 0x08861848; step 1 a
 * hit runs 0x0886469C, else 0x08861848. */
SFA_FUNC(08985640, step01_hit_8) {
    uint32_t x = frame_x_in_tails547(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        if (S8(x + 75) < 0) {
            *B(x + 7) = 1;
            c->r[5] = 8;
            call_x_tails547(c, x, f_088616EC, 0x08985678u);
        } else {
            if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails547(c, x, f_0887E14C, 0x08985698u); }
            call_x_tails547(c, x, f_08861848, 0x089856A0u);
        }
    } else if (s == 1) {
        if (S8(x + 75) < 0) call_x_tails547(c, x, f_0886469C, 0x089856D4u);
        else call_x_tails547(c, x, f_08861848, 0x089856C4u);
    }
    frame_x_out_tails547(c);
}



void f_08861848(Cpu *c);
void f_08874894(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0893202C(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails550(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails550(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails550(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): 0x08861848; a +123 hop (step 8, +821 0, the rise 0x58000, x speed +0x20000) or, when the
 * frame's +1 is set and 0x08874894 holds, the 0x0887DD30 (0x6D) hop (step 8, +821 -1, rise
 * 0x48000, x speed +0x20000); then 0x0893202C. */
SFA_FUNC(08931DF0, hop_step_8) {
    uint32_t x = frame_x_in_tails550(c);
    call_x_tails550(c, x, f_08861848, 0x08931E04u);
    if (S8(x + 123) != 0) {
        ARG(0) = 8;
        *B(x + 7) = 8;
        *B(x + 0x334 + 1) = 0;
        *W(x + 100) = 0x58000;
        *W(x + 96) = *W(x + 96) + 0x20000;
        call_x_tails550(c, x, f_0893202C, 0x08931EA8u);
    } else {
        if (*B(*W(x + 296) + 1) != 0) {
            call_x_tails550(c, x, f_08874894, 0x08931E28u);
            if (c->r[2] != 0) {
                c->r[5] = 0x6D;
                call_x_tails550(c, x, f_0887DD30, 0x08931E38u);
                *B(x + 7) = 8;
                *B(x + 0x334 + 1) = 0xFF;
                *W(x + 100) = 0x48000;
                c->r[5] = 0x20000;
                *W(x + 96) = *W(x + 96) + 0x20000;
            }
        }
        call_x_tails550(c, x, f_0893202C, 0x08931E70u);
    }
    frame_x_out_tails550(c);
}



void f_08861848(Cpu *c);
void f_0887E278(Cpu *c);
void f_089376A8(Cpu *c);
void f_08938BB4(Cpu *c);
void f_08938C40(Cpu *c);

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

/* (x): 0x089376A8; with +123 0x08938BB4; else the +83 count down (0x08938C40 past 0), and unless
 * +238 already holds the facing side (2, or 1 with +11 clear) the +82 cycle on (0..7,
 * 0x0887E278 at its wrap) and 0x08861848. */
SFA_FUNC(08938ADC, cycle82_step) {
    uint32_t x = frame_x_in_tails551(c);
    call_x_tails551(c, x, f_089376A8, 0x08938AF0u);
    c->r[5] = x + 0x52;
    if (S8(x + 123) != 0) { call_x_tails551(c, x, f_08938BB4, 0x08938BA4u); frame_x_out_tails551(c); return; }
    ARG(0) = c->r[5] + 1;
    c->r[6] = (uint32_t)S8(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[6];
    if ((int8_t)c->r[6] < 0) { call_x_tails551(c, x, f_08938C40, 0x08938B8Cu); frame_x_out_tails551(c); return; }
    c->r[6] = *B(x + 11);
    uint32_t side = c->r[6] == 0 ? 1 : 2;
    c->r[6] = (uint32_t)S8(x + 238);
    if (c->r[6] == side) { call_x_tails551(c, x, f_08938BB4, 0x08938BA4u); frame_x_out_tails551(c); return; }
    uint32_t p = c->r[5];
    *B(p) = (uint8_t)(S8(p) + 1);
    *B(p) = (uint8_t)(S8(p) & 7);
    if ((int8_t)*B(p) == 0) call_x_tails551(c, x, f_0887E278, 0x08938B6Cu);
    call_x_tails551(c, x, f_08861848, 0x08938B74u);
    frame_x_out_tails551(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886D678(Cpu *c);
void f_0887E14C(Cpu *c);
void f_08987440(Cpu *c);
void f_089C1170(Cpu *c);
void f_089C1284(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails555(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails555(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails555(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* The special-move code +490 split into +236 (strength), +193 and +194 as the input reader
 * packs it (the byte stores in the original's order). */
static void special_code_split(uint32_t x) {
    int32_t r4 = S16(x + 490) >> 3;
    int32_t r5 = (int16_t)r4;
    *B(x + 236) = (uint8_t)r4;
    r4 = r5 >> 6;
    r5 = S8(x + 236) & 0x7E;
    int32_t r6 = (int32_t)((uint32_t)r4 << 16);
    *B(x + 236) = (uint8_t)r5;
    *B(x + 193) = (uint8_t)r4;
    r4 = S8(x + 236);
    r6 >>= 16;
    r5 = S8(x + 193);
    r4 >>= 1;
    r6 >>= 3;
    *B(x + 236) = (uint8_t)r4;
    r5 &= 2;
    *B(x + 194) = (uint8_t)r6;
    *B(x + 193) = (uint8_t)r5;
    r4 = S8(x + 194) & 0xE;
    r5 = S8(x + 193) >> 1;
    *B(x + 194) = (uint8_t)r4;
    *B(x + 193) = (uint8_t)r5;
    *B(x + 194) = (uint8_t)(S8(x + 194) >> 1);
}

/* (x): with +73 the special-move code split; when `check` takes it the move starts (steps 1, 0,
 * 8 for strength `strong` else 7, 0; +235 1) and `start` runs. */
static void special_start_tails555(Cpu *c, void (*check)(Cpu *), uint32_t ra_check, int32_t strong,
                          void (*start)(Cpu *), uint32_t ra_start) {
    uint32_t x = frame_x_in_tails555(c);
    if (S8(x + 73) != 0) {
        special_code_split(x);
        c->r[5] = (uint32_t)S8(x + 194);
        call_x_tails555(c, x, check, ra_check);
        if (c->r[2] != 0) {
            c->r[5] = (uint32_t)S8(x + 236);
            c->r[6] = (uint32_t)strong;
            *B(x + 4) = 1;
            *B(x + 5) = 0;
            *B(x + 6) = S8(x + 236) == strong ? 8 : 7;
            *B(x + 7) = 0;
            *B(x + 235) = 1;
            call_x_tails555(c, x, start, ra_start);
        }
    }
    frame_x_out_tails555(c);
}

/* (x): step 0 a hit (+75) launches (step 1, speeds 0xE0000 / 0 / -0x10000 / 0, action 0xA),
 * else the +77 clear and 0x08861848; step 1 a +77 steps on, then 0x0886D678; step 2 0x08987440
 * steps on when the x speed turns, then 0x0886D678; step 3 a hit runs 0x08864740, else
 * 0x08861848. */
SFA_FUNC(089856E4, launch_steps_a) {
    uint32_t x = frame_x_in_tails555(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        c->r[5] = (uint32_t)S8(x + 75);
        if ((int32_t)c->r[5] < 0) {
            *B(x + 7) = 1;
            *W(x + 96) = 0xE0000;
            *W(x + 100) = 0;
            *W(x + 104) = 0xFFFF0000u;
            *W(x + 108) = 0;
            c->r[5] = 0xA;
            call_x_tails555(c, x, f_088616EC, 0x08985734u);
        } else {
            if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails555(c, x, f_0887E14C, 0x08985754u); }
            call_x_tails555(c, x, f_08861848, 0x0898575Cu);
        }
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 77);
        if (c->r[5] != 0) *B(x + 7) = 2;
        call_x_tails555(c, x, f_0886D678, 0x08985784u);
    } else if (s == 2) {
        c->r[5] = 3;
        call_x_tails555(c, x, f_08987440, 0x0898579Cu);
        if ((int32_t)*W(x + 96) < 0) *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        call_x_tails555(c, x, f_0886D678, 0x089857BCu);
    } else if (s == 3) {
        if (S8(x + 75) < 0) call_x_tails555(c, x, f_08864740, 0x089857E0u);
        else call_x_tails555(c, x, f_08861848, 0x089857F0u);
    }
    frame_x_out_tails555(c);
}

SFA_FUNC(089C07BC, special_start_9) { special_start_tails555(c, f_089C1170, 0x089C0850u, 9, f_089C1284, 0x089C08A4u); }



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886D440(Cpu *c);
void f_0886DC78(Cpu *c);
void f_088823E0(Cpu *c);
void f_08987838(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails556(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails556(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails556(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a jump attack's steps as above with one action call (0x2B, 0x2F in the air), the push
 * (-3, 0x41) in the air or (0x13, 0x33) and 0x08987838. */
SFA_FUNC(08985800, jump_attack_steps_d) {
    uint32_t x = frame_x_in_tails556(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        *B(x + 7) = 1;
        call_x_tails556(c, x, f_0886D440, 0x0898582Cu);
        call_x_tails556(c, x, f_088370D8, 0x08985834u);
        c->r[5] = S8(x + 73) != 0 ? 0x2F : 0x2B;
        call_x_tails556(c, x, f_0886163C, 0x08985850u);
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 76);
        if (c->r[5] != 0) {
            *B(x + 7) = 2;
            *B(x + 237) = 0xFF;
            *H(x + 82) = 0x1E;
            int air = S8(x + 73) != 0;
            c->r[5] = air ? 0xFFFFFFFDu : 0x13;
            c->r[6] = air ? 0x41 : 0x33;
            call_x_tails556(c, x, f_088823E0, 0x089858A8u);
            call_x_tails556(c, x, f_08987838, 0x089858B0u);
        }
        call_x_tails556(c, x, f_08861848, 0x089858B8u);
    } else if (s == 2) {
        int32_t t = S16(x + 82) - 1;
        c->r[5] = (uint32_t)t << 16;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t != 0) call_x_tails556(c, x, f_08861848, 0x089858ECu);
        else {
            if (S8(x + 73) != 0) {
                *B(x + 4) = 1;
                c->r[5] = 3;
                *B(x + 5) = 0;
                *B(x + 6) = 3;
                *B(x + 7) = 1;
            }
            call_x_tails556(c, x, f_0886DC78, 0x08985918u);
        }
    }
    frame_x_out_tails556(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887E14C(Cpu *c);
void f_0890CC04(Cpu *c);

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

/* (x): a five-step move by +7: 0 waits for +77 (0x0887E14C, step on); 1 for +75 to go negative
 * (step 2, speeds +96 0xC0000 / +104 -0x10000, action 0x1B); 2 by +77 (2, or +96 negative: step
 * 3 with +104 -0x6000; else `check`); 3 for +96 negative (step 4, else `check`); 4 for +75
 * negative to 0x0886469C. Each waiting step runs 0x08861848. */
static void five_step_run(Cpu *c, uint32_t base, void (*check)(Cpu *)) {
    uint32_t x = frame_x_in_tails557(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        if (S8(x + 77) != 0) {
            call_x_tails557(c, x, f_0887E14C, base + 0x30);
            *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        }
        call_x_tails557(c, x, f_08861848, base + 0x44);
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 75);
        if ((int32_t)c->r[5] < 0) {
            *B(x + 7) = 2;
            *W(x + 96) = 0xC0000u;
            *W(x + 104) = 0xFFFF0000u;
            c->r[5] = 0x1B;
            call_x_tails557(c, x, f_088616EC, base + 0x90);
        } else call_x_tails557(c, x, f_08861848, base + 0x68);
    } else if (s == 2) {
        c->r[5] = 2;
        c->r[6] = (uint32_t)S8(x + 77);
        if (c->r[6] != 0) {
            int next = c->r[6] == 2;
            if (!next) {
                c->r[5] = *W(x + 96);
                next = (int32_t)c->r[5] < 0;
                if (!next) call_x_tails557(c, x, check, base + 0xDC);
            }
            if (next) {
                c->r[5] = 0xFFFFA000u;
                *B(x + 7) = 3;
                *W(x + 104) = 0xFFFFA000u;
            }
        }
        call_x_tails557(c, x, f_08861848, base + 0xE4);
    } else if (s == 3) {
        c->r[5] = *W(x + 96);
        if ((int32_t)c->r[5] < 0) *B(x + 7) = 4;
        else call_x_tails557(c, x, check, base + 0x108);
        call_x_tails557(c, x, f_08861848, base + 0x11C);
    } else {
        c->r[5] = 4;
        if (s == 4) {
            if (S8(x + 75) < 0) call_x_tails557(c, x, f_0886469C, base + 0x150);
            else call_x_tails557(c, x, f_08861848, base + 0x140);
        }
    }
    frame_x_out_tails557(c);
}

SFA_FUNC(0890B728, five_step_move) { five_step_run(c, 0x0890B728u, f_0890CC04); }



void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3180(Cpu *c);
void f_088D3A64(Cpu *c);
void f_089C07BC(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails570(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails570(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails570(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x, code, ra): a hit reaction's action 0x088D3A64 (x, code). */
static void react_action(Cpu *c, uint32_t x, uint32_t code, uint32_t ra) {
    ARG(0) = x; c->r[5] = code; c->r[31] = ra; f_088D3A64(c);
}

/* The knock-down state: +192 2, steps 1, 0, 5, 0. */
static void knock_down_state(Cpu *c, uint32_t x) {
    c->r[5] = 1;
    *B(x + 192) = 2;
    *B(x + 4) = 1;
    ARG(0) = 5;
    *B(x + 5) = 0;
    *B(x + 6) = 5;
    *B(x + 7) = 0;
}

/* (x): a landed hit's reaction (step 3) for a second fighter. The 2P side holding the +491 bit
 * 8 takes the special start 0x089C07BC. Else 0x08863A50 and 0x0886CA2C (+194, +235 1) run; a
 * crouching fighter caught on the ground with the +290 bits 6 and more than 64 above the
 * floor is launched (knocked down, +96 0x20000 / 0x40000 / 0x60000 by the strength +194, +100
 * -0x20000, +108 -0x4000, 0x088D3180, action 0x1F). Otherwise the reaction comes from the air
 * state +78, the crouch +193 and the strength (0..2): standing 0x12 (knocked down) / 0x13 /
 * 0x14, crouching 0x15 / 0x16 / 0x17, in the air 0x18 (knocked down) / 0x19 / 0x1A, crouching
 * in the air 0x1B / 0x1C / 0x1D. */
SFA_FUNC(089C3634, hit_reaction_pick_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    uint32_t x = frame_x_in_tails570(c);
    if (c->r[5] != 0 && (S8(x + 491) & 8)) { call_x_tails570(c, x, f_089C07BC, 0x089C36A0u); goto out; }
    *B(x + 7) = 3;
    call_x_tails570(c, x, f_08863A50, 0x089C366Cu);
    c->r[5] = (uint32_t)S8(x + 194);
    *B(x + 235) = 1;
    call_x_tails570(c, x, f_0886CA2C, 0x089C3680u);
    int crouch = S8(x + 193) != 0;
    c->r[5] = (uint32_t)S8(x + 193);
    int32_t s = S8(x + 194);
    c->r[6] = (uint32_t)s;
    int32_t air = S8(x + 78);
    ARG(0) = (uint32_t)air;
    if (crouch && air >= 0) {
        c->r[7] = *H(x + 290) & 6;
        c->r[8] = 6;
        if (c->r[7] == 6) {
            c->r[8] = (uint32_t)S16(x + 22);
            c->r[7] = (S16(x + 132) + 0x40) < (int32_t)c->r[8];
            if (c->r[7] != 0) {
                knock_down_state(c, x);
                *W(x + 104) = 0;
                ARG(0) = 0xFFFE0000u;
                c->r[5] = 0xFFFFC000u;
                *W(x + 100) = 0xFFFE0000u;
                *W(x + 108) = 0xFFFFC000u;
                if (s >= 0 && s <= 2) *W(x + 96) = 0x20000u * (uint32_t)(s + 1);
                call_x_tails570(c, x, f_088D3180, 0x089C3764u);
                c->r[5] = 0x1F;
                call_x_tails570(c, x, f_088D3A64, 0x089C3770u);
                goto out;
            }
        }
    }
    if (s < 0) { ARG(0) = crouch ? x : 2; goto out; }
    if (s > 2) { ARG(0) = x; goto out; }
    if (air == 0) {
        if (!crouch) {
            static const uint32_t ra[3] = { 0x089C37C8u, 0x089C37FCu, 0x089C37ECu };
            if (s == 0) knock_down_state(c, x);
            react_action(c, x, 0x12 + (uint32_t)s, ra[s]);
        } else {
            static const uint32_t ra[3] = { 0x089C381Cu, 0x089C3850u, 0x089C3840u };
            react_action(c, x, 0x15 + (uint32_t)s, ra[s]);
        }
    } else if (!crouch) {
        static const uint32_t ra[3] = { 0x089C3898u, 0x089C38CCu, 0x089C38BCu };
        if (s == 0) knock_down_state(c, x);
        react_action(c, x, 0x18 + (uint32_t)s, ra[s]);
    } else {
        static const uint32_t ra[3] = { 0x089C38ECu, 0x089C391Cu, 0x089C392Cu };
        react_action(c, x, 0x1B + (uint32_t)s, ra[s]);
    }
out:
    frame_x_out_tails570(c);
}


void f_08861674(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08948F7C(Cpu *c);
void f_0894CC44(Cpu *c);

/* (x): a landed hit's reaction for a third fighter (step 3): unless +386 is -1 or the 1P side
 * holds, the 2P side's +491 bit 0x10 takes the special 0x0894CC44 (0x13) then 0x08948F7C,
 * its bit 8 marks a crouch (+193 1). Then +192 2, +235 1, 0x08863A50, 0x0886CA2C (+194), and
 * the action 0x12 (0x18 in the air +78), + 3 crouching, + the strength +194 (0x08861674). */
SFA_FUNC(08948E94, hit_reaction_c) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0);
    c->r[5] = (uint32_t)S8(x + 386);
    c->r[6] = 0xFFFFFFFFu;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = x;
    if (c->r[5] != c->r[6]) {
        ARG(0) = (uint32_t)S8(x + 373);
        int p2 = ARG(0) != 0;
        ARG(0) = 3;
        if (p2) {
            uint32_t in = (uint32_t)S8(x + 491);
            c->r[5] = in & 0x10;
            ARG(0) = in & 8;
            if (c->r[5] != 0) {
                ARG(0) = x; c->r[5] = 0x13;
                f_0894CC44(c);
                ARG(0) = x; f_08948F7C(c);
                goto out;
            }
            int crouch = ARG(0) != 0;
            ARG(0) = 1;
            if (crouch) *B(x + 193) = 1;
            ARG(0) = 3;
        }
    } else ARG(0) = 3;
    c->r[5] = 2;
    *B(x + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(x + 192) = 2;
    *B(x + 235) = 1;
    ARG(0) = x; f_08863A50(c);
    c->r[5] = (uint32_t)S8(x + 194);
    ARG(0) = x; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[5] = ARG(0) == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(x + 193);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = (c->r[5] + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(x + 194);
    c->r[5] = (ARG(0) + c->r[6]) & 0xFFFF;
    ARG(0) = x; f_08861674(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_08861674(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08948E94(Cpu *c);
void f_08949EB4(Cpu *c);
void f_0894CC44(Cpu *c);

/* (x): the 2P side's crouching hit (step 3). Without the +491 bit 0x10 the special 0x0894CC44
 * (0x11) then 0x08948E94 take it. With bit 8 a crouch (+193 1): a motion 0x13 crouch that is
 * airborne (+73), not on its +386 move, with 48 or more on +366 and within 24 of the floor
 * becomes a launch (steps 1, 0, 8; +236 7, facing +697, +235 1, 0x08949EB4). Otherwise the
 * reaction: +192 2, +235 1, 0x08863A50, 0x0886CA2C, the action 0x12 (0x18 in the air) + 3
 * crouching + the strength; a crouch hit at strength 2 knocks down (steps 1, 0, 5, +123 0). */
SFA_FUNC(08948F7C, hit_reaction_2p_crouch) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    uint32_t x = ARG(0);
    c->r[5] = (uint32_t)S8(x + 373);
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    c->r[16] = x;
    if (c->r[5] != 0) {
        uint32_t in = (uint32_t)S8(x + 491);
        c->r[5] = in & 0x10;
        ARG(0) = in & 8;
        if (c->r[5] == 0) {
            ARG(0) = x; c->r[5] = 0x11;
            f_0894CC44(c);
            ARG(0) = x; f_08948E94(c);
            goto out;
        }
        int crouch = ARG(0) != 0;
        ARG(0) = 1;
        if (crouch) {
            c->r[5] = (uint32_t)S8(x + 338);
            c->r[6] = 0x13;
            *B(x + 193) = 1;
            if (c->r[5] == c->r[6]) {
                ARG(0) = 3;
                c->r[5] = (uint32_t)S8(x + 386);
                if (c->r[5] != 0) goto react;
                c->r[5] = S16(x + 366) < 48;
                if (c->r[5] != 0) goto react;
                c->r[5] = (uint32_t)S8(x + 73);
                if (c->r[5] == 0) goto react;
                c->r[5] = (uint32_t)(S16(x + 132) + 0x18);
                c->r[6] = (uint32_t)S16(x + 22);
                c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
                int far = c->r[5] != 0;
                c->r[5] = 1;
                if (!far) {
                    *B(x + 4) = 1;
                    c->r[5] = 8;
                    *B(x + 5) = 0;
                    *B(x + 6) = 8;
                    *B(x + 7) = 0;
                    c->r[5] = 7;
                    c->r[6] = (uint32_t)S8(x + 697);
                    *B(x + 236) = 7;
                    *B(x + 11) = (uint8_t)c->r[6];
                    *B(x + 235) = 1;
                    ARG(0) = x; f_08949EB4(c);
                    goto out;
                }
            }
        }
    }
    ARG(0) = 3;
react:
    c->r[17] = 2;
    *B(x + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(x + 192) = 2;
    *B(x + 235) = 1;
    ARG(0) = x; f_08863A50(c);
    c->r[5] = (uint32_t)S8(x + 194);
    ARG(0) = x; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[5] = ARG(0) == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(x + 193);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = (c->r[5] + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(x + 194);
    c->r[5] = (ARG(0) + c->r[6]) & 0xFFFF;
    ARG(0) = x; f_08861674(c);
    ARG(0) = (uint32_t)S8(x + 193);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(x + 194);
        int str2 = ARG(0) == c->r[17];
        ARG(0) = 1;
        if (str2) {
            *B(x + 4) = 1;
            ARG(0) = 5;
            *B(x + 5) = 0;
            *B(x + 6) = 5;
            *B(x + 7) = 0;
            *B(x + 123) = 0;
        }
    }
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}


#define HIT_RES 0x092E1228u

void f_088616EC(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A890(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (fighter): 0x088D3EC0. Without a +228 part: +82 counts up from 0 (+74 = 1, +7 on and +536 down once it
   started). With one: +828 counts down; at 0 the grab 0x5D + strength (0x0886A890): caught step 6, the
   part's +123 = 1, the hit 0x60, +591 = 1, the opponent nudged 2 off a wall (+238 cleared), +828 / +832
   = 0x3C, move 0x32, the opponent's move 6 (0x08861724) and a lift (y 6.0); missed, once the part's +4
   reaches 2, +74 = 1 and +7 on. A frame keeping s0..s2. */
SFA_FUNC(089C8EA4, hold_part_5d) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; c->r[16] = o;
    *W(c->r[29] + 20) = s1; *W(c->r[29] + 24) = s2; *W(c->r[29] + 28) = ra;
    gaddr part = *W(o + 228); c->r[17] = part;
    ARG(0) = o; f_088D3EC0(c);
    if (part == 0) {
        int16_t h = S16(o + 82);
        if (h != 0) {
            *B(o + 74) = 1;
            *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
            *B(o + 536) = (uint8_t)(*B(o + 536) - 1);
        } else *H(o + 82) = (uint16_t)(h + 1);
    } else {
        int32_t t = (int32_t)*W(o + 828);
        if (t > 0) *W(o + 828) = (uint32_t)(t - 1);
        else {
            ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 194) + 0x5D); f_0886A890(c);
            if (c->r[2] != 0) {
                *B(o + 7) = 6;
                c->r[18] = 1;
                *B(part + 123) = 1;
                gaddr p = *W(o + 92); c->r[17] = p;
                ARG(0) = o; ARG(1) = 0x60; f_0886B68C(c);
                *B(o + 591) = 1;
                if (S8(p + 238) != 0) {
                    uint8_t f = *B(p + 11);
                    *B(p + 238) = 0;
                    int32_t x = S16(p + 18);
                    *H(p + 18) = (uint16_t)(f != 0 ? x + 2 : x - 2);
                }
                *W(o + 828) = 0x3C; *W(o + 832) = 0x3C;
                ARG(0) = o; ARG(1) = 0x32; f_088616EC(c);
                ARG(0) = p; ARG(1) = 6; f_08861724(c);
                *W(p + 96) = 0; *W(p + 100) = 0x60000; *W(p + 104) = 0; *W(p + 108) = 0;
            } else if (!(*B(part + 4) < 2)) {
                *B(o + 74) = 1;
                *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
            }
        }
    }
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; c->r[29] += 0x20;
}

/* (fighter): on +77 +82 = 0x10, +77 cleared, the result's +35 = 0x18, +7 on and the hit by strength from
   0x08A5FFB8 plus +826 (one more past step 2), with 0x0886E3CC (9, 8) on both sides; ticked. A frame
   keeping s0, s1 (the opponent). */
SFA_FUNC(089160E4, hold_tab_ffb8) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = s1;
    gaddr p = *W(o + 92); c->r[17] = p;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 24) = ra;
    c->r[16] = o;
    ARG(1) = (uint32_t)S8(o + 77);
    if (ARG(1) != 0) {
        *H(o + 82) = 0x10; *B(o + 77) = 0;
        *B(HIT_RES + 35) = 0x18;
        int16_t n = (int16_t)(S16(0x08A5FFB8u + (uint32_t)(S8(o + 194) * 2)) + S8(o + 0x334 + 6));
        uint32_t st = *B(o + 7);
        if (st != 2) n = (int16_t)(n + 1);
        *B(o + 7) = (uint8_t)(st + 1);
        ARG(0) = o; ARG(1) = (uint32_t)(int32_t)n; f_0886B68C(c);
        ARG(0) = o; ARG(1) = 9; ARG(2) = 8; f_0886E3CC(c);
        ARG(0) = p; ARG(1) = 9; ARG(2) = 8; f_0886E3CC(c);
    }
    ARG(0) = o; f_08861848(c);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A2F4(Cpu *c);
void f_0886A540(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886AFB0(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887CD7C(Cpu *c);
void f_089178BC(Cpu *c);
void f_0886AE58(Cpu *c);

/* (fighter): standing once ended; ticked without a frame flag; with one, throw 0x44 + strength: caught
   +7 on, the meter by 0x14 and move 0x1A; missed ticked. */
SFA_FUNC(08915B68, grab_44s) {
    gaddr o = ARG(0);
    if (S8(o + 75) & 0x80) { ARG(0) = o; f_0886469C(c); }
    else if (S8(o + 77) == 0) { ARG(0) = o; f_08861848(c); }
    else {
        ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 194) + 0x44); f_0886A6D4(c);
        if (c->r[2] != 0) {
            *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
            ARG(0) = o; ARG(1) = 0x14; f_0886CA2C(c);
            ARG(0) = o; ARG(1) = 0x1A; f_088616EC(c);
        } else { ARG(0) = o; f_08861848(c); }
    }
}

/* (fighter): ticked until it lands (0x08862004); then on the floor (+73 cleared, +20 at +132), the landing
   cue and throw 0x4A: caught +82 cleared, +7 on, 0x0887CD7C and 0x089178BC; missed step 8 and move 0x1B. */
SFA_FUNC(08916048, land_grab_4a) {
    gaddr o = ARG(0);
    ARG(0) = o; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = o; f_08861848(c); }
    else {
        *B(o + 73) = 0;
        *W(o + 20) = (uint32_t)S16(o + 132) << 16;
        ARG(0) = o; f_0887C614(c);
        ARG(0) = o; ARG(1) = 0x4A; f_0886A6D4(c);
        if (c->r[2] == 0) { *B(o + 7) = 8; ARG(0) = o; ARG(1) = 0x1B; f_088616EC(c); }
        else {
            *H(o + 82) = 0;
            *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
            ARG(0) = o; f_0887CD7C(c);
            ARG(0) = o; f_089178BC(c);
        }
    }
}

/* (fighter): ticked until its animation ends; then throw 0x55 + strength: caught step 3, the meter by 6,
   0x08837098, move 7 and 0x0886DDCC; missed +7 on and move 4. */
SFA_FUNC(089692D4, grab_55s) {
    gaddr o = ARG(0);
    if (S8(o + 75) >= 0) { ARG(0) = o; f_08861848(c); }
    else {
        ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 194) + 0x55); f_0886A6D4(c);
        if (c->r[2] != 0) {
            *B(o + 7) = 3;
            ARG(0) = o; ARG(1) = 6; f_0886CA2C(c);
            ARG(0) = o; f_08837098(c);
            ARG(0) = o; ARG(1) = 7; f_088616EC(c);
            ARG(0) = o; f_0886DDCC(c);
        } else {
            *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
            ARG(0) = o; ARG(1) = 4; f_088616EC(c);
        }
    }
}

/* (fighter): +75 bit 7 hands over to 0x0886469C; without +77 ticked; else throw 0x54 + strength: caught +7
   on, +82 = strength + 1, the meter by 0xF and move 0x20; missed ticked. */
SFA_FUNC(08916F98, grab_54) {
    gaddr o = ARG(0);
    if (S8(o + 75) & 0x80) { ARG(0) = o; f_0886469C(c); }
    else if (S8(o + 77) == 0) { ARG(0) = o; f_08861848(c); }
    else {
        ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 194) + 0x54); f_0886A6D4(c);
        if (c->r[2] == 0) { ARG(0) = o; f_08861848(c); }
        else {
            *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
            *H(o + 82) = (uint16_t)(S8(o + 194) + 1);
            ARG(0) = o; ARG(1) = 0xF; f_0886CA2C(c);
            ARG(0) = o; ARG(1) = 0x20; f_088616EC(c);
        }
    }
}

/* (fighter, opponent, a2): can a throw land? In the air with the opponent's +816 clear, only standing
   still in state 1 / 0 / 7, then the air throw check 0x0886A540 (fighter, a2); otherwise not while the
   opponent has +543 / +702 / +573 / +270, nor in state 1 outside substates 0 / 1 / 2 / 9, nor with all
   three of its first bytes at +256 clear; then 0x0886AFB0 (fighter, opponent, a2). */
SFA_FUNC(0886AE58, throw_allowed) {
    gaddr o = ARG(0), p = ARG(1), x = ARG(2);
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = ra;
    if (S8(o + 80) != 0 && *W(p + 816) == 0) {
        if (*B(o + 4) != 1 || *B(o + 5) != 0 || *B(o + 6) != 7) c->r[2] = 0;
        else { ARG(0) = o; ARG(1) = x; ARG(2) = x; f_0886A540(c); }
        c->r[31] = ra; c->r[29] += 0x20; return;
    }
    int ok = 1;
    if ((S8(p + 543) | S8(p + 702) | S8(p + 573) | S8(p + 270)) != 0) ok = 0;
    else if (*B(p + 4) == 1) {
        uint32_t ss = *B(p + 5);
        if (!(ss == 0 || ss == 1 || ss == 2 || ss == 9)) ok = 0;
    }
    if (ok) {
        gaddr q = *W(p + 256);
        if (*B(q) == 0 && *B(q + 1) == 0 && *B(q + 2) == 0) ok = 0;
    }
    if (ok) { ARG(0) = o; ARG(1) = p; ARG(2) = x; ARG(3) = x; f_0886AFB0(c); }
    else c->r[2] = 0;
    c->r[31] = ra; c->r[29] += 0x20;
}

/* (fighter, a1): the opponent picked (0x0886A2F4, 1); a throw only while its +73 is set, by the
   throw-allowed check (fighter, opponent, a1). */
SFA_FUNC(0886AE04, throw_allowed_73) {
    gaddr o = ARG(0), x = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = s1;
    c->r[16] = x; c->r[17] = o;
    *W(c->r[29] + 24) = ra;
    ARG(0) = o; ARG(1) = 1; f_0886A2F4(c);
    gaddr p = *W(o + 92);
    c->r[2] = 0;
    if (S8(p + 73) != 0) { ARG(0) = o; ARG(1) = p; ARG(2) = x; f_0886AE58(c); }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}



void f_0886AAE8(Cpu *c);
void f_08873BF0(Cpu *c);

/* The hit test (0x08873BF0) of the attacker's box k (+224, 32 bytes each) against the fighter's box
   set (+220, 8 bytes per entry, entry `ix`); on a hit the hit cues play (0x0886AAE8) and 1 is
   returned, else 0. */
static void hit_test(Cpu *c, gaddr a, gaddr f, uint32_t k, uint32_t ix, uint32_t back1, uint32_t back2) {
    gaddr box = *W(a + 224) + (k << 5);
    c->r[18] = box;
    ARG(0) = a; ARG(1) = f; ARG(2) = box; ARG(3) = *W(f + 220) + ix * 8;
    c->r[31] = back1; f_08873BF0(c);
    if (c->r[2] == 0) return;
    ARG(0) = a; ARG(1) = f; ARG(2) = box;
    c->r[31] = back2; f_0886AAE8(c);
    c->r[2] = 1;
}

static void enter3(Cpu *c, gaddr a, gaddr f, uint32_t sv[4]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[18]; sv[3] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[17] = a; c->r[16] = f;
    *W(c->r[29] + 24) = sv[2]; *W(c->r[29] + 28) = sv[3];
    c->r[18] = ARG(2);
}

static void leave3(Cpu *c, const uint32_t sv[4]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[18] = sv[2]; c->r[31] = sv[3];
    c->r[29] += 0x20;
}

/* (attacker, fighter, k): unless the fighter is out of reach (+135), the hit test against the
   fighter's current frame's box set (+256 +3). */
SFA_FUNC(0886AFB0, hit_check_box) {
    gaddr a = ARG(0), f = ARG(1);
    uint32_t k = ARG(2), sv[4];
    enter3(c, a, f, sv);
    c->r[2] = 0;
    if (S8(f + 135) == 0) hit_test(c, a, f, k, *B(*W(f + 256) + 3), 0x0886B00Cu, 0x0886B020u);
    leave3(c, sv);
}



#define NONE 0xFFFFFFFFu
#define PLAIN(check, b1, start, b2) { check, NONE, NONE, b1, start, NONE, b2 }
#define INPUT(check, off, code, b1, start, b2) { check, off, code, b1, start, NONE, b2 }
#define COUNT(t) ((int)(sizeof(t) / sizeof((t)[0])))

void f_08867708(Cpu *c);
void f_08869008(Cpu *c);
void f_088699FC(Cpu *c);
void f_08869E20(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_0893D0E8(Cpu *c);
void f_0893D1B0(Cpu *c);
void f_0893D22C(Cpu *c);
void f_0893D314(Cpu *c);
void f_0893D3C4(Cpu *c);
void f_0893D478(Cpu *c);
void f_0893D508(Cpu *c);
void f_0893D5B8(Cpu *c);
void f_0893D720(Cpu *c);
void f_0893D80C(Cpu *c);
void f_0893D964(Cpu *c);
void f_0893DA50(Cpu *c);
void f_0893DAF8(Cpu *c);
void f_08949310(Cpu *c);
void f_089493A0(Cpu *c);
void f_08949430(Cpu *c);
void f_089494D4(Cpu *c);
void f_08949568(Cpu *c);
void f_08949618(Cpu *c);
void f_089496C8(Cpu *c);
void f_08949778(Cpu *c);
void f_0894984C(Cpu *c);
void f_089498F8(Cpu *c);
void f_08949980(Cpu *c);
void f_08949B5C(Cpu *c);
void f_0894CB54(Cpu *c);
void f_0896C4F8(Cpu *c);
void f_0896C58C(Cpu *c);
void f_0896C620(Cpu *c);
void f_0896C6C4(Cpu *c);
void f_0896C7A0(Cpu *c);
void f_0896C870(Cpu *c);
void f_0896C958(Cpu *c);
void f_0896CAC8(Cpu *c);
void f_0899EC38(Cpu *c);
void f_0899ECE8(Cpu *c);
void f_0899ED7C(Cpu *c);
void f_0899EEC4(Cpu *c);
void f_0899EF58(Cpu *c);
void f_0899EFE8(Cpu *c);
void f_0899F084(Cpu *c);
void f_0899F0F8(Cpu *c);
void f_0899F178(Cpu *c);
void f_089A03AC(Cpu *c);

/* One step: `check` (fighter, fighter + off, code), where NONE leaves that argument as it was, and
   the move's `start` (fighter, arg) when it passes. */
typedef struct {
    void (*check)(Cpu *);
    uint32_t off, code, back_check;
    void (*start)(Cpu *);
    uint32_t arg, back_start;
} Check;

/* The steps in order; returns 1 as soon as a start returns nonzero. */
static int run_inputs319(Cpu *c, gaddr o, const Check *t, int n) {
    for (int i = 0; i < n; i++) {
        if (t[i].off != NONE) ARG(1) = o + t[i].off;
        ARG(0) = o;
        if (t[i].code != NONE) ARG(2) = t[i].code;
        c->r[31] = t[i].back_check;
        t[i].check(c);
        if (c->r[2] == 0) continue;
        ARG(0) = o;
        if (t[i].arg != NONE) ARG(1) = t[i].arg;
        c->r[31] = t[i].back_start;
        t[i].start(c);
        if (c->r[2] != 0) return 1;
    }
    return 0;
}

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): on the ground +0x3B8 is cleared first; two of the inputs are different ones for a
   choice below 0. */
SFA_FUNC(0893CE6C, move_inputs_3ce6c) {
    static const Check first[] = {
        PLAIN(f_0886A1E4, 0x0893CE94u, f_0893D22C, 0x0893CEA4u),
        INPUT(f_08867708, 0x390, 0x1F, 0x0893CEBCu, f_0893D3C4, 0x0893CECCu),
        INPUT(f_08867708, 0x388, 0x18, 0x0893CEE4u, f_0893D478, 0x0893CEF4u),
        INPUT(f_08867708, 0x380, 0x1C, 0x0893CF0Cu, f_0893D314, 0x0893CF1Cu),
        INPUT(f_08867708, 0x398, 0x1D, 0x0893CF34u, f_0893D508, 0x0893CF44u),
        INPUT(f_08867708, 0x350, 0x15, 0x0893CF5Cu, f_0893D720, 0x0893CF6Cu),
        INPUT(f_08867708, 0x358, 0x16, 0x0893CF84u, f_0893D80C, 0x0893CF94u),
    };
    static const Check below[] = {
        INPUT(f_08867708, 0x3A0, 0x11, 0x0893CFB8u, f_0893DA50, 0x0893CFC8u),
        INPUT(f_08867708, 0x3A8, 0x12, 0x0893CFE0u, f_0893DAF8, 0x0893CFF0u),
    };
    static const Check others[] = {
        INPUT(f_08867708, 0x368, 0x13, 0x0893D010u, f_0893DA50, 0x0893D020u),
        INPUT(f_08867708, 0x370, 0x14, 0x0893D038u, f_0893DAF8, 0x0893D048u),
    };
    static const Check last[] = {
        INPUT(f_08867708, 0x360, 0x1, 0x0893D060u, f_0893D964, 0x0893D070u),
        INPUT(f_08867708, 0x378, 0xB, 0x0893D088u, f_0893D1B0, 0x0893D098u),
        PLAIN(f_0886A264, 0x0893D0A8u, f_0893D5B8, 0x0893D0B8u),
        PLAIN(f_0886A2D8, 0x0893D0C8u, f_0893D0E8, 0x0893D0D8u),
    };
    gaddr o = ARG(0);
    int32_t air = S8(o + 73);
    uint32_t sv[2];
    enter(c, o, sv);
    if (air == 0) *B(o + 0x3B8) = 0;
    if (!run_inputs319(c, o, first, COUNT(first))) {
        int ended = S8(o + 386) < 0 ? run_inputs319(c, o, below, COUNT(below)) : run_inputs319(c, o, others, COUNT(others));
        if (!ended) run_inputs319(c, o, last, COUNT(last));
    }
    leave(c, sv);
}

/* (fighter): four of the starts take a number. */
SFA_FUNC(0896C368, move_inputs_6c368) {
    static const Check t[] = {
        PLAIN(f_0886A1E4, 0x0896C37Cu, f_0896C870, 0x0896C38Cu),
        INPUT(f_08869008, 0x378, 0x31, 0x0896C3A4u, f_0896C6C4, 0x0896C3B4u),
        INPUT(f_08869008, 0x370, 0x35, 0x0896C3CCu, f_0896C620, 0x0896C3DCu),
        { f_088699FC, 0x358, 0x3E, 0x0896C3F4u, f_0896C4F8, 3, 0x0896C408u },
        { f_08869008, 0x350, 0x2C, 0x0896C420u, f_0896C4F8, 4, 0x0896C434u },
        { f_08869008, 0x360, 0x2D, 0x0896C44Cu, f_0896C58C, 6, 0x0896C460u },
        { f_08869008, 0x368, 0x2B, 0x0896C478u, f_0896C58C, 7, 0x0896C488u },
        PLAIN(f_0886A264, 0x0896C498u, f_0896C958, 0x0896C4A8u),
        PLAIN(f_08869E20, 0x0896C4B8u, f_0896C7A0, 0x0896C4C8u),
        PLAIN(f_0886A2D8, 0x0896C4D8u, f_0896CAC8, 0x0896C4E8u),
    };
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    run_inputs319(c, o, t, COUNT(t));
    leave(c, sv);
}

/* (fighter): one check (0x0894CB54) is left out for the choice -1. */
SFA_FUNC(0894912C, move_inputs_4912c) {
    static const Check first[] = {
        PLAIN(f_0886A1E4, 0x08949140u, f_08949B5C, 0x08949150u),
        INPUT(f_08867708, 0x388, 0x1B, 0x08949168u, f_08949778, 0x08949178u),
        INPUT(f_08867708, 0x380, 0x18, 0x08949190u, f_089496C8, 0x089491A0u),
        INPUT(f_08867708, 0x378, 0x17, 0x089491B8u, f_08949618, 0x089491C8u),
        INPUT(f_08867708, 0x370, 0x1A, 0x089491E0u, f_08949568, 0x089491F0u),
        INPUT(f_08869008, 0x368, 0x2B, 0x08949208u, f_089494D4, 0x08949218u),
        INPUT(f_08869008, 0x360, 0x2C, 0x08949230u, f_08949430, 0x08949240u),
        INPUT(f_08867708, 0x358, 0x6, 0x08949258u, f_089493A0, 0x08949268u),
        INPUT(f_088699FC, 0x350, 0x3E, 0x08949280u, f_08949310, 0x08949290u),
    };
    static const Check extra[] = { PLAIN(f_0894CB54, 0x089492B0u, f_0894984C, 0x089492C0u) };
    static const Check last[] = {
        PLAIN(f_0886A2D8, 0x089492D0u, f_089498F8, 0x089492E0u),
        PLAIN(f_0886A264, 0x089492F0u, f_08949980, 0x08949300u),
    };
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    if (!run_inputs319(c, o, first, COUNT(first))) {
        int ended = S8(o + 386) != -1 ? run_inputs319(c, o, extra, 1) : 0;
        if (!ended) run_inputs319(c, o, last, COUNT(last));
    }
    leave(c, sv);
}

/* (fighter): in state 1 / 0 / 7 with the move 6 running, 0x089A03AC runs between two inputs. */
SFA_FUNC(0899EA90, move_inputs_9ea90) {
    static const Check first[] = {
        PLAIN(f_0886A1E4, 0x0899EAA4u, f_0899EC38, 0x0899EAB4u),
        INPUT(f_08867708, 0x350, 0x1A, 0x0899EACCu, f_0899EEC4, 0x0899EADCu),
        INPUT(f_08867708, 0x358, 0x1B, 0x0899EAF4u, f_0899EF58, 0x0899EB04u),
        INPUT(f_08867708, 0x360, 0x17, 0x0899EB1Cu, f_0899EFE8, 0x0899EB2Cu),
        INPUT(f_08867708, 0x368, 0x8, 0x0899EB44u, f_0899F084, 0x0899EB54u),
        INPUT(f_08867708, 0x370, 0x10, 0x0899EB6Cu, f_0899F0F8, 0x0899EB7Cu),
    };
    static const Check last[] = {
        INPUT(f_08867708, 0x378, 0x1, 0x0899EBD8u, f_0899F178, 0x0899EBE8u),
        PLAIN(f_0886A264, 0x0899EBF8u, f_0899ED7C, 0x0899EC08u),
        PLAIN(f_0886A2D8, 0x0899EC18u, f_0899ECE8, 0x0899EC28u),
    };
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    if (!run_inputs319(c, o, first, COUNT(first))) {
        if (*B(o + 4) == 1 && *B(o + 5) == 0 && *B(o + 6) == 7 && S8(o + 236) == 6) {
            ARG(0) = o;
            f_089A03AC(c);
        }
        run_inputs319(c, o, last, COUNT(last));
    }
    leave(c, sv);
}



void f_08867708(Cpu *c);
void f_08868488(Cpu *c);
void f_08868A34(Cpu *c);
void f_08869008(Cpu *c);
void f_08869C88(Cpu *c);
void f_08869E20(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_08983E64(Cpu *c);
void f_08983EFC(Cpu *c);
void f_08983F74(Cpu *c);
void f_08983FFC(Cpu *c);
void f_089840B4(Cpu *c);
void f_08984128(Cpu *c);
void f_08984194(Cpu *c);
void f_08984250(Cpu *c);
void f_089842B8(Cpu *c);
void f_0898431C(Cpu *c);
void f_089843F8(Cpu *c);
void f_0898454C(Cpu *c);
void f_08994144(Cpu *c);
void f_089941D0(Cpu *c);
void f_08994290(Cpu *c);
void f_08994314(Cpu *c);
void f_089943C4(Cpu *c);
void f_08994448(Cpu *c);
void f_089944C0(Cpu *c);
void f_089945AC(Cpu *c);
void f_08994630(Cpu *c);
void f_089946D0(Cpu *c);
void f_0899476C(Cpu *c);
void f_0899489C(Cpu *c);
void f_0899493C(Cpu *c);

/* One step: `check` (fighter, fighter + off, code), where NONE leaves that argument as it was, and
   the move's `start` (fighter) when it passes. */
typedef struct {
    void (*check)(Cpu *);
    uint32_t off, code, back_check;
    void (*start)(Cpu *);
    uint32_t back_start;
} Check_inputs326;

/* (fighter): the steps in order; a start that returns nonzero ends them. The last start's answer
   is not looked at. A 0x20 frame keeping s0. */
static void run_checks(Cpu *c, const Check_inputs326 *t, int n) {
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

SFA_FUNC(08983C98, move_inputs_83c98) {
    static const Check_inputs326 t[12] = {
        { f_0886A1E4, NONE, NONE, 0x08983CACu, f_0898431C, 0x08983CBCu },
        { f_08869008, 0x368, 0x35, 0x08983CD4u, f_08983FFC, 0x08983CE4u },
        { f_08869008, 0x378, 0x32, 0x08983CFCu, f_08983EFC, 0x08983D0Cu },
        { f_08869008, 0x380, 0x31, 0x08983D24u, f_08983E64, 0x08983D34u },
        { f_08869008, 0x358, 0x2B, 0x08983D4Cu, f_08984194, 0x08983D5Cu },
        { f_08869008, 0x370, 0x30, 0x08983D74u, f_08983F74, 0x08983D84u },
        { f_08869008, 0x350, 0x2C, 0x08983D9Cu, f_089840B4, 0x08983DACu },
        { f_08869008, 0x360, 0x2A, 0x08983DC4u, f_08984128, 0x08983DD4u },
        { f_08869C88, NONE, NONE, 0x08983DE4u, f_089842B8, 0x08983DF4u },
        { f_08869E20, NONE, NONE, 0x08983E04u, f_08984250, 0x08983E14u },
        { f_0886A264, NONE, NONE, 0x08983E24u, f_089843F8, 0x08983E34u },
        { f_0886A2D8, NONE, NONE, 0x08983E44u, f_0898454C, 0x08983E54u },
    };
    run_checks(c, t, 12);
}

SFA_FUNC(08993F48, move_inputs_93f48) {
    static const Check_inputs326 t[13] = {
        { f_0886A1E4, NONE, NONE, 0x08993F5Cu, f_089941D0, 0x08993F6Cu },
        { f_08868488, 0x350, 0x21, 0x08993F84u, f_089946D0, 0x08993F94u },
        { f_08867708, 0x358, 0x17, 0x08993FACu, f_0899476C, 0x08993FBCu },
        { f_08868A34, 0x360, 0x26, 0x08993FD4u, f_089945AC, 0x08993FE4u },
        { f_08869008, 0x368, 0x31, 0x08993FFCu, f_0899489C, 0x0899400Cu },
        { f_08869008, 0x370, 0x35, 0x08994024u, f_08994630, 0x08994034u },
        { f_08867708, 0x378, 0xE, 0x0899404Cu, f_089943C4, 0x0899405Cu },
        { f_08867708, 0x380, 0x2, 0x08994074u, f_089944C0, 0x08994084u },
        { f_08869008, 0x388, 0x2B, 0x0899409Cu, f_08994290, 0x089940ACu },
        { f_08869008, 0x390, 0x2D, 0x089940C4u, f_08994314, 0x089940D4u },
        { f_0886A264, NONE, NONE, 0x089940E4u, f_0899493C, 0x089940F4u },
        { f_08869E20, NONE, NONE, 0x08994104u, f_08994448, 0x08994114u },
        { f_0886A2D8, NONE, NONE, 0x08994124u, f_08994144, 0x08994134u },
    };
    run_checks(c, t, 13);
}


#include "../object/step.h"

void f_08861848(Cpu *c);
void f_08864740(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_crouch166(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static int ended(gaddr o) { return S8(o + 75) < 0; }

/* (fighter): ended: crouching; else ticked. */
static void crouch_or_tick(Cpu *c, uint32_t b1, uint32_t b2) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in(c, &ra);
    if (ended(o)) call1(c, o, f_08864740, b1);
    else call1(c, o, f_08861848, b2);
    frame_out_crouch166(c, ra);
}

SFA_FUNC(089A2E6C, move_crouch_or_tick_2e6c) { crouch_or_tick(c, 0x089A2E88u, 0x089A2E9Cu); }



void f_08867708(Cpu *c);
void f_08868488(Cpu *c);
void f_08868640(Cpu *c);
void f_08868A34(Cpu *c);
void f_08869008(Cpu *c);
void f_088699FC(Cpu *c);
void f_08869C88(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_088F7404(Cpu *c);
void f_088F74B8(Cpu *c);
void f_088F7530(Cpu *c);
void f_088F75E0(Cpu *c);
void f_088F7684(Cpu *c);
void f_088F7710(Cpu *c);
void f_088F77C4(Cpu *c);
void f_088F7878(Cpu *c);
void f_088F7950(Cpu *c);
void f_088F79C0(Cpu *c);
void f_088F7A54(Cpu *c);
void f_088F7B94(Cpu *c);
void f_088F7C30(Cpu *c);
void f_088F7CD0(Cpu *c);
void f_088F7DC4(Cpu *c);
void f_08901B0C(Cpu *c);
void f_08901B7C(Cpu *c);
void f_08901BFC(Cpu *c);
void f_08901CC4(Cpu *c);
void f_08901D44(Cpu *c);
void f_08901DF4(Cpu *c);
void f_08901EB0(Cpu *c);
void f_08901F30(Cpu *c);
void f_08901FBC(Cpu *c);
void f_0890203C(Cpu *c);
void f_089020E8(Cpu *c);
void f_08902260(Cpu *c);
void f_089062C8(Cpu *c);
void f_08906350(Cpu *c);
void f_089063D0(Cpu *c);
void f_0890645C(Cpu *c);
void f_089064E0(Cpu *c);
void f_08906580(Cpu *c);
void f_08906694(Cpu *c);
void f_08906770(Cpu *c);
void f_08909820(Cpu *c);
void f_08909888(Cpu *c);
void f_08909924(Cpu *c);
void f_08909998(Cpu *c);
void f_08909A20(Cpu *c);
void f_08909B68(Cpu *c);
void f_08909BDC(Cpu *c);
void f_08909C50(Cpu *c);
void f_08909CBC(Cpu *c);
void f_08909D28(Cpu *c);
void f_08909DD4(Cpu *c);
void f_08909EB0(Cpu *c);
void f_0892A59C(Cpu *c);
void f_0892A634(Cpu *c);
void f_0892A6D8(Cpu *c);
void f_0892A748(Cpu *c);
void f_0892A7BC(Cpu *c);
void f_0892A878(Cpu *c);
void f_0892A934(Cpu *c);
void f_0892A9D4(Cpu *c);
void f_0892AA80(Cpu *c);
void f_0892AB8C(Cpu *c);
void f_0892AC60(Cpu *c);
void f_0892AD04(Cpu *c);
void f_0892AD84(Cpu *c);
void f_0895C4FC(Cpu *c);
void f_0895C594(Cpu *c);
void f_0895C654(Cpu *c);
void f_0895C6D8(Cpu *c);
void f_0895C7A8(Cpu *c);
void f_0895C82C(Cpu *c);
void f_0895C8BC(Cpu *c);
void f_0895C940(Cpu *c);
void f_0895CA08(Cpu *c);
void f_0895CAA8(Cpu *c);
void f_0895CB48(Cpu *c);
void f_0895CBD4(Cpu *c);
void f_0898A040(Cpu *c);
void f_0898A0D0(Cpu *c);
void f_0898A164(Cpu *c);
void f_0898A1F8(Cpu *c);
void f_0898A284(Cpu *c);
void f_0898A344(Cpu *c);
void f_0898A3CC(Cpu *c);
void f_0898A454(Cpu *c);
void f_0898A4DC(Cpu *c);
void f_0898A568(Cpu *c);
void f_0898A5EC(Cpu *c);
void f_0898A69C(Cpu *c);
void f_0898A7EC(Cpu *c);
void f_089A30F0(Cpu *c);
void f_089A31A0(Cpu *c);
void f_089A3234(Cpu *c);
void f_089A32D8(Cpu *c);
void f_089A3358(Cpu *c);
void f_089A33D8(Cpu *c);
void f_089A3464(Cpu *c);
void f_089A34FC(Cpu *c);
void f_089A3588(Cpu *c);
void f_089A3614(Cpu *c);
void f_089A5E18(Cpu *c);
void f_089A5EA0(Cpu *c);
void f_089A5F54(Cpu *c);
void f_089A60A4(Cpu *c);
void f_089A6138(Cpu *c);
void f_089A61C4(Cpu *c);
void f_089A624C(Cpu *c);
void f_089A62E0(Cpu *c);
void f_089A6374(Cpu *c);

/* One step: `check` (fighter, fighter + off, code), where NONE leaves that argument as it was, and
   the move's `start` (fighter) when it passes. */
typedef struct {
    void (*check)(Cpu *);
    uint32_t off, code, back_check;
    void (*start)(Cpu *);
    uint32_t back_start;
} Check_inputs317;

/* (fighter): the steps in order; a start that returns nonzero ends them. The last start's answer
   is not looked at. A 0x20 frame keeping s0. */
static void run_checks_inputs317(Cpu *c, const Check_inputs317 *t, int n) {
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

SFA_FUNC(0890618C, move_inputs_0618c) {
    static const Check_inputs317 t[8] = {
        { f_0886A1E4, NONE, NONE, 0x089061A0u, f_08906770, 0x089061B0u },
        { f_08867708, 0x370, 0x17, 0x089061C8u, f_08906580, 0x089061D8u },
        { f_08867708, 0x368, 0x18, 0x089061F0u, f_089064E0, 0x08906200u },
        { f_08867708, 0x358, 0x6, 0x08906218u, f_08906350, 0x08906228u },
        { f_08867708, 0x350, 0x8, 0x08906240u, f_089063D0, 0x08906250u },
        { f_08867708, 0x360, 0x14, 0x08906268u, f_0890645C, 0x08906278u },
        { f_0886A264, NONE, NONE, 0x08906288u, f_08906694, 0x08906298u },
        { f_0886A2D8, NONE, NONE, 0x089062A8u, f_089062C8, 0x089062B8u },
    };
    run_checks_inputs317(c, t, 8);
}

SFA_FUNC(089A5CBC, move_inputs_a5cbc) {
    static const Check_inputs317 t[9] = {
        { f_0886A1E4, NONE, NONE, 0x089A5CD0u, f_089A5EA0, 0x089A5CE0u },
        { f_08867708, 0x378, 0x17, 0x089A5CF8u, f_089A62E0, 0x089A5D08u },
        { f_08868A34, 0x370, 0x27, 0x089A5D20u, f_089A624C, 0x089A5D30u },
        { f_08868A34, 0x368, 0x26, 0x089A5D48u, f_089A61C4, 0x089A5D58u },
        { f_08867708, 0x350, 0x5, 0x089A5D70u, f_089A5E18, 0x089A5D80u },
        { f_08869C88, NONE, NONE, 0x089A5D90u, f_089A6138, 0x089A5DA0u },
        { f_08867708, 0x360, 0x7, 0x089A5DB8u, f_089A60A4, 0x089A5DC8u },
        { f_0886A264, NONE, NONE, 0x089A5DD8u, f_089A5F54, 0x089A5DE8u },
        { f_0886A2D8, NONE, NONE, 0x089A5DF8u, f_089A6374, 0x089A5E08u },
    };
    run_checks_inputs317(c, t, 9);
}

SFA_FUNC(089A2F64, move_inputs_a2f64) {
    static const Check_inputs317 t[10] = {
        { f_0886A1E4, NONE, NONE, 0x089A2F78u, f_089A30F0, 0x089A2F88u },
        { f_08869008, 0x350, 0x34, 0x089A2FA0u, f_089A3588, 0x089A2FB0u },
        { f_08869008, 0x358, 0x35, 0x089A2FC8u, f_089A34FC, 0x089A2FD8u },
        { f_08869008, 0x360, 0x32, 0x089A2FF0u, f_089A3464, 0x089A3000u },
        { f_08869008, 0x368, 0x2C, 0x089A3018u, f_089A3234, 0x089A3028u },
        { f_08869008, 0x370, 0x2D, 0x089A3040u, f_089A32D8, 0x089A3050u },
        { f_08869008, 0x378, 0x2A, 0x089A3068u, f_089A3358, 0x089A3078u },
        { f_08869008, 0x380, 0x2B, 0x089A3090u, f_089A33D8, 0x089A30A0u },
        { f_0886A264, NONE, NONE, 0x089A30B0u, f_089A3614, 0x089A30C0u },
        { f_0886A2D8, NONE, NONE, 0x089A30D0u, f_089A31A0, 0x089A30E0u },
    };
    run_checks_inputs317(c, t, 10);
}

SFA_FUNC(08901930, move_inputs_01930) {
    static const Check_inputs317 t[12] = {
        { f_0886A1E4, NONE, NONE, 0x08901944u, f_08902260, 0x08901954u },
        { f_08867708, 0x390, 0x1C, 0x0890196Cu, f_08901FBC, 0x0890197Cu },
        { f_08869008, 0x388, 0x35, 0x08901994u, f_08901F30, 0x089019A4u },
        { f_08869008, 0x380, 0x32, 0x089019BCu, f_08901EB0, 0x089019CCu },
        { f_08869008, 0x360, 0x2C, 0x089019E4u, f_08901CC4, 0x089019F4u },
        { f_08869008, 0x378, 0x2D, 0x08901A0Cu, f_08901BFC, 0x08901A1Cu },
        { f_08869008, 0x368, 0x2B, 0x08901A34u, f_08901DF4, 0x08901A44u },
        { f_08867708, 0x358, 0xD, 0x08901A5Cu, f_08901D44, 0x08901A6Cu },
        { f_08867708, 0x370, 0x14, 0x08901A84u, f_08901B7C, 0x08901A94u },
        { f_088699FC, 0x350, 0x3F, 0x08901AACu, f_08901B0C, 0x08901ABCu },
        { f_0886A264, NONE, NONE, 0x08901ACCu, f_089020E8, 0x08901ADCu },
        { f_0886A2D8, NONE, NONE, 0x08901AECu, f_0890203C, 0x08901AFCu },
    };
    run_checks_inputs317(c, t, 12);
}

SFA_FUNC(08909644, move_inputs_09644) {
    static const Check_inputs317 t[12] = {
        { f_0886A1E4, NONE, NONE, 0x08909658u, f_08909DD4, 0x08909668u },
        { f_08868A34, 0x360, 0x27, 0x08909680u, f_08909998, 0x08909690u },
        { f_08867708, 0x368, 0x1C, 0x089096A8u, f_08909888, 0x089096B8u },
        { f_08868A34, 0x350, 0x26, 0x089096D0u, f_08909820, 0x089096E0u },
        { f_08868A34, 0x370, 0x28, 0x089096F8u, f_08909B68, 0x08909708u },
        { f_08867708, 0x358, 0x1, 0x08909720u, f_08909924, 0x08909730u },
        { f_08867708, 0x380, 0x6, 0x08909748u, f_08909EB0, 0x08909758u },
        { f_08867708, 0x388, 0xB, 0x08909770u, f_08909C50, 0x08909780u },
        { f_08867708, 0x378, 0xB, 0x08909798u, f_08909BDC, 0x089097A8u },
        { f_08867708, 0x390, 0x8, 0x089097C0u, f_08909CBC, 0x089097D0u },
        { f_0886A264, NONE, NONE, 0x089097E0u, f_08909A20, 0x089097F0u },
        { f_0886A2D8, NONE, NONE, 0x08909800u, f_08909D28, 0x08909810u },
    };
    run_checks_inputs317(c, t, 12);
}

SFA_FUNC(0895C320, move_inputs_5c320) {
    static const Check_inputs317 t[12] = {
        { f_0886A1E4, NONE, NONE, 0x0895C334u, f_0895C594, 0x0895C344u },
        { f_08869008, 0x350, 0x35, 0x0895C35Cu, f_0895CB48, 0x0895C36Cu },
        { f_08867708, 0x358, 0x1B, 0x0895C384u, f_0895CAA8, 0x0895C394u },
        { f_08867708, 0x360, 0x18, 0x0895C3ACu, f_0895CA08, 0x0895C3BCu },
        { f_08867708, 0x368, 0x3, 0x0895C3D4u, f_0895C940, 0x0895C3E4u },
        { f_08867708, 0x370, 0x6, 0x0895C3FCu, f_0895C654, 0x0895C40Cu },
        { f_08867708, 0x378, 0x2, 0x0895C424u, f_0895C7A8, 0x0895C434u },
        { f_08867708, 0x380, 0xE, 0x0895C44Cu, f_0895C8BC, 0x0895C45Cu },
        { f_08867708, 0x388, 0x13, 0x0895C474u, f_0895C82C, 0x0895C484u },
        { f_08867708, 0x390, 0x4, 0x0895C49Cu, f_0895C6D8, 0x0895C4ACu },
        { f_0886A264, NONE, NONE, 0x0895C4BCu, f_0895CBD4, 0x0895C4CCu },
        { f_0886A2D8, NONE, NONE, 0x0895C4DCu, f_0895C4FC, 0x0895C4ECu },
    };
    run_checks_inputs317(c, t, 12);
}

SFA_FUNC(0892A398, move_inputs_2a398) {
    static const Check_inputs317 t[13] = {
        { f_0886A1E4, NONE, NONE, 0x0892A3ACu, f_0892A7BC, 0x0892A3BCu },
        { f_08867708, 0x368, 0x1C, 0x0892A3D4u, f_0892A9D4, 0x0892A3E4u },
        { f_08867708, 0x370, 0x18, 0x0892A3FCu, f_0892AA80, 0x0892A40Cu },
        { f_08867708, 0x378, 0x1B, 0x0892A424u, f_0892A934, 0x0892A434u },
        { f_08867708, 0x358, 0x5, 0x0892A44Cu, f_0892AD04, 0x0892A45Cu },
        { f_08867708, 0x350, 0x1, 0x0892A474u, f_0892AC60, 0x0892A484u },
        { f_08867708, 0x360, 0x4, 0x0892A49Cu, f_0892AD84, 0x0892A4ACu },
        { f_0886A264, NONE, NONE, 0x0892A4BCu, f_0892AB8C, 0x0892A4CCu },
        { f_08868640, 0x398, 0x25, 0x0892A4E4u, f_0892A634, 0x0892A4F4u },
        { f_08868640, 0x390, 0x24, 0x0892A50Cu, f_0892A59C, 0x0892A51Cu },
        { f_08868640, 0x380, 0x22, 0x0892A534u, f_0892A6D8, 0x0892A544u },
        { f_08868640, 0x388, 0x23, 0x0892A55Cu, f_0892A748, 0x0892A56Cu },
        { f_0886A2D8, NONE, NONE, 0x0892A57Cu, f_0892A878, 0x0892A58Cu },
    };
    run_checks_inputs317(c, t, 13);
}

SFA_FUNC(08989E3C, move_inputs_89e3c) {
    static const Check_inputs317 t[13] = {
        { f_0886A1E4, NONE, NONE, 0x08989E50u, f_0898A5EC, 0x08989E60u },
        { f_08867708, 0x380, 0x1C, 0x08989E78u, f_0898A164, 0x08989E88u },
        { f_08867708, 0x390, 0x18, 0x08989EA0u, f_0898A0D0, 0x08989EB0u },
        { f_08867708, 0x368, 0x5, 0x08989EC8u, f_0898A3CC, 0x08989ED8u },
        { f_08868A34, 0x398, 0x28, 0x08989EF0u, f_0898A568, 0x08989F00u },
        { f_08867708, 0x360, 0x10, 0x08989F18u, f_0898A454, 0x08989F28u },
        { f_08867708, 0x350, 0x1, 0x08989F40u, f_0898A4DC, 0x08989F50u },
        { f_08867708, 0x358, 0x6, 0x08989F68u, f_0898A344, 0x08989F78u },
        { f_08867708, 0x388, 0x7, 0x08989F90u, f_0898A040, 0x08989FA0u },
        { f_08867708, 0x370, 0x3, 0x08989FB8u, f_0898A1F8, 0x08989FC8u },
        { f_08867708, 0x378, 0x4, 0x08989FE0u, f_0898A284, 0x08989FF0u },
        { f_0886A264, NONE, NONE, 0x0898A000u, f_0898A69C, 0x0898A010u },
        { f_0886A2D8, NONE, NONE, 0x0898A020u, f_0898A7EC, 0x0898A030u },
    };
    run_checks_inputs317(c, t, 13);
}

SFA_FUNC(088F71B0, move_inputs_f71b0) {
    static const Check_inputs317 t[15] = {
        { f_0886A1E4, NONE, NONE, 0x088F71C4u, f_088F7404, 0x088F71D4u },
        { f_08868488, 0x398, 0x21, 0x088F71ECu, f_088F7684, 0x088F71FCu },
        { f_08867708, 0x388, 0x1C, 0x088F7214u, f_088F77C4, 0x088F7224u },
        { f_08867708, 0x368, 0x1E, 0x088F723Cu, f_088F7B94, 0x088F724Cu },
        { f_08867708, 0x370, 0x17, 0x088F7264u, f_088F79C0, 0x088F7274u },
        { f_08867708, 0x378, 0x15, 0x088F728Cu, f_088F7950, 0x088F729Cu },
        { f_08867708, 0x380, 0x16, 0x088F72B4u, f_088F7878, 0x088F72C4u },
        { f_08867708, 0x358, 0x5, 0x088F72DCu, f_088F7DC4, 0x088F72ECu },
        { f_08867708, 0x3A8, 0xF, 0x088F7304u, f_088F74B8, 0x088F7314u },
        { f_08867708, 0x390, 0x13, 0x088F732Cu, f_088F7710, 0x088F733Cu },
        { f_08867708, 0x350, 0x1, 0x088F7354u, f_088F7CD0, 0x088F7364u },
        { f_08867708, 0x360, 0x4, 0x088F737Cu, f_088F7C30, 0x088F738Cu },
        { f_08867708, 0x3A0, 0x3, 0x088F73A4u, f_088F7530, 0x088F73B4u },
        { f_0886A264, NONE, NONE, 0x088F73C4u, f_088F7A54, 0x088F73D4u },
        { f_0886A2D8, NONE, NONE, 0x088F73E4u, f_088F75E0, 0x088F73F4u },
    };
    run_checks_inputs317(c, t, 15);
}



void f_08861674(Cpu *c);
void f_088F0C48(Cpu *c);

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in_moves148(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves148(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): on a frame with +1 set and no +123 the +82 count goes up and +260 takes 0x08A43BA0's entry;
   then it slides (0x088F0C48). */
SFA_FUNC(088F0BEC, move_count_slide) {
    gaddr o = ARG(0);
    uint32_t ra;
    gaddr fr = *W(o + 296);
    frame_in_moves148(c, &ra);
    if (*B(fr + 1) != 0 && S8(o + 123) == 0) {
        *H(o + 82) = (uint16_t)(S16(o + 82) + 1);
        *B(o + 260) = (uint8_t)S8(0x08A43BA0u + (uint32_t)S16(o + 82));
    }
    c->r[31] = 0x088F0C3Cu; f_088F0C48(c);
    frame_out_moves148(c, ra);
}

/* (fighter): move 2k or 2k + 1 (k its +194) by its +508 against the threshold at 0x08A5AD18. */
SFA_FUNC(0890EFE0, move_by_508) {
    gaddr o = ARG(0);
    uint32_t ra;
    int32_t k = S8(o + 194);
    uint32_t thr = *H(0x08A5AD18u + 2 * (uint32_t)k);
    frame_in_moves148(c, &ra);
    uint32_t n = (uint32_t)k << 1;
    if (S16(o + 508) < (int32_t)thr) call2(c, o, n & 0xFFFF, f_08861674, 0x0890F018u);
    else call2(c, o, (n + 1) & 0xFFFF, f_08861674, 0x0890F030u);
    frame_out_moves148(c, ra);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08993064(Cpu *c);
void f_08999370(Cpu *c);
void f_089CB650(Cpu *c);

static void bump(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_moves154(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves154(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves154(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves154(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): `check`; above the floor ticked; else +7 steps on at the floor, +73 / +235 / +262 cleared and
   move 0xC. */
static void land_c(Cpu *c, void (*check)(Cpu *), uint32_t b0, uint32_t b1, uint32_t b2) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves154(c, o, sv);
    call1_moves154(c, o, check, b0);
    int32_t floor = S16(o + 132);
    if (floor < S16(o + 22)) call1_moves154(c, o, f_08861848, b1);
    else {
        uint32_t st = *B(o + 7);
        *B(o + 7) = (uint8_t)(st + 1);
        *W(o + 20) = (uint32_t)floor << 16;
        *B(o + 73) = 0; *B(o + 235) = 0; *B(o + 262) = 0;
        call2_moves154(c, o, 0xC, f_088616EC, b2);
    }
    leave_moves154(c, sv);
}

SFA_FUNC(0898F8A8, move_land_c) { land_c(c, f_08993064, 0x0898F8BCu, 0x0898F8D8u, 0x0898F908u); }

SFA_FUNC(08995000, move_land_c_b) { land_c(c, f_08999370, 0x08995014u, 0x08995030u, 0x08995060u); }

/* (fighter): ticked; frame byte +76 steps it that far forward; without a frame flag +7 steps on, +73 = 1. */
SFA_FUNC(08990968, move_tick_step_76) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves154(c, o, sv);
    call1_moves154(c, o, f_08861848, 0x0899097Cu);
    int32_t d = S8(o + 76);
    if (d != 0) {
        int32_t x = S16(o + 18);
        *H(o + 18) = (uint16_t)(*B(o + 11) != 0 ? x + d : x - d);
    }
    if (S8(o + 77) == 0) { bump(o + 7); *B(o + 73) = 1; }
    leave_moves154(c, sv);
}

/* (fighter): ticked; unless the frame flag is negative +237 cleared, +7 steps on and +573 from 0x08A967F8
   by its +194 (with +81: by 0x0886E294). */
SFA_FUNC(0899146C, move_tick_573_j) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves154(c, o, sv);
    call1_moves154(c, o, f_08861848, 0x08991480u);
    if ((S8(o + 77) & 0x80) == 0) {
        uint32_t st = *B(o + 7);
        *B(o + 237) = 0; *B(o + 7) = (uint8_t)(st + 1);
        call1_moves154(c, o, f_0886E294, 0x089914A8u);
        uint32_t i = S8(o + 81) == 0 ? (uint32_t)S8(o + 194) : c->r[2];
        *B(o + 573) = *B(0x08A967F8u + i);
    }
    leave_moves154(c, sv);
}

/* (fighter): +543 = 2; ticked; unless the frame flag is negative +237 cleared, +7 steps on and +573 from
   0x08AA3D28 by its +194 (entry 3 with +81). */
SFA_FUNC(089B2300, move_tick_573_l) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves154(c, o, sv);
    *B(o + 543) = 2;
    call1_moves154(c, o, f_08861848, 0x089B2320u);
    if (S8(o + 77) >= 0) {
        uint32_t st = *B(o + 7);
        *B(o + 237) = 0; *B(o + 7) = (uint8_t)(st + 1);
        uint32_t i = S8(o + 81) == 0 ? (uint32_t)S8(o + 194) : 3;
        *B(o + 573) = (uint8_t)S8(0x08AA3D28u + i);
    }
    leave_moves154(c, sv);
}

/* (character): the part ticked; a frame flag steps +7 on, clears +82, counts 0x089CB650 (2)'s byte and
   +536, and +828 = 12. */
SFA_FUNC(089C8E34, part_tick_flag_b650) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves154(c, o, sv);
    call1_moves154(c, o, f_088D3EC0, 0x089C8E48u);
    if (S8(o + 77) != 0) {
        uint32_t st = *B(o + 7);
        *H(o + 82) = 0; *B(o + 7) = (uint8_t)(st + 1); *B(o + 77) = 0;
        call2_moves154(c, o, 2, f_089CB650, 0x089C8E74u);
        gaddr r = c->r[2];
        *B(r) = (uint8_t)(*B(r) + 1);
        uint32_t n = *B(o + 536);
        *W(o + 828) = 0xC;
        *B(o + 536) = (uint8_t)(n + 1);
    }
    leave_moves154(c, sv);
}



void f_08861848(Cpu *c);
void f_08862004(Cpu *c);

static void bump_moves155(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_moves155(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in_moves155(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves155(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_moves155(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves155(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static gaddr by_strength(gaddr tab, gaddr o, uint32_t size) { return tab + (uint32_t)S8(o + 194) * size; }

/* (fighter): without a frame flag +7 steps on, +73 = 1 and the four speeds by strength (16 bytes each;
   order x, y, x brake, y fall unless `xy_swapped`); ticked. */
static void tick_77_speeds(Cpu *c, gaddr tab, int xy_swapped, uint32_t back) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in_moves155(c, &ra);
    if (S8(o + 77) == 0) {
        bump_moves155(o + 7);
        gaddr e = by_strength(tab, o, 16);
        *B(o + 73) = 1;
        if (!xy_swapped) {
            *W(o + 96) = *W(e); *W(o + 100) = *W(e + 4); *W(o + 104) = *W(e + 8); *W(o + 108) = *W(e + 12);
        } else {
            *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4); *W(o + 100) = *W(e + 8); *W(o + 108) = *W(e + 12);
        }
    }
    call1_moves155(c, o, f_08861848, back);
    frame_out_moves155(c, ra);
}

/* (fighter): ticked; a frame flag starts a jump: +7 on, x 3.5, y by strength (0x08A6DB60), fall -0.375. */
SFA_FUNC(089310F4, move_tick_flag_jump3) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves155(c, o, sv);
    call1_moves155(c, o, f_08861848, 0x08931108u);
    if (S8(o + 77) != 0) {
        uint32_t st = *B(o + 7);
        *B(o + 77) = 0; *B(o + 7) = (uint8_t)(st + 1);
        *W(o + 96) = 0x38000; *W(o + 104) = 0; *W(o + 108) = 0xFFFFA000u;
        *W(o + 100) = *W(by_strength(0x08A6DB60u, o, 4));
    }
    leave_moves155(c, sv);
}

SFA_FUNC(0895D930, move_tick_77_speeds_a) { tick_77_speeds(c, 0x08A85A70u, 0, 0x0895D998u); }

/* (fighter): 0x08862004; on landing +7 steps on at the floor, +73 / +76 / +77 cleared (step 4 for
   strength 0); ticked without frame byte +76. */
SFA_FUNC(089A3CC8, move_rise_land_76) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves155(c, o, sv);
    call1_moves155(c, o, f_08862004, 0x089A3CDCu);
    if (c->r[2] != 0) {
        int32_t y = S16(o + 132);
        bump_moves155(o + 7);
        *W(o + 20) = (uint32_t)y << 16;
        *B(o + 73) = 0; *B(o + 76) = 0;
        int32_t k = S8(o + 194);
        *B(o + 77) = 0;
        if (k == 0) *B(o + 7) = 4;
    }
    if (S8(o + 76) == 0) call1_moves155(c, o, f_08861848, 0x089A3D2Cu);
    leave_moves155(c, sv);
}



void f_08861848(Cpu *c);
void f_089120F0(Cpu *c);

static void call1_moves161(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves161(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves161(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static gaddr by_strength_moves161(gaddr tab, gaddr o, uint32_t size) { return tab + (uint32_t)S8(o + 194) * size; }

/* (fighter): ticked, 0x089120F0; without a frame flag +7 steps on, it turns round and takes the x speeds
   by strength (0x08A5AEC0). */
SFA_FUNC(0891200C, move_tick_turn_speed2) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves161(c, o, sv);
    call1_moves161(c, o, f_08861848, 0x08912020u);
    call1_moves161(c, o, f_089120F0, 0x08912028u);
    if (S8(o + 77) == 0) {
        uint32_t st = *B(o + 7), f = *B(o + 11);
        gaddr e = by_strength_moves161(0x08A5AEC0u, o, 8);
        *B(o + 7) = (uint8_t)(st + 1);
        *B(o + 11) = (uint8_t)(f ^ 1);
        *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4);
    }
    leave_moves161(c, sv);
}



void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_08876A0C(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0890EFE0(Cpu *c);

static void call1_moves168(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves168(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in_moves168(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves168(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_moves168(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves168(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended_moves168(gaddr o) { return S8(o + 75) < 0; }

/* (character): ended_moves168: standing for stance 2 (+236), else crouching; not ended_moves168 the part ticks. */
SFA_FUNC(089C7D4C, part_end_by_stance) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in_moves168(c, &ra);
    if (ended_moves168(o)) {
        if (S8(o + 236) == 2) call1_moves168(c, o, f_0886469C, 0x089C7D78u);
        else call1_moves168(c, o, f_08864740, 0x089C7D8Cu);
    } else call1_moves168(c, o, f_088D3EC0, 0x089C7DA0u);
    frame_out_moves168(c, ra);
}

/* (fighter): locked (+373) or not choice 1 (+386): 0x0890EFE0; else move 2k (with +290 bit 0) or 2k + 1. */
SFA_FUNC(0890EF5C, move_pick_lock) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in_moves168(c, &ra);
    if (S8(o + 373) != 0) call1_moves168(c, o, f_0890EFE0, 0x0890EF78u);
    else if (S8(o + 386) != 1) call1_moves168(c, o, f_0890EFE0, 0x0890EF98u);
    else {
        uint32_t n = (uint32_t)S8(o + 194) << 1;
        if (*H(o + 290) & 1) call2_moves168(c, o, n & 0xFFFF, f_08861674, 0x0890EFD4u);
        else call2_moves168(c, o, (n + 1) & 0xFFFF, f_08861674, 0x0890EFC0u);
    }
    frame_out_moves168(c, ra);
}

/* (fighter): when 0x08876A0C says so, back to step 0 (stronger versions also step 23 forward / 24
   back by the facing); ticked. */
SFA_FUNC(0890F03C, move_check_reset) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves168(c, o, sv);
    call1_moves168(c, o, f_08876A0C, 0x0890F050u);
    if (c->r[2] == 0) call1_moves168(c, o, f_08861848, 0x0890F060u);
    else if (S8(o + 194) == 0) { *B(o + 7) = 0; call1_moves168(c, o, f_08861848, 0x0890F07Cu); }
    else {
        int32_t x = S16(o + 18);
        *H(o + 18) = (uint16_t)(*B(o + 11) != 0 ? x + 0x17 : x + 0xFFE8);
        *B(o + 7) = 0;
        call1_moves168(c, o, f_08861848, 0x0890F0B0u);
    }
    leave_moves168(c, sv);
}



void f_08861848(Cpu *c);
void f_0887C408(Cpu *c);
void f_08881F70(Cpu *c);

static void bump_moves171(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_moves171(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves171(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves171(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): a frame flag starts a dash: +7 on, +73 = 1, +82 = 7, x speeds by strength (`tab`), cue
   0x213 from its side; ticked. */
static void flag_dash_cue(Cpu *c, gaddr tab, uint32_t b_cue, uint32_t b_tick) {
    gaddr o = ARG(0); uint32_t sv[2];
    int32_t k = S8(o + 77);
    enter_moves171(c, o, sv);
    if (k != 0) {
        uint32_t st = *B(o + 7);
        int32_t s = S8(o + 194);
        *B(o + 7) = (uint8_t)(st + 1);
        *B(o + 73) = 1; *H(o + 82) = 7;
        gaddr e = tab + ((uint32_t)s << 3);
        int32_t side = S8(o + 337);
        *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4);
        ARG(0) = o; ARG(1) = (uint32_t)side; ARG(2) = 0x213; c->r[31] = b_cue; f_0887C408(c);
    }
    call1_moves171(c, o, f_08861848, b_tick);
    leave_moves171(c, sv);
}

SFA_FUNC(0898F6F4, move_flag_dash_cue) { flag_dash_cue(c, 0x08A96624u, 0x0898F764u, 0x0898F76Cu); }

SFA_FUNC(08994E4C, move_flag_dash_cue_b) { flag_dash_cue(c, 0x08A98720u, 0x08994EBCu, 0x08994EC4u); }

/* (fighter): slides (+16 by +96, +96 by +104) while the +82 timer runs (past it +7 steps on); unless the
   game's +59 bits 0 - 1 are set, 0x08881F70; ticked. */
SFA_FUNC(089A2DE4, move_slide_timer) {
    gaddr o = ARG(0); uint32_t sv[2];
    uint32_t v = *W(o + 96);
    *W(o + 16) = *W(o + 16) + v;
    int32_t h = S16(o + 82);
    *W(o + 96) = v + *W(o + 104);
    uint32_t t = (uint32_t)h - 1;
    *H(o + 82) = (uint16_t)t;
    enter_moves171(c, o, sv);
    if ((int16_t)t < 0) bump_moves171(o + 7);
    if ((S8(GAME + 59) & 3) == 0) call1_moves171(c, o, f_08881F70, 0x089A2E54u);
    call1_moves171(c, o, f_08861848, 0x089A2E5Cu);
    leave_moves171(c, sv);
}



void f_08861848(Cpu *c);

static void call1_moves172(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves172(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves172(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): ticked; a frame flag starts a jump: +7 on, +73 = 1, +123 / +82 / +104 cleared, fall -0.375,
   x and y by strength (0x08A6DBFC). */
SFA_FUNC(08931BEC, move_tick_flag_jump6) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves172(c, o, sv);
    call1_moves172(c, o, f_08861848, 0x08931C00u);
    if (S8(o + 77) != 0) {
        uint32_t st = *B(o + 7);
        *B(o + 77) = 0; *B(o + 7) = (uint8_t)(st + 1);
        *B(o + 73) = 1; *W(o + 104) = 0; *B(o + 123) = 0;
        int32_t k = S8(o + 194);
        *H(o + 82) = 0;
        gaddr e = 0x08A6DBFCu + ((uint32_t)k << 3);
        *W(o + 108) = 0xFFFFA000u;
        *W(o + 96) = *W(e); *W(o + 100) = *W(e + 4);
    }
    leave_moves172(c, sv);
}


void f_0886469C(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_088D3B18(Cpu *c);
void f_088D3EC0(Cpu *c);

static void call1_moves173(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves173(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves173(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (character): the part ticked; at end byte 1 it is reset (0x088D3B18 (0)) with +82 = 8; ended: standing;
   else the +82 timer runs down (clearing +262 as it runs out) and 0x0886DB2C. */
SFA_FUNC(089C1BA8, part_reset_timer) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves173(c, o, sv);
    call1_moves173(c, o, f_088D3EC0, 0x089C1BBCu);
    if (S8(o + 75) == 1) {
        *B(o + 75) = 0;
        ARG(0) = 0; c->r[31] = 0x089C1BD8u; f_088D3B18(c);
        *H(o + 82) = 8;
    }
    if (S8(o + 75) < 0) call1_moves173(c, o, f_0886469C, 0x089C1BF4u);
    else {
        int32_t t = S16(o + 82);
        if (t > 0) {
            *H(o + 82) = (uint16_t)(t - 1);
            if ((int16_t)(t - 1) == 0) *B(o + 262) = 0;
        }
        call1_moves173(c, o, f_0886DB2C, 0x089C1C24u);
    }
    leave_moves173(c, sv);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0898F9DC(Cpu *c);
void f_08993090(Cpu *c);
void f_089930D8(Cpu *c);
void f_08995134(Cpu *c);
void f_0899939C(Cpu *c);
void f_089993E4(Cpu *c);

static void call1_moves176(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves176(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves176(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves176(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): with +123 `alt`; else `stop` gives x speeds cleared, `go` steps +7 on with a creep (x 0.5)
   into move 6 + strength; ticked. */
static void stop_or_go(Cpu *c, void (*alt)(Cpu *), void (*stop)(Cpu *), void (*go)(Cpu *), const uint32_t b[5]) {
    gaddr o = ARG(0); uint32_t sv[2];
    int32_t f = S8(o + 123);
    enter_moves176(c, o, sv);
    if (f != 0) call1_moves176(c, o, alt, b[0]);
    else {
        call1_moves176(c, o, stop, b[1]);
        if (c->r[2] != 0) { *W(o + 96) = 0; *W(o + 104) = 0; }
        call1_moves176(c, o, go, b[2]);
        if (c->r[2] != 0) {
            uint32_t st = *B(o + 7);
            int32_t k = S8(o + 194);
            *B(o + 7) = (uint8_t)(st + 1);
            *W(o + 96) = 0x8000; *W(o + 104) = 0;
            call2_moves176(c, o, (uint32_t)(k + 6) & 0xFFFF, f_088616EC, b[3]);
        }
        call1_moves176(c, o, f_08861848, b[4]);
    }
    leave_moves176(c, sv);
}

SFA_FUNC(0898F814, move_stop_or_go) {
    static const uint32_t b[5] = { 0x0898F834u, 0x0898F844u, 0x0898F85Cu, 0x0898F890u, 0x0898F898u };
    stop_or_go(c, f_0898F9DC, f_08993090, f_089930D8, b);
}

SFA_FUNC(08994F6C, move_stop_or_go_b) {
    static const uint32_t b[5] = { 0x08994F8Cu, 0x08994F9Cu, 0x08994FB4u, 0x08994FE8u, 0x08994FF0u };
    stop_or_go(c, f_08995134, f_0899939C, f_089993E4, b);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_0898F9DC(Cpu *c);
void f_08993090(Cpu *c);
void f_08995134(Cpu *c);
void f_0899939C(Cpu *c);

static void call1_moves177(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves177(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves177(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves177(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): with +123 `alt`; else `check`, and the +82 timer runs down: out, +7 steps on with the y
   speeds by strength (`tab`: y, fall); ticked. */
static void timed_rise(Cpu *c, void (*alt)(Cpu *), void (*check)(Cpu *), gaddr tab, const uint32_t b[3]) {
    gaddr o = ARG(0); uint32_t sv[2];
    int32_t f = S8(o + 123);
    enter_moves177(c, o, sv);
    if (f != 0) call1_moves177(c, o, alt, b[0]);
    else {
        call1_moves177(c, o, check, b[1]);
        uint32_t t = (uint32_t)S16(o + 82) - 1;
        *H(o + 82) = (uint16_t)t;
        if ((int16_t)t == 0) {
            uint32_t st = *B(o + 7);
            int32_t s = S8(o + 194);
            *B(o + 7) = (uint8_t)(st + 1);
            gaddr e = tab + ((uint32_t)s << 3);
            *W(o + 100) = *W(e); *W(o + 108) = *W(e + 4);
        }
        call1_moves177(c, o, f_08861848, b[2]);
    }
    leave_moves177(c, sv);
}

/* (fighter): ticked; a frame flag (cleared) starts a hop: +7 on, +73 = 1, x 1.5, fall -0.375, y by
   strength (0x08A6DB44); a negative flag moves it by +96. */
SFA_FUNC(08930EA0, move_tick_flag_hop) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves177(c, o, sv);
    call1_moves177(c, o, f_08861848, 0x08930EB4u);
    int32_t k = S8(o + 77);
    if (k > 0) {
        uint32_t st = *B(o + 7);
        *B(o + 77) = 0; *B(o + 7) = (uint8_t)(st + 1); *B(o + 73) = 1;
        *W(o + 104) = 0;
        int32_t s = S8(o + 194);
        *W(o + 108) = 0xFFFFA000u; *W(o + 96) = 0x18000;
        *W(o + 100) = *W(0x08A6DB44u + ((uint32_t)s << 2));
    } else if (k < 0) *W(o + 16) = *W(o + 16) + *W(o + 96);
    leave_moves177(c, sv);
}

/* (fighter): lands (at the floor, +73 / +20 cleared); without the mark (+0x334) it turns around with
   step 6, x -2.0 / +0.125 and move 0x28; with it step 3, cue 0x22 / 0x23 and move 0x27. */
SFA_FUNC(08931D14, move_land_turn_or_cue) {
    gaddr o = ARG(0); uint32_t sv[2];
    *H(o + 22) = (uint16_t)S16(o + 132);
    *B(o + 73) = 0; *H(o + 20) = 0;
    int32_t m = S8(o + 0x334);
    enter_moves177(c, o, sv);
    if (m == 0) {
        *B(o + 7) = 6;
        *B(o + 11) = (uint8_t)(*B(o + 11) ^ 1);
        *W(o + 96) = 0xFFFE0000u; *W(o + 104) = 0x2000;
        call2_moves177(c, o, 0x28, f_088616EC, 0x08931D78u);
    } else {
        *B(o + 7) = 3;
        call1_moves177(c, o, f_0887C614, 0x08931D90u);
        call2_moves177(c, o, 0x27, f_088616EC, 0x08931D9Cu);
    }
    leave_moves177(c, sv);
}

SFA_FUNC(0898F77C, move_timed_rise) {
    static const uint32_t b[3] = { 0x0898F79Cu, 0x0898F7ACu, 0x0898F804u };
    timed_rise(c, f_0898F9DC, f_08993090, 0x08A9663Cu, b);
}

SFA_FUNC(08994ED4, move_timed_rise_b) {
    static const uint32_t b[3] = { 0x08994EF4u, 0x08994F04u, 0x08994F5Cu };
    timed_rise(c, f_08995134, f_0899939C, 0x08A98738u, b);
}


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);

static void call1_moves178(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves178(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in_moves178(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves178(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): frame flag +76 starts a jump: +7 on, +73 / +77 cleared, the four speeds by strength
   (0x08A9D5A0: x, x brake toward the facing, y, fall); ticked. */
SFA_FUNC(089A3D3C, move_flag76_jump) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in_moves178(c, &ra);
    if (S8(o + 76) != 0) {
        uint32_t st = *B(o + 7);
        int32_t s = S8(o + 194);
        *B(o + 7) = (uint8_t)(st + 1);
        *B(o + 73) = 0; *B(o + 77) = 0;
        gaddr e = 0x08A9D5A0u + ((uint32_t)s << 4);
        if (*B(o + 11) == 0) { *W(o + 96) = 0u - *W(e); *W(o + 104) = 0u - *W(e + 4); }
        else { *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4); }
        *W(o + 100) = *W(e + 8); *W(o + 108) = *W(e + 12);
    }
    call1_moves178(c, o, f_08861848, 0x089A3DC8u);
    frame_out_moves178(c, ra);
}

/* (fighter): flies (+16 by +96, +20 by +100 by +108); once falling step 2, the charge (+0x338) set to 2 x
   strength (at least 1) and move 0xE + strength; else ticked. */
SFA_FUNC(088F8678, move_rise_charge_e) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in_moves178(c, &ra);
    *W(o + 16) = *W(o + 16) + *W(o + 96);
    uint32_t vy = *W(o + 100);
    *W(o + 20) = *W(o + 20) + vy;
    uint32_t nv = vy + *W(o + 108);
    *W(o + 100) = nv;
    if ((int32_t)nv < 0) {
        int32_t s = S8(o + 194);
        *B(o + 7) = 2;
        gaddr ch = o + 0x338;
        *B(ch) = (uint8_t)(s << 1);
        if ((int8_t)(s << 1) == 0) *B(ch) = (uint8_t)(S8(ch) + 1);
        call2_moves178(c, o, (uint32_t)(S8(o + 194) + 0xE) & 0xFFFF, f_088616EC, 0x088F86F4u);
    } else call1_moves178(c, o, f_08861848, 0x088F8708u);
    frame_out_moves178(c, ra);
}



void f_0886DDCC(Cpu *c);

static void call1_moves195(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves195(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves195(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* The step `tab` [index] with ARG0 = o (ARG1 holds the step's address, as the original leaves it). */
static void table_step(Cpu *c, gaddr o, gaddr tab, uint32_t index, uint32_t back) {
    uint32_t fn = *W(tab + (index << 2));
    ARG(0) = o; ARG(1) = fn;
    c->r[31] = back; rt_call_indirect(c, fn);
}

/* (fighter): as throw_step, the air throw (+192 = 2) using its own table. */
static void throw_step_air(Cpu *c, gaddr tab, gaddr air, const uint32_t b[3]) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves195(c, o, sv);
    uint32_t i = *B(o + 7);
    if (S8(o + 192) == 2) table_step(c, o, air, i, b[1]);
    else table_step(c, o, tab, i, b[0]);
    call1_moves195(c, o, f_0886DDCC, b[2]);
    leave_moves195(c, sv);
}

SFA_FUNC(0890C67C, throw_step_air_b) {
    static const uint32_t b[3] = { 0x0890C6B8u, 0x0890C6D8u, 0x0890C6E0u };
    throw_step_air(c, 0x08A58450u, 0x08A58460u, b);
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1_moves221(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves221(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves221(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves221(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static uint32_t by_str(gaddr o, uint32_t base) { return (uint32_t)(S8(o + 194) + (int32_t)base) & 0xFFFF; }

static void step_on(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* (fighter): +7 on, +235 = 1, facing the opponent, 0x08863114, the meter by strength and move 0xC +
   strength (+3 with +193) of its list. */
static void special_face_list(Cpu *c, const uint32_t b[3]) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves221(c, o, sv);
    step_on(o);
    int32_t face = S8(o + 697);
    *B(o + 235) = 1; *B(o + 11) = (uint8_t)face;
    call1_moves221(c, o, f_08863114, b[0]);
    call2_moves221(c, o, (uint32_t)(int32_t)S8(o + 194), f_0886CA2C, b[1]);
    uint32_t n = by_str(o, 0xC);
    if (S8(o + 193) != 0) n = (n + 3) & 0xFFFF;
    call2_moves221(c, o, n, f_08861674, b[2]);
    leave_moves221(c, sv);
}

SFA_FUNC(08967024, special_face_list_b) {
    static const uint32_t b[3] = { 0x08967058u, 0x08967064u, 0x0896708Cu };
    special_face_list(c, b);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1_moves229(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves229(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves229(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves229(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): step 3, +192 = 2, +235 = 1, 0x08863A50, the meter by strength, move 0x12 (0x18 with a
   guard) + 3 with +193, + strength, of its list; with no choice made and +193 then state 1 / 0 / 5 / 0
   and move 0x24 + strength. */
SFA_FUNC(08905F14, rush_then_air) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves229(c, o, sv);
    *B(o + 7) = 3; *B(o + 192) = 2; *B(o + 235) = 1;
    call1_moves229(c, o, f_08863A50, 0x08905F44u);
    call2_moves229(c, o, (uint32_t)(int32_t)S8(o + 194), f_0886CA2C, 0x08905F50u);
    uint32_t n = S8(o + 78) != 0 ? 0x18 : 0x12;
    if (S8(o + 193) != 0) n = (uint32_t)(int32_t)(int8_t)(n + 3);
    call2_moves229(c, o, (n + (uint32_t)S8(o + 194)) & 0xFFFF, f_08861674, 0x08905F8Cu);
    if (S8(o + 386) < 0 && S8(o + 193) != 0) {
        *B(o + 4) = 1; *B(o + 5) = 0;
        int32_t s = S8(o + 194);
        *B(o + 6) = 5; *B(o + 7) = 0;
        call2_moves229(c, o, (uint32_t)(s + 0x24), f_088616EC, 0x08905FC8u);
    }
    leave_moves229(c, sv);
}


void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887D144(Cpu *c);

static void call1_moves235(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves235(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves235(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void move(Cpu *c, gaddr o, uint32_t n, uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; f_088616EC(c);
}

/* the handler for the current step from `tab` */
static void by_step(Cpu *c, gaddr o, gaddr tab, uint32_t back) {
    uint32_t fn = *W(tab + ((uint32_t)*B(o + 7) << 2));
    ARG(0) = o; ARG(1) = fn; c->r[31] = back; rt_call_indirect(c, fn);
}

/* (fighter): the first time (+196) 0x0887D144, +826 cleared, the gain, 0x088370D8 and move 0x23; after
   that the step's handler from 0x08A5FF94 and 0x0886DDCC (the opponent held in place). */
SFA_FUNC(08915ECC, held_start_23) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves235(c, o, sv);
    if (S8(o + 196) == 0) {
        *B(o + 196) = 1;
        call1_moves235(c, o, f_0887D144, 0x08915EF4u);
        *B(o + 0x334 + 6) = 0;
        call1_moves235(c, o, f_0886D468, 0x08915F04u);
        call1_moves235(c, o, f_088370D8, 0x08915F0Cu);
        move(c, o, 0x23, 0x08915F18u);
    } else {
        by_step(c, o, 0x08A5FF94u, 0x08915F40u);
        call1_moves235(c, o, f_0886DDCC, 0x08915F48u);
    }
    leave_moves235(c, sv);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1_moves240(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves240(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

/* 0x20 frame with s0..s2 at 16..24 and ra at 28 */
static void enter4(Cpu *c, gaddr o, uint32_t sv[4]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[18]; sv[3] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2]; *W(c->r[29] + 28) = sv[3];
    c->r[16] = o;
}

static void leave4(Cpu *c, const uint32_t sv[4]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[18] = sv[2]; c->r[31] = sv[3]; c->r[29] += 0x20;
}

/* (fighter): ticked; once ended with a follow-up asked (+823) and fewer than 2 taken (+824), the next one
   (strength down a step when unlocked, the meter by 1, move 0xF + its entry from 0x08A6DB0A); without,
   +7 on, strength from that entry, +502 = 1 and move strength + 0x12. While it runs a follow-up is asked
   by +760 against the strength's mask from 0x08A6DB04 (locked), or any strength but 0 (unlocked). */
SFA_FUNC(08930690, chained_special) {
    gaddr o = ARG(0); uint32_t sv[4];
    enter4(c, o, sv);
    call1_moves240(c, o, f_08861848, 0x089306ACu);
    gaddr q = o + 0x334;
    c->r[18] = q;
    if (S8(o + 75) < 0) {
        const gaddr tab = 0x08A6DB0Au;
        c->r[17] = tab;
        if (S8(q + 3) != 0) {
            int32_t i = S8(q + 4);
            *B(q + 3) = 0;
            if (i != 2) {
                *B(q + 4) = (uint8_t)(i + 1);
                if (S8(o + 373) != 0) *B(o + 194) = (uint8_t)(S8(o + 194) - 1);
                call2_moves240(c, o, 1, f_0886CA2C, 0x08930704u);
                uint32_t e = *H(tab + (uint32_t)(S8(q + 4) * 2));
                call2_moves240(c, o, (e + 0xF) & 0xFFFF, f_088616EC, 0x08930724u);
                leave4(c, sv); return;
            }
        }
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 194) = (uint8_t)*H(tab + (uint32_t)(S8(q + 4) * 2));
        *B(o + 502) = 1;
        call2_moves240(c, o, (uint32_t)(S8(o + 194) + 0x12) & 0xFFFF, f_088616EC, 0x08930778u);
    } else {
        int32_t s = S8(o + 194);
        if (S8(o + 373) == 0) { if (*H(o + 760) & *H(0x08A6DB04u + (uint32_t)(s + s))) *B(q + 3) = 1; }
        else if (s != 0) *B(q + 3) = 1;
    }
    leave4(c, sv);
}



void f_088370D8(Cpu *c);
void f_08861848(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D3558(Cpu *c);
void f_088D3EC0(Cpu *c);

/* the frame flag: +77 or +76, set (F_SET), below zero (F_NEG) or exactly 1 (F_ONE) */
enum { F_SET = 0, F_NEG = 0x100, F_ONE = 0x200 };

/* +237: -1, toward +81 (1 / -1) or toward +81 but 0 (0 / -1) */
enum { D_NEG, D_81, D_81_0 };

enum { T_AFTER, T_BEFORE };

/* the effect (0x0887FD2C or 0x088D3558) and the tick (0x08861848 or 0x088D3EC0) */
enum { X_FD2C = 0, X_3558 = 1 };

typedef struct {
    uint16_t flag; uint8_t dir, tick, kind, pre543; int16_t a, b; uint32_t bc, bt;
} CueStep;

static void call1_moves245(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void fx(Cpu *c, void (*fn)(Cpu *), gaddr o, int32_t a, int32_t b, uint32_t back) {
    ARG(0) = o; ARG(1) = (uint32_t)a; ARG(2) = (uint32_t)b; c->r[31] = back; fn(c);
}

static void enter_moves245(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves245(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int flag_on(gaddr o, uint16_t flag) {
    int32_t f = S8(o + (flag & 0xFF));
    if (flag & F_NEG) return f < 0;
    if (flag & F_ONE) return f == 1;
    return f != 0;
}

static uint8_t dir237(gaddr o, uint8_t dir) {
    if (dir == D_NEG) return 0xFF;
    if (S8(o + 81) == 0) return 0xFF;
    return dir == D_81 ? 1 : 0;
}

static void cue_step(Cpu *c, const CueStep *k) {
    gaddr o = ARG(0); uint32_t sv[2];
    void (*tick)(Cpu *) = k->kind == X_3558 ? f_088D3EC0 : f_08861848;
    if (k->pre543) *B(o + 543) = 2;
    enter_moves245(c, o, sv);
    if (k->tick == T_BEFORE) call1_moves245(c, o, tick, k->bt);
    if (flag_on(o, k->flag)) {
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 237) = dir237(o, k->dir);
        fx(c, k->kind == X_3558 ? f_088D3558 : f_0887FD2C, o, k->a, k->b, k->bc);
    }
    if (k->tick == T_AFTER) call1_moves245(c, o, tick, k->bt);
    leave_moves245(c, sv);
}

SFA_FUNC(08991400, fx_neg_me_b) {
    static const CueStep k = { 77 | F_NEG, D_81, T_BEFORE, X_FD2C, 0, -0xE, 0x3C, 0x0899145Cu, 0x08991414u };
    cue_step(c, &k);
}

SFA_FUNC(089B2294, fx543_neg_23) {
    static const CueStep k = { 77 | F_NEG, D_81_0, T_AFTER, X_FD2C, 1, 0x23, 0x44, 0x089B22E8u, 0x089B22F0u };
    cue_step(c, &k);
}

/* (fighter): on +76 +7 on, +237 = -1, +840 = the strength, strength 2, 0x088370D8 and the effect at
   (-0x12, 0x4D); ticked by 0x088D3EC0. */
SFA_FUNC(089C8D78, fx3558_s2_m12) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves245(c, o, sv);
    if (S8(o + 76) != 0) {
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        int32_t s = S8(o + 194);
        *B(o + 237) = 0xFF;
        *W(o + 840) = (uint32_t)s; *B(o + 194) = 2;
        call1_moves245(c, o, f_088370D8, 0x089C8DBCu);
        fx(c, f_088D3558, o, -0x12, 0x4D, 0x089C8DCCu);
    }
    call1_moves245(c, o, f_088D3EC0, 0x089C8DD4u);
    leave_moves245(c, sv);
}


void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887FD2C(Cpu *c);

static void call1_moves249(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void fx_moves249(Cpu *c, gaddr o, int32_t a, int32_t b, uint32_t back) {
    ARG(0) = o; ARG(1) = (uint32_t)a; ARG(2) = (uint32_t)b; c->r[31] = back; f_0887FD2C(c);
}

static void enter_moves249(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves249(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void face81(gaddr o) { *B(o + 237) = S8(o + 81) != 0 ? 1 : 0xFF; }

/* (fighter): ticked; once ended +7 on, in the air, +237 cleared, 0x0886E294, +573 = 0x16 (0 with +81) and
   a jump (x 10.5 with +193, else 4.0; y 12.0, fall -1.125) toward its facing; until then on +77 it clears,
   +237 toward +81 and the effect at (-0x10, 0x3C). */
SFA_FUNC(08915F58, fx_then_jump) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves249(c, o, sv);
    call1_moves249(c, o, f_08861848, 0x08915F6Cu);
    if (S8(o + 75) & 0x80) {
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 73) = 1; *B(o + 237) = 0;
        call1_moves249(c, o, f_0886E294, 0x08915FD4u);
        *B(o + 573) = S8(o + 81) != 0 ? 0 : 0x16;
        *W(o + 96) = S8(o + 193) != 0 ? 0xA8000u : 0x40000u;
        *W(o + 104) = 0; *W(o + 100) = 0xC0000; *W(o + 108) = 0xFFFEE000u;
        if (*B(o + 11) == 0) { *W(o + 96) = 0u - *W(o + 96); *W(o + 104) = 0u - *W(o + 104); }
    } else if (S8(o + 77) != 0) {
        *B(o + 77) = 0; face81(o);
        fx_moves249(c, o, -0x10, 0x3C, 0x08915FB0u);
    }
    leave_moves249(c, sv);
}



void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_08864740(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);
void f_08987440(Cpu *c);

static void call1_moves264(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves264(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves264(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves264(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): step 0: step 1, +235 = 1, facing, 0x08863114; at strength 2 step 2 with x 14.0 and brake
   -1.0; the meter by strength and move strength + 0xF (0x20 at strength 0 with no choice made). Steps 1 and
   2 are the attack step (2 moves on with a frame flag); step 3 0x08987440 and on once x runs backward, then
   the attack step; step 4 crouches once ended, else ticked. */
SFA_FUNC(08983AB4, attack_rush_steps) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves264(c, o, sv);
    uint32_t st = *B(o + 7);
    if (st == 0) {
        *B(o + 7) = 1; *B(o + 235) = 1; *B(o + 11) = *B(o + 697);
        call1_moves264(c, o, f_08863114, 0x08983AECu);
        int32_t s = S8(o + 194);
        if (s == 2) {
            *B(o + 7) = 2;
            *W(o + 96) = 0xE0000; *W(o + 100) = 0; *W(o + 104) = 0xFFFF0000u; *W(o + 108) = 0;
        }
        call2_moves264(c, o, (uint32_t)s, f_0886CA2C, 0x08983B28u);
        uint32_t n = (uint32_t)(S8(o + 194) + 0xF);
        if (S8(o + 386) == -1 && n == 0xF) n = 0x20;
        call2_moves264(c, o, n, f_08861674, 0x08983B58u);
    } else if (st == 1) call1_moves264(c, o, f_0886D678, 0x08983B70u);
    else if (st == 2) {
        if (S8(o + 77) != 0) *B(o + 7) = 3;
        call1_moves264(c, o, f_0886D678, 0x08983B98u);
    } else if (st == 3) {
        call1_moves264(c, o, f_08987440, 0x08983BB0u);
        if ((int32_t)*W(o + 96) < 0) *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        call1_moves264(c, o, f_0886D678, 0x08983BD0u);
    } else if (st == 4) {
        if (S8(o + 75) < 0) call1_moves264(c, o, f_08864740, 0x08983BF4u);
        else call1_moves264(c, o, f_08861848, 0x08983C04u);
    }
    leave_moves264(c, sv);
}



void f_088D2DDC(Cpu *c);
void f_088D3848(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088D407C(Cpu *c);

static void bump_parts150(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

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

static void post_76_407c(Cpu *c, gaddr o) {
    if (S8(o + 76) == 0) {
        *B(o + 237) = 0; bump_parts150(o + 7);
        call1_parts150(c, o, f_088D407C, 0x089C8E1Cu);
        *B(o + 194) = (uint8_t)*W(o + 840);
    }
}

/* On a frame flag +7 steps on, +73 = 1, 0x088D2DDC and 0x088D3848. */
static void flag_2ddc(Cpu *c, gaddr o, uint32_t b1, uint32_t b2) {
    if (S8(o + 77) != 0) { bump_parts150(o + 7); *B(o + 73) = 1; call1_parts150(c, o, f_088D2DDC, b1); call1_parts150(c, o, f_088D3848, b2); }
}

static void post_2ddc_a(Cpu *c, gaddr o) { flag_2ddc(c, o, 0x089C805Cu, 0x089C8064u); }

SFA_FUNC(089C8DE4, part_tick_76_407c) { ptick_then(c, post_76_407c, 0x089C8DF8u); }

SFA_FUNC(089C8020, part_tick_flag_2ddc) { ptick_then(c, post_2ddc_a, 0x089C8034u); }



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886DB2C(Cpu *c);

static void call1_round157(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_round157(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_round157(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended_round157(gaddr o) { return S8(o + 75) < 0; }

/* Ended: 0x0886A530 and standing; else 0x0886DB2C and ticked. */
static void end_a530_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_round157(c, o, sv);
    if (ended_round157(o)) { call1_round157(c, o, f_0886A530, b1); call1_round157(c, o, f_0886469C, b2); }
    else { call1_round157(c, o, f_0886DB2C, b3); call1_round157(c, o, f_08861848, b4); }
    leave_round157(c, sv);
}

/* Ended (bit 7): the opponent's (+92) +543 = 5 and standing; else 0x0886DB2C and ticked. */
static void end80_543(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_round157(c, o, sv);
    if (S8(o + 75) & 0x80) { *B(*W(o + 92) + 543) = 5; call1_round157(c, o, f_0886469C, b1); }
    else { call1_round157(c, o, f_0886DB2C, b2); call1_round157(c, o, f_08861848, b3); }
    leave_round157(c, sv);
}

SFA_FUNC(089029DC, move_end_a530_or_db2c_29dc) { end_a530_db2c(c, 0x089029FCu, 0x08902A04u, 0x08902A14u, 0x08902A1Cu); }

SFA_FUNC(0898F918, move_end80_543_f918) { end80_543(c, 0x0898F948u, 0x0898F958u, 0x0898F960u); }

SFA_FUNC(08995070, move_end80_543_5070) { end80_543(c, 0x089950A0u, 0x089950B0u, 0x089950B8u); }



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0898B0C8(Cpu *c);

static void call1_round158(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_round158(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_round158(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended_round158(gaddr o) { return S8(o + 75) < 0; }

/* (fighter): not ended_round158: ticked; else 0x0886A530 and standing. */
SFA_FUNC(0890C634, move_tick_or_a530) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_round158(c, o, sv);
    if (!ended_round158(o)) call1_round158(c, o, f_08861848, 0x0890C654u);
    else { call1_round158(c, o, f_0886A530, 0x0890C664u); call1_round158(c, o, f_0886469C, 0x0890C66Cu); }
    leave_round158(c, sv);
}

/* (fighter): ended_round158: +626 cleared and standing; else 0x0886DB2C and ticked. */
SFA_FUNC(08936384, move_end_626) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_round158(c, o, sv);
    if (ended_round158(o)) { *B(o + 626) = 0; call1_round158(c, o, f_0886469C, 0x089363A8u); }
    else { call1_round158(c, o, f_0886DB2C, 0x089363B8u); call1_round158(c, o, f_08861848, 0x089363C0u); }
    leave_round158(c, sv);
}

/* (fighter): 0x0898B0C8; ended_round158: standing; else ticked. */
SFA_FUNC(0898B6E8, move_helper_end_round) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_round158(c, o, sv);
    call1_round158(c, o, f_0898B0C8, 0x0898B6FCu);
    if (S8(o + 75) & 0x80) call1_round158(c, o, f_0886469C, 0x0898B714u);
    else call1_round158(c, o, f_08861848, 0x0898B724u);
    leave_round158(c, sv);
}



void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);

static void frame_s0_out_shapes442(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): when its +o is set, its +fld one up and f1 (obj, k). Then f2 (obj). */
static void if_flag_up_call_then(Cpu *c, int o, int fld, uint32_t k, GuestFn f1, uint32_t b1, GuestFn f2, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + fld);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + fld) = (uint8_t)c->r[5];
        c->r[5] = k;
        c->r[31] = b1; f1(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = b2; f2(c);
    frame_s0_out_shapes442(c);
}

/* (obj): the routine for its step (+st) from one table, or another when its +o is k. Then g (obj). */
static void two_tables_then(Cpu *c, int o, int st, uint32_t k, uint32_t t1, uint32_t b1,
                            uint32_t t2, uint32_t b2, GuestFn g, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + o);
    ARG(0) = *B(c->r[16] + st);
    c->r[6] = k;
    *W(c->r[29] + 20) = c->r[31];
    int other = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    c->r[5] = other ? t2 : t1;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    c->r[31] = other ? b2 : b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16];
    c->r[31] = b3; g(c);
    frame_s0_out_shapes442(c);
}

SFA_FUNC(08923528, flag_up_08923528) { if_flag_up_call_then(c, 77, 7, 0x4Bu, f_0886B144, 0x08923558u, f_08861848, 0x08923560u); }

SFA_FUNC(0891718C, two_tables_0891718C) { two_tables_then(c, 192, 7, 0x2u, 0x08A6000Cu, 0x089171C8u, 0x08A60024u, 0x089171E8u, f_0886DDCC, 0x089171F0u); }



/* (fighter): x (+16) moved by 4 pixels: the CPU towards the opponent (+92), a human by its held
   directions (+362: bit 1 back, bit 0 forward; neither, no move). */
SFA_FUNC(08987118, fighter_nudge_x) {
    gaddr f = ARG(0);
    uint32_t d;
    if (S8(f + 373) != 0) {
        gaddr opp = *W(f + 92);
        d = S16(opp + 18) < S16(f + 18) ? 0xFFFC0000u : 0x40000u;
    } else {
        uint32_t held = *H(f + 362);
        if ((held & 3) == 0) return;
        d = (held & 2) ? 0xFFFC0000u : 0x40000u;
    }
    *W(f + 16) += d;
}



SFA_FUNC(08902364, step_08902364) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A51474u, 5, 0x0890238Cu); }

SFA_FUNC(08905FD8, step_08905FD8) { run_step(c, *B(ARG(0) + 7), 0x08A5389Cu, 5, 0x08906000u); }

SFA_FUNC(089193F8, step_089193F8) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A64328u, 5, 0x08919420u); }

SFA_FUNC(08922C0C, step_08922C0C) { run_step(c, *B(ARG(0) + 7), 0x08A66E18u, 5, 0x08922C34u); }

SFA_FUNC(08922CEC, step_08922CEC) { run_step(c, *B(ARG(0) + 7), 0x08A66E24u, 5, 0x08922D14u); }

SFA_FUNC(08922F94, step_08922F94) { run_step(c, *B(ARG(0) + 7), 0x08A66E34u, 5, 0x08922FBCu); }

SFA_FUNC(08923130, step_08923130) { run_step(c, *B(ARG(0) + 7), 0x08A66E40u, 5, 0x08923158u); }

SFA_FUNC(08935900, step_08935900) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A70734u, 5, 0x08935928u); }

SFA_FUNC(0893C37C, step_0893C37C) { run_step(c, *B(ARG(0) + 7), 0x08A74398u, 5, 0x0893C3A4u); }

SFA_FUNC(0893C51C, step_0893C51C) { run_step(c, *B(ARG(0) + 7), 0x08A743A4u, 5, 0x0893C544u); }

SFA_FUNC(0893CCE0, step_0893CCE0) { run_step(c, *B(ARG(0) + 7), 0x08A743D4u, 5, 0x0893CD08u); }

SFA_FUNC(0895DE5C, step_0895DE5C) { run_step(c, (uint32_t)S8(ARG(0) + 196), 0x08A85B20u, 5, 0x0895DE84u); }

SFA_FUNC(0895E140, step_0895E140) { run_step(c, (uint32_t)S8(ARG(0) + 196), 0x08A85B38u, 5, 0x0895E168u); }

SFA_FUNC(08963510, step_08963510) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A8A840u, 5, 0x08963538u); }

SFA_FUNC(0896CB38, step_0896CB38) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A8DDB0u, 5, 0x0896CB60u); }

SFA_FUNC(089837E4, step_089837E4) { run_step(c, *B(ARG(0) + 7), 0x08A944C8u, 5, 0x0898380Cu); }

SFA_FUNC(08985270, step_08985270) { run_step(c, *B(ARG(0) + 7), 0x08A945A4u, 5, 0x08985298u); }

SFA_FUNC(08985928, step_08985928) { run_step(c, *B(ARG(0) + 7), 0x08A945FCu, 5, 0x08985950u); }

SFA_FUNC(08986698, step_08986698) { run_step(c, *B(ARG(0) + 7), 0x08A94694u, 5, 0x089866C0u); }

SFA_FUNC(08986B9C, step_08986B9C) { run_step(c, *B(ARG(0) + 7), 0x08A946F8u, 5, 0x08986BC4u); }

SFA_FUNC(0898A894, step_0898A894) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A95644u, 5, 0x0898A8BCu); }

SFA_FUNC(0898B8AC, step_0898B8AC) { run_step(c, *B(ARG(0) + 7), 0x08A9576Cu, 5, 0x0898B8D4u); }

SFA_FUNC(0898BB1C, step_0898BB1C) { run_step(c, *B(ARG(0) + 7), 0x08A95784u, 5, 0x0898BB44u); }

SFA_FUNC(0898BD18, step_0898BD18) { run_step(c, *B(ARG(0) + 7), 0x08A95798u, 5, 0x0898BD40u); }

SFA_FUNC(089A6408, step_089A6408) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A9E6FCu, 5, 0x089A6430u); }

SFA_FUNC(089BAB80, step_089BAB80) { run_step(c, *B(ARG(0) + 7), 0x08AAA0D0u, 5, 0x089BABA8u); }



SFA_FUNC(089238A0, nothing_089238A0) { (void)c; }

SFA_FUNC(089A536C, nothing_089A536C) { (void)c; }

/* (fighter): the CPU's first script and command (+481 - +483) cleared. */
SFA_FUNC(0887B1A8, clear_481_to_483) { gaddr f = ARG(0); *B(f + 483) = 0; *B(f + 482) = 0; *B(f + 481) = 0; }

/* (fighter, v): +236 = v, facing (+11) = the opponent's side (+697), +235 = 1. */
SFA_FUNC(089439DC, face_opponent_236) {
    gaddr f = ARG(0);
    int8_t side = S8(f + 697);
    *B(f + 236) = (uint8_t)ARG(1);
    *B(f + 11) = (uint8_t)side;
    *B(f + 235) = 1;
}

/* (fighter): +260 = 8, +311 = 2, +312 = 8. */
SFA_FUNC(089A3B6C, set_260_311_312) { gaddr f = ARG(0); *B(f + 260) = 8; *B(f + 311) = 2; *B(f + 312) = 8; }

/* (fighter): 1 when +366 is 144 or more (a full gauge). */
SFA_FUNC(088D32C8, gauge_366_full) { RETURN(S16(ARG(0) + 366) >= 144); }



/* (object): +824 = 1 if +76 is set, else 0. */
SFA_FUNC(0898A874, flag_824_from_76) { gaddr o = ARG(0); *W(o + 824) = S8(o + 76) != 0 ? 1u : 0u; }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_0887B1A8(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot`, as the originals do;
   the callee gets the argument registers as they are, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

SFA_FUNC(0887B180, clear_481_if_6_b) {
    ARG(1) = *B(ARG(0) + 6);
    if (ARG(1) == 0) WRAP20(0x0887B19Cu, f_0887B1A8);
}

/* (fighter): 1 when bit 2 of the held keys (+752) is set and the L button (+760 bit 8) was just pressed. */
SFA_FUNC(089351BC, held_4_pressed_100) {
    gaddr f = ARG(0);
    RETURN((*H(f + 752) & 4) != 0 && (*H(f + 760) & 0x100) != 0);
}



/* (object): x (+16) and y (+20) moved by their speeds (+96 / +100), which change by +104 / +108. */
static void move_xy(gaddr o) {
    uint32_t vx = *W(o + 96), vy = *W(o + 100), ax = *W(o + 104), ay = *W(o + 108);
    *W(o + 16) += vx; *W(o + 20) += vy;
    *W(o + 96) = vx + ax; *W(o + 100) = vy + ay;
}

SFA_FUNC(08923864, move_xy_d) { move_xy(ARG(0)); }

