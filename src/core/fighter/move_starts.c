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
