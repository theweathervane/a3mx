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

void f_0887BBC8(Cpu *c);   /* (fighter): whether its script starts over */

/* (fighter): the CPU's script step: an interruption (0x0887B7CC) when 0x0887B6B8 says so, else its
   script goes on when 0x0887BBC8 says so. */
SFA_FUNC(0887A8B0, cpu_script_step) {
    gaddr fighter = ARG(0);
    if (CALL1(f_0887B6B8, fighter) != 0) { CALL1(f_0887B7CC, fighter); return; }
    if (CALL1(f_0887BBC8, fighter) != 0) CALL1(f_0887B1A8, fighter);
}

/* (fighter): an interruption when 0x0887B6B8 says so; else its script goes on in part 0 or while it
   crouches. */
SFA_FUNC(0887A4D4, cpu_script_by_guard) {
    gaddr fighter = ARG(0);
    if (CALL1(f_0887B6B8, fighter) != 0) { CALL1(f_0887B7CC, fighter); return; }
    if (*B(fighter + 6) == 0 || S8(fighter + 696) != 0) CALL1(f_0887B1A8, fighter);
}

/* (fighter): an interruption when 0x0887B6B8 says so; else its script goes on with no shot out or
   none kept. */
SFA_FUNC(0887A84C, cpu_script_by_536) {
    gaddr fighter = ARG(0);
    if (CALL1(f_0887B6B8, fighter) != 0) { CALL1(f_0887B7CC, fighter); return; }
    if (*B(fighter + 536) == 0 || *W(fighter + 228) == 0) CALL1(f_0887B1A8, fighter);
}

/* ---- the computer's script count ---------------------------------------------------------------- */

void f_0887B1A8(Cpu *c);   /* (fighter): its first script and command cleared */
void f_0887BD00(Cpu *c);
void f_08877258(Cpu *c);   /* (fighter, pattern) */

#define F_SCRIPT_COUNT 506           /* s16 */

/* (fighter): the script count runs down; at 0 (or already 0) its first script and command cleared. */
SFA_FUNC(0887A800, cpu_count_506) {
    gaddr fighter = ARG(0);
    int16_t count = S16(fighter + F_SCRIPT_COUNT);
    ARG(1) = (uint32_t)(int32_t)(count - 1);
    if (count == 0) { f_0887B1A8(c); return; }
    *H(fighter + F_SCRIPT_COUNT) = (uint16_t)(count - 1);
    ARG(1) = (uint32_t)(int32_t)S16(fighter + F_SCRIPT_COUNT);
    if (S16(fighter + F_SCRIPT_COUNT) == 0) f_0887B1A8(c);
}

/* (fighter): its first script and command cleared in part 0, or when 0x0887BD00 says so. */
SFA_FUNC(0887B064, cpu_clear_481_when) {
    gaddr fighter = ARG(0);
    if (*B(fighter + 6) == 0) { f_0887B1A8(c); return; }
    f_0887BD00(c);
    if (c->r[2] != 0) { ARG(0) = fighter; f_0887B1A8(c); }
}

/* (fighter): for a person whether +0x52 is negative; for the computer whether 0x08877258 (0x08A8DAD0)
   answers. */
SFA_FUNC(0896E990, human_52_or_cpu) {
    gaddr fighter = ARG(0);
    ARG(1) = 0x08A90000u;
    if (S8(fighter + 373) == 0) { RETURN(S8(fighter + 0x52) < 0); return; }
    ARG(1) = 0x08A8DAD0u;
    f_08877258(c);
    RETURN(c->r[2] != 0);
}

/* ---- a CPU script command that tests the line-up ---- */

#define F_SCRIPT_CMD   482
#define F_SCRIPT_483   483
#define F_SCRIPT_KEEP  499
#define F_SCRIPT_GO    500
#define F_SCRIPT_FROM  488
#define F_554          554
#define SCRIPT_CHANCES 0x08A228A0u

void f_08876BE4(Cpu *c);   /* (fighter, script): whether the line-up runs it */
void f_0887A10C(Cpu *c);   /* (fighter, script): the script read on */
void f_08877258(Cpu *c);   /* (fighter, chances): whether it happens, by the CPU's level */

/* (fighter, script): read on while the line-up says no; otherwise state 1.0.6.4 with command 6 and
   +500 from +488, kept only with +499, +554 and a chance by level; gives the script. */
SFA_FUNC(08879EB4, fighter_script_cmd_layout) {
    gaddr fighter = ARG(0), script = ARG(1);
    f_08876BE4(c);
    if (c->r[2] == 0) { ARG(0) = fighter; ARG(1) = script; f_0887A10C(c); return; }
    *B(fighter + F_SCRIPT_CMD) = 6;
    *B(fighter + F_SCRIPT_483) = 0;
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = 6;
    *B(fighter + F_SCRIPT_GO) = (uint8_t)S8(fighter + F_SCRIPT_FROM);
    *B(fighter + 7) = 4;
    if (S8(fighter + F_SCRIPT_GO) != 0) {
        int keep = 0;
        if (S8(fighter + F_SCRIPT_KEEP) != 0 && S8(fighter + F_554) != 0) {
            ARG(0) = fighter; ARG(1) = SCRIPT_CHANCES; f_08877258(c);
            keep = c->r[2] != 0;
        }
        if (!keep) *B(fighter + F_SCRIPT_GO) = 0;
    }
    RETURN(script);
}

/* ---- the computer's aggression nudged ---- */

#define F_CHARACTER_CC 338
#define F_COUNTED_CC   559           /* s8 */
#define F_AGGRESSION   589           /* s8: 0 - 15 */
#define AGGRESSION_ROW 0x08A2141Eu   /* s8 by character: its row in the bases */
#define AGGRESSION_BASE 0x08A19226u  /* s8 */
#define BY_COUNT       0x08A1922Au   /* s8 by +559, to 31 */
#define BY_CHANCE      0x08A1924Au   /* s8 [32] */

void f_08821368(Cpu *c);   /* (): a random number */

/* (fighter): its aggression nudged by its character's base, its count (past 31, eight less) and a
   random term, at most 8 either way, kept within 0 - 15. */
SFA_FUNC(0885CC1C, cpu_aggression_nudge) {
    gaddr fighter = ARG(0);
    gaddr base = AGGRESSION_BASE + (uint32_t)(int32_t)S8(AGGRESSION_ROW + (uint32_t)(int32_t)S8(fighter + F_CHARACTER_CC));
    int32_t count = S8(fighter + F_COUNTED_CC), first = S8(base);
    int32_t nudge = (int32_t)((uint32_t)count & 0xFF) < 32 ? first + S8(BY_COUNT + (uint32_t)count) : first - 8;
    ARG(0) = (uint32_t)first; f_08821368(c);
    nudge += S8(BY_CHANCE + (c->r[2] & 0x1F));
    if (nudge < -8) nudge = -8;
    else if (nudge > 8) nudge = 8;
    int32_t level = S8(fighter + F_AGGRESSION) + nudge;
    *B(fighter + F_AGGRESSION) = (uint8_t)level;
    if (level & 0x80) *B(fighter + F_AGGRESSION) = 0;
    else if (S8(fighter + F_AGGRESSION) >= 15) *B(fighter + F_AGGRESSION) = 15;
}


void f_0887B1A8(Cpu *c);

/* (obj): 0x0887B1A8 on it unless its +6 is set (0x20 frame). */
SFA_FUNC(0887B0B4, b1a8_unless_6) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { f_0887B1A8(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0885CE18(Cpu *c);

/* (fighter): +116 = 7, +631, +587 and +73 cleared, +599 = 1 unless its +112 is below zero, then
   0x0885CE18 (0x20 frame). */
SFA_FUNC(0885CD0C, fighter_reset_116_then_5ce18) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 116) = 7;
    *B(ARG(0) + 631) = 0;
    *B(ARG(0) + 587) = 0;
    ARG(1) = (uint32_t)S16(ARG(0) + 112);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 73) = 0;
    if ((int32_t)ARG(1) >= 0) { ARG(1) = 1; *B(ARG(0) + 599) = 1; }
    f_0885CE18(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0887B1A8(Cpu *c);
void f_0887B6B8(Cpu *c);
void f_0887B7CC(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0887B7CC when 0x0887B6B8 says so; else 0x0887B1A8 unless its owner's (+92) +73 is 1 (0x20 frame). */
SFA_FUNC(0887A59C, b6b8_b7cc_or_b1a8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0887B6B8(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; f_0887B7CC(c);
    } else {
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 1;
        ARG(0) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(0) != c->r[5]) { ARG(0) = c->r[16]; f_0887B1A8(c); }
    }
    frame_s0_out(c);
}



void f_0887B1A8(Cpu *c);
void f_0887B6B8(Cpu *c);
void f_0887B7CC(Cpu *c);

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0887B7CC when 0x0887B6B8 says so; else 0x0887B1A8 when its +6 is clear or its +696 is (0x20 frame). */
SFA_FUNC(0887A538, b6b8_b7cc_or_b1a8_by_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_0887B7CC(c); frame_s0_out_tails445(c); return; }
    ARG(0) = *B(c->r[16] + 6);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0887B1A8(c); frame_s0_out_tails445(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 696);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0887B1A8(c); }
    frame_s0_out_tails445(c);
}



void f_0887B1A8(Cpu *c);
void f_0887B6B8(Cpu *c);
void f_0887B7CC(Cpu *c);

static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887B7CC when 0x0887B6B8 says so; else 0x0887B1A8 unless its owner (+92) is in the air
 * (+73 is 1), or once the owner is falling (+100 below zero) and its y (+22) is no more than this
 * fighter's +490 above the owner's floor (+132) (0x20 frame). */
SFA_FUNC(0887A5F0, b6b8_b7cc_or_b1a8_by_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_0887B7CC(c); frame_s0_out_tails453(c); return; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 73);
    if (c->r[6] != 1) { ARG(0) = c->r[16]; f_0887B1A8(c); frame_s0_out_tails453(c); return; }
    c->r[5] = (uint32_t)S16(c->r[16] + 490);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] += c->r[6];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
    if (c->r[5] == 0) {
        ARG(0) = *W(ARG(0) + 100);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0887B1A8(c); }
    }
    frame_s0_out_tails453(c);
}

/* (fighter): 0x0887B7CC when 0x0887B6B8 says so; else its count at +506 one down, and 0x0887B1A8 once
 * it was or becomes zero, or once its +490 is no less than its +508 (0x20 frame). */
SFA_FUNC(0887A904, b6b8_b7cc_or_count_506) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_0887B7CC(c); frame_s0_out_tails453(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 506);
    int run = ARG(0) != 0;
    ARG(0) -= 1;
    if (!run) { ARG(0) = c->r[16]; f_0887B1A8(c); frame_s0_out_tails453(c); return; }
    *H(c->r[16] + 506) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 506);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0887B1A8(c); frame_s0_out_tails453(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 490);
    c->r[5] = (uint32_t)S16(c->r[16] + 508);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0887B1A8(c); }
    frame_s0_out_tails453(c);
}

/* (fighter): 0x0887B7CC when 0x0887B6B8 says so; else its count at +506 one down, and 0x0887B1A8 once
 * it was or becomes zero, or while its +490 is below its +508 (0x20 frame). */
SFA_FUNC(0887A990, b6b8_b7cc_or_count_506_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_0887B7CC(c); frame_s0_out_tails453(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 506);
    int run = ARG(0) != 0;
    ARG(0) -= 1;
    if (!run) { ARG(0) = c->r[16]; f_0887B1A8(c); frame_s0_out_tails453(c); return; }
    *H(c->r[16] + 506) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 506);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0887B1A8(c); frame_s0_out_tails453(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 490);
    c->r[5] = (uint32_t)S16(c->r[16] + 508);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0887B1A8(c); }
    frame_s0_out_tails453(c);
}



void f_0887B1A8(Cpu *c);
void f_0887B6B8(Cpu *c);
void f_0887B7CC(Cpu *c);
void f_0887BB9C(Cpu *c);

/* (obj): 0x0887B7CC when 0x0887B6B8 is set; else 0x0887B1A8 when 0x0887BB9C is. */
SFA_FUNC(0887AA1C, by_b6b8_or_bb9c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_0887B7CC(c); }
    else {
        ARG(0) = c->r[16]; f_0887BB9C(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; f_0887B1A8(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08879C00(Cpu *c);
void f_0887B1A8(Cpu *c);
void f_0887B6B8(Cpu *c);
void f_0887B7CC(Cpu *c);

/* (fighter): 0x0887B7CC when 0x0887B6B8 is set; else 0x0887B1A8 unless its owner (+92) has +536 set
 * and a live target (+228, +4 set) that 0x08879C00 (its +296) puts above +490. */
SFA_FUNC(0887A754, target_check_b1a8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_0887B7CC(c); goto done; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = *B(ARG(0) + 536);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_0887B1A8(c); goto done; }
    ARG(0) = *W(ARG(0) + 228);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0887B1A8(c); goto done; }
    c->r[5] = *B(ARG(0) + 4);
    {
        int live = c->r[5] != 0;
        c->r[5] = ARG(0);
        if (!live) { ARG(0) = c->r[16]; f_0887B1A8(c); goto done; }
    }
    c->r[6] = *W(c->r[5] + 296);
    ARG(0) = c->r[16]; f_08879C00(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 490);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[2];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0887B1A8(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08879C00(Cpu *c);
void f_0887A10C(Cpu *c);

/* (fighter, script): +490 from the script's half; with the owner's +536 set and its +228 entry in
 * step 1 and +490 below 0x08879C00 (owner's +296) the move is started here (+482 cleared, +483 7,
 * state 1/0/0/0) and the next script address returned; otherwise 0x0887A10C (fighter, script + 2). */
SFA_FUNC(08877928, script_wait_or_a10c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *W(c->r[17] + 92);
    c->r[6] = (uint32_t)S16(c->r[5]);
    *H(c->r[17] + 490) = (uint16_t)c->r[6];
    c->r[6] = *B(ARG(0) + 536);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5] + 2;
    uint32_t ra = 0x088779F0u;
    if (c->r[6] != 0) {
        c->r[5] = *W(ARG(0) + 228);
        ra = 0x088779D0u;
        if (c->r[5] != 0) {
            c->r[6] = *B(c->r[5] + 4);
            c->r[7] = 1;
            ra = 0x088779B4u;
            if (c->r[6] == c->r[7]) {
                c->r[6] = *W(ARG(0) + 296);
                ARG(0) = c->r[17]; f_08879C00(c);
                ARG(0) = (uint32_t)S16(c->r[17] + 490);
                ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[2];
                int start = ARG(0) != 0;
                ARG(0) = 7;
                ra = 0x08877998u;
                if (start) {
                    *B(c->r[17] + 482) = 0;
                    c->r[5] = 1;
                    *B(c->r[17] + 483) = (uint8_t)ARG(0);
                    *B(c->r[17] + 4) = (uint8_t)c->r[5];
                    *B(c->r[17] + 7) = 0;
                    *B(c->r[17] + 6) = 0;
                    *B(c->r[17] + 5) = 0;
                    c->r[2] = c->r[16];
                    goto done;
                }
            }
        }
    }
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = ra; f_0887A10C(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

