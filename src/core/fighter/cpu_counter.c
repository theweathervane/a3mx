/* The computer's counter move: answering an attack it sees coming.
 *
 * While the opponent is in the middle of an attack, a computer fighter counts the frames until that
 * attack's next hit along its own animation script, and looks through its twelve prepared answers
 * (a stance, a jump, a strength and the buttons, each with the frames it needs and its reach) for
 * the first that is fast enough and reaches. If one fits, it starts it at once, from a wait or from a
 * step of its script.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_0886D150(Cpu *c); void f_0886D054(Cpu *c); void f_0886CF90(Cpu *c);
void f_0886DC3C(Cpu *c);   /* (fighter): starts the attack it has chosen */
void f_0887A10C(Cpu *c);   /* (fighter, script): the script's next step */
void f_0887B6B8(Cpu *c);   /* (fighter): whether something interrupts its wait */
void f_0887B7CC(Cpu *c);   /* (fighter): and what it does then */
void f_0887B1A8(Cpu *c);   /* (fighter): its script goes on */

#define F_STATE        4            /* four bytes; 1 / 0 / 5: attacking */
#define F_FACING       11
#define F_X            18           /* s16 */
#define F_SCRIPT       28           /* its animation script: 10 bytes a frame (+0 how long, +1 bit 7 the last, +8 its data) */
#define F_OPPONENT     92
#define F_CROUCHING    192          /* the attack it is doing or has chosen: stance, */
#define F_JUMPING      193          /* jump, */
#define F_STRENGTH     194          /* strength */
#define F_HITS         224          /* hit records, 32 bytes each */
#define F_SPECIAL_FLAG 235
#define F_CPU_BUTTONS  290          /* u16 */
#define F_ID           337
#define F_FRAMES       416          /* +16: the frames' data, 12 bytes each (+1 the frame's hit record) */
#define F_CPU_PLAN     482          /* two bytes */
#define F_CPU_WAIT     506          /* s16: frames left to wait */
#define F_TOWARDS      697

/* The answers, twelve for each side, eight bytes each, in the hit's working record: read as frames
   needed and reach when fitting (+0, +4), and as stance, jump, strength and buttons when taken
   (+0, +2, +4, +6). A second table 96 bytes on gives each attack's own reach. */
#define ANSWERS(id)    (0x09358410u + ((id) != 0 ? 0xB8u : 0x58u))
#define ANSWER_COUNT   12
#define ORDER_STANDING 0x08A1BFBCu  /* the order the answers are tried in */
#define ORDER_CROUCHING 0x08A1BFC8u /* and against a crouching opponent */

/* (fighter, hit, frames): a bit for each answer that fits: fast enough for the frames left, and
   reaching past the point the opponent's attack reaches. (The PSP code's second loop tests bit 0 on
   every round and only walks the reach list while it is set; kept.) */
SFA_FUNC(0886D150, cpu_answers_fit) {
    gaddr fighter = ARG(0);
    int32_t frames = (int32_t)ARG(2);
    gaddr opponent = *W(fighter + F_OPPONENT);
    gaddr answers = ANSWERS(S8(fighter + F_ID));
    uint32_t fit = 0;
    for (uint32_t i = 0; i < ANSWER_COUNT; i++)
        if (frames >= S16(answers + i * 8)) fit |= 1u << i;

    int attack = (S8(opponent + F_JUMPING) != 0 ? 6 : 0) + (S8(opponent + F_CROUCHING) != 0 ? 3 : 0)
               + S8(opponent + F_STRENGTH);
    int32_t its_reach = S16(ANSWERS(S8(opponent + F_ID)) + 96 + (uint32_t)(attack * 8) + 4);
    if (*B(opponent + F_FACING) == 0) its_reach = -its_reach;
    int32_t target = its_reach + S16(opponent + F_X);

    int facing = *B(fighter + F_FACING) != 0;
    gaddr answer = answers;
    for (uint32_t i = 0; i < ANSWER_COUNT; i++) {
        if ((fit & 1) == 0) continue;
        int32_t reach = S16(answer + 4);
        answer += 8;
        reach = (facing ? -reach : reach) + S16(fighter + F_X);
        if (facing ? reach < target : target < reach) fit ^= 1u << i;
    }
    RETURN(fit);
}

/* (fighter, hit, frames): the first answer that fits, in the order for the opponent's stance,
   becomes the fighter's chosen attack: 1. None: 0. */
SFA_FUNC(0886D054, cpu_answer_pick) {
    gaddr fighter = ARG(0);
    gaddr opponent = *W(fighter + F_OPPONENT);
    uint32_t fit = CALL3(f_0886D150, fighter, ARG(1), ARG(2));
    gaddr order = S8(opponent + F_CROUCHING) != 0 ? ORDER_CROUCHING : ORDER_STANDING;
    for (uint32_t i = 0; i < ANSWER_COUNT; i++) {
        uint32_t n = *B(order + i);
        if ((fit & (1u << n)) == 0) continue;
        gaddr answer = ANSWERS(S8(fighter + F_ID)) + n * 8;
        *B(fighter + F_CROUCHING) = (uint8_t)S16(answer);
        *B(fighter + F_JUMPING) = (uint8_t)S16(answer + 2);
        *B(fighter + F_STRENGTH) = (uint8_t)S16(answer + 4);
        *H(fighter + F_CPU_BUTTONS) = (uint16_t)S16(answer + 6);
        RETURN(1);
        return;
    }
    RETURN(0);
}

/* (fighter): while the opponent attacks: the frames until the next frame of the fighter's script
   that has a hit, and the answer picked for that hit and those frames. 0 when the opponent is not
   attacking, the script ends first, or no answer fits. */
SFA_FUNC(0886CF90, cpu_counter) {
    gaddr fighter = ARG(0);
    gaddr opponent = *W(fighter + F_OPPONENT);
    if (*B(opponent + F_STATE) != 1 || *B(opponent + F_STATE + 1) != 0 || *B(opponent + F_STATE + 2) != 5) { RETURN(0); return; }
    gaddr frames = *W(*W(fighter + F_FRAMES) + 16);
    uint32_t wait = 0;
    for (gaddr step = *W(fighter + F_SCRIPT); ; step += 10) {
        uint32_t hit = *B(frames + (uint32_t)*H(step + 8) * 12 + 1);
        if (hit != 0) {
            RETURN(CALL3(f_0886D054, fighter, *W(fighter + F_HITS) + (hit << 5), wait));
            return;
        }
        wait += *B(step);
        if (S8(step + 1) & 0x80) { RETURN(0); return; }
    }
}

/* The counter move begins: attacking (state 1 / 0 / 5 / 0), facing the opponent. */
static void counter_start(Cpu *c, gaddr fighter) {
    *B(fighter + F_CPU_PLAN) = 3; *B(fighter + F_CPU_PLAN + 1) = 0;
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = 5; *B(fighter + F_STATE + 3) = 0;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + 498) = 0;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    CALL1(f_0886DC3C, fighter);
}

/* (fighter, script): a step of the computer's script that looks for a counter: taken, the script
   stays where it is; else the script's next step answers. */
SFA_FUNC(088777E8, cpu_step_counter) {
    gaddr fighter = ARG(0), script = ARG(1);
    if (CALL2(f_0886CF90, fighter, script) == 0) { RETURN(CALL2(f_0887A10C, fighter, script)); return; }
    counter_start(c, fighter);
    RETURN(script);
}

/* (fighter, script): the script's wait: standing still for the frames the script gives, or a
   counter at once. Answers the script past that word. */
SFA_FUNC(08877880, cpu_step_wait) {
    gaddr fighter = ARG(0), script = ARG(1);
    *B(fighter + F_CPU_PLAN) = 0; *B(fighter + F_CPU_PLAN + 1) = 6;
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = 0; *B(fighter + F_STATE + 3) = 0;
    *H(fighter + F_CPU_WAIT) = (uint16_t)S16(script);
    if (CALL1(f_0886CF90, fighter) != 0) counter_start(c, fighter);
    RETURN(script + 2);
}

/* (fighter): a frame of that wait: an interruption first; else the wait counts down to the
   script's next step, with a counter whenever one fits. */
SFA_FUNC(0887A694, cpu_wait_frame) {
    gaddr fighter = ARG(0);
    if (CALL1(f_0887B6B8, fighter) != 0) { CALL1(f_0887B7CC, fighter); return; }
    int left = S16(fighter + F_CPU_WAIT);
    if (left != 0) {
        *H(fighter + F_CPU_WAIT) = (uint16_t)(left - 1);
        left = S16(fighter + F_CPU_WAIT);
    }
    if (left == 0) { CALL1(f_0887B1A8, fighter); return; }
    if (CALL1(f_0886CF90, fighter) != 0) counter_start(c, fighter);
}
