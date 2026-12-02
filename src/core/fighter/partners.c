/* Partners: the fighter beside a player in the modes with partners (DRAMATIC BATTLE, VARIABLE and the
 * like), called in and standing by.
 *
 * A fighter's partner is its +1168. The modes that have partners are 0xF and 0x13, mode 7 with
 * BATTLE + 79 = 5 and mode 0x10 with BATTLE + 159 = 3. The fighter records themselves are reached
 * through fighter_at() in select/slot_tables.h.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

void f_088679BC(Cpu *c);   /* (fighter, state, 0x110): whether its new press is the first button */
void f_08859650(Cpu *c);   /* (fighter): before a call */

#define GAME           0x08E75910u
#define BATTLE         0x092E1228u
#define F_PARTNER      1168
#define F_CALLS        270
#define F_BUTTON_STATE 760           /* u16: bits 4 - 9 the button state */
#define F_HEALTH       112           /* s16: -1 when gone */

/* Whether this mode has partners. */
static int partners_mode(void) {
    int32_t mode = S8(GAME + 114);
    return mode == 0xF || mode == 0x13 || (mode == 7 && S8(BATTLE + 79) == 5)
           || (mode == 0x10 && S8(BATTLE + 159) == 3);
}

/* (fighter): its partner is called in: the fighter's +270 set and state 1 / 9 / 0 / 0; the partner
   takes its facing and state 1 / 9 / 3 with the last byte 0 when the fighter's button state is 0x110
   or its new press is the first button, else 1. */
SFA_FUNC(08862164, partner_call_in) {
    gaddr fighter = ARG(0), partner = *W(fighter + F_PARTNER);
    *B(fighter + F_CALLS) = 1;
    *B(fighter + 4) = 1; *B(fighter + 5) = 9; *B(fighter + 6) = 0; *B(fighter + 7) = 0;
    *B(partner + 11) = *B(fighter + 11);
    uint32_t state = (uint32_t)*H(fighter + F_BUTTON_STATE) & 0x3F0;
    uint32_t last = 0;
    if (state != 0x110) {
        ARG(1) = state; ARG(2) = 0x110; f_088679BC(c);
        if (c->r[2] != 1) last = 1;
    }
    *B(partner + 4) = 1; *B(partner + 5) = 9; *B(partner + 6) = 3; *B(partner + 7) = (uint8_t)last;
}

/* (fighter, calling): 1 when the partner may be called in (calling) or is standing by (not calling):
   only in a partners mode with nothing holding the fight (BATTLE + 13, + 14, + 36, GAME + 38), a
   partner there and not gone, and, unless the button state is 0x110 or 0xA0, the first button newly
   pressed. Calling (after 0x08859650): the partner in state - / 0 with one of seven step pairs.
   Standing by: the partner at 9 / 2. */
SFA_FUNC(08866824, partner_may_come) {
    gaddr fighter = ARG(0);
    int32_t calling = (int8_t)ARG(1);
    if (!partners_mode() || S8(BATTLE + 36) != 0 || S8(BATTLE + 13) != 0 || S8(BATTLE + 14) != 0
        || S8(GAME + 38) != 0) { RETURN(0); return; }
    gaddr partner = *W(fighter + F_PARTNER);
    if (partner == 0 || S16(partner + F_HEALTH) == -1) { RETURN(0); return; }
    if (calling != 0) { ARG(0) = fighter; f_08859650(c); }
    uint32_t state = (uint32_t)*H(fighter + F_BUTTON_STATE) & 0x3F0;
    if (state != 0x110 && state != 0xA0) {
        ARG(0) = fighter; f_088679BC(c);
        if (c->r[2] == 0) { RETURN(0); return; }
    }
    uint32_t a = *B(partner + 6), b = *B(partner + 7), answer;
    if (calling == 0) answer = *B(partner + 5) == 9 && a == 2;
    else answer = *B(partner + 5) == 0
                  && ((a == 0 && (b == 1 || b == 2)) || (a == 1 && (b == 1 || b == 3))
                      || (a == 2 && b == 1) || (a == 4 && (b == 0 || b == 1)));
    RETURN(answer);
}

#define FIGHTERS_BY_FLAG 0x08A17F88u  /* the four fighters, a pointer each */
#define F_FLAGGED      594            /* s8: a bit per fighter */

/* (fighter): of the fighters flagged in its +594, the last one not hidden (+117 bit 7), or its opponent
   when that comes first; 0 for none. a0 is left as the opponent. */
SFA_FUNC(088D4144, fighter_flagged_other) {
    gaddr fighter = ARG(0), opponent = *W(fighter + 92);
    int32_t flags = S8(fighter + F_FLAGGED);
    gaddr found = 0;
    for (uint32_t n = 0; n < 4; n++) {
        if (!(flags & (1 << n))) continue;
        gaddr other = *W(FIGHTERS_BY_FLAG + (n << 2));
        if (*B(other + 117) & 0x80) continue;
        found = other;
        if (other == opponent) break;
    }
    ARG(0) = opponent;
    RETURN(found);
}


/* Two fighters made partners (+1168 each other's): `cpu` played by the computer (and started at 1 / 9 /
   0 / 0), `person` not. */
static void make_partners(gaddr a, gaddr b, gaddr person, gaddr cpu) {
    *W(a + F_PARTNER) = b;
    *W(b + F_PARTNER) = a;
    *B(person + 373) = 0; *B(cpu + 373) = 1;
    *B(cpu + 4) = 1; *B(cpu + 5) = 9; *B(cpu + 6) = 0; *B(cpu + 7) = 0;
}

/* The partners of a fight of two against one, by the line-up: 1 and 2 the two partners (the second
   the computer's); 3 the two players, the computer's the first when GAME + 53 is 2, else the second. */
SFA_FUNC(08825588, pair_partners_set) {
    int32_t lineup = S16(BATTLE + 56);
    if (lineup == 1 || lineup == 2) make_partners(fighter_at(2), fighter_at(3), fighter_at(2), fighter_at(3));
    else if (lineup == 3) {
        if (S8(GAME + 53) == 2) make_partners(fighter_at(0), fighter_at(1), fighter_at(1), fighter_at(0));
        else make_partners(fighter_at(0), fighter_at(1), fighter_at(0), fighter_at(1));
    }
}

/* ---- the partners' frame ------------------------------------------------------------------------ */

void f_08825F50(Cpu *c);   /* (battle, pair): the wait to come back */
void f_08825D84(Cpu *c);   /* (battle, fighter): the check for one going down */

#define PAIR_STATE     0x095179E0u
#define B_LAYOUT_56    56            /* s16 */
#define B_KIND_79      79

/* (-, battle): with a line-up (+56), in the kinds 7 and 10 the wait to come back and the check for a
   partner going down: fighter 2 and, outside kind 10, fighter 3. */
SFA_FUNC(08825C08, partners_frame) {
    gaddr battle = ARG(1);
    if (S16(battle + B_LAYOUT_56) == 0) return;
    int32_t kind = S8(battle + B_KIND_79);
    if (kind != 7 && kind != 0xA) return;
    ARG(0) = battle; ARG(1) = PAIR_STATE; f_08825F50(c);
    ARG(0) = battle; ARG(1) = fighter_at(2); f_08825D84(c);
    if (S8(battle + B_KIND_79) != 0xA) { ARG(0) = battle; ARG(1) = fighter_at(3); f_08825D84(c); }
}

/* ---- the two-on-one fight's partners at a round's start ---- */

#define P_SECOND_ON    15            /* s8: the second partner comes in */
#define P_WAIT_1       16            /* s16 */
#define P_WAIT_2       18            /* s16 */
#define F_MARKED_413   413
#define F_HIDDEN_1     1

void f_08824AA0(Cpu *c);   /* (game, battle): the partners' round goes on */
void f_08861724(Cpu *c);   /* (fighter, n): animation n of its third list */

/* (game, battle): the partners at a round's start. Without the second partner both are marked, the
   battle's +107 and the two waits cleared, and the round goes on. With it: the first time (GAME + 8)
   only fighter 3 is marked and fighter 2 hidden, with the battle's +15 and GAME + 72, +43 and +125
   cleared; afterwards fighter 2 starts down and out (state 1.6.0.-1, 0x100 up, no life, animation
   0x1B), the first wait 60, the battle's +107 = 1, and the round goes on. */
SFA_FUNC(08824AC8, partners_round_start) {
    gaddr game = ARG(0), battle = ARG(1);
    gaddr second = fighter_at(2), fourth = fighter_at(3);
    c->r[9] = PAIR_STATE; c->r[8] = 1; ARG(3) = second;
    if (S8(PAIR_STATE + P_SECOND_ON) == 0) {
        *B(second + F_MARKED_413) = 1; *B(fourth + F_MARKED_413) = 1;
        ARG(2) = fourth;
        *B(battle + 107) = 0;
        *H(PAIR_STATE + P_WAIT_2) = 0; *H(PAIR_STATE + P_WAIT_1) = 0;
        f_08824AA0(c);
        return;
    }
    if (*H(game + 8) == 0) {
        *B(battle + 15) = 0;
        uint16_t n = *H(game + 8);
        *B(game + 72) = 0; *B(game + 43) = 0; *B(game + 125) = 0;
        *H(game + 8) = (uint16_t)(n + 1);
        *B(second + F_MARKED_413) = 0; *B(fourth + F_MARKED_413) = 1;
        *B(second + F_HIDDEN_1) = 0;
        return;
    }
    *B(second + 4) = 1; *B(second + 5) = 6; *B(second + 6) = 0; *B(second + 7) = 0xFF;
    *B(second + 599) = 1;
    *B(second + 562) = 0; *B(second + 560) = 0; *B(second + 561) = 0; *B(second + 126) = 0;
    *B(second + 579) = 1; *B(second + 671) = 1; *B(second + 591) = 0;
    *B(second + 772) = 8;
    *H(second + 22) = 0x100;
    *H(second + F_HEALTH) = 0xFFFF;
    ARG(2) = second;
    ARG(0) = second; ARG(1) = 0x1B; f_08861724(c);
    *H(PAIR_STATE + P_WAIT_1) = 0x3C;
    *B(battle + 107) = 1;
    ARG(0) = game; ARG(1) = battle; f_08824AA0(c);
}

/* ---- a partner's wait before coming back ---- */

#define G_DOWN_107     107           /* s8: a bit for each partner that is down */
#define G_WAITS_ON     109

void f_08825E6C(Cpu *c);   /* (game, which): the partner comes back */

static void comes_back(Cpu *c, gaddr game, uint32_t which) { ARG(0) = game; ARG(1) = which; f_08825E6C(c); }

/* (game, battle): the partners that are down. Both: the one with the shorter wait comes back. One:
   without waits it comes back at once, else once its wait has counted down. */
SFA_FUNC(08825F50, partner_wait) {
    gaddr game = ARG(0), battle = ARG(1);
    int32_t down = S8(game + G_DOWN_107);
    if (down == 3) { comes_back(c, game, S16(battle + 18) < S16(battle + 16) ? 1 : 0); return; }
    if (down == 0) return;
    int32_t which = (int8_t)(down >> 1);
    if (S8(game + G_WAITS_ON) == 0) { comes_back(c, game, (uint32_t)which); return; }
    gaddr wait = battle + 16 + (uint32_t)(which * 2);
    int32_t left = S16(wait) - 1;
    *H(wait) = (uint16_t)left;
    if ((int16_t)left < 0) comes_back(c, game, (uint32_t)which);
}


/* (obj): its step (+8, a half-word) one up once the +372 of all four records at 0x092E3EA0, 0x092E4338,
 * 0x092E47D0 and 0x092E4C68 are clear. */
SFA_FUNC(08824E74, next_when_four_372_clear) {
    ARG(1) = *B(0x092E3EA0u + 372);
    ARG(3) = *B(0x092E47D0u + 372);
    c->r[8] = *B(0x092E4C68u + 372);
    ARG(2) = *B(0x092E4338u + 372);
    ARG(3) |= c->r[8];
    ARG(1) |= ARG(2);
    ARG(1) = ARG(3) | ARG(1);
    if (ARG(1) != 0) return;
    ARG(1) = *H(ARG(0) + 8) + 1u;
    *H(ARG(0) + 8) = (uint16_t)ARG(1);
}



void f_088679BC(Cpu *c);

/* (fighter): its partner (+1168) gets +270 = 1 and step 1, 9, 0, 0 (+4..+7), it takes the partner's
 * facing (+11), and goes to step 1, 9, 3, 0 when bits 4..9 of its +760 are 0x110 or 0x088679BC answers
 * 1, else to step 1, 9, 3, 1 (s0..s4 kept, 0x30 frame). */
SFA_FUNC(08862210, partner_step_1_9_by_79bc) {
    c->r[29] -= 0x30;
    c->r[5] = *W(ARG(0) + 1168);
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = 1;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = 1;
    *B(c->r[5] + 270) = 1;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 9;
    *B(c->r[5] + 4) = 1;
    *B(c->r[5] + 5) = 9;
    *B(c->r[5] + 6) = 0;
    *B(c->r[5] + 7) = 0;
    c->r[6] = *H(ARG(0) + 760);
    c->r[5] = *B(c->r[5] + 11);
    *W(c->r[29] + 20) = c->r[17];
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[6] &= 0x3F0;
    c->r[5] = 0x110;
    c->r[17] = 3;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    int last = 1;
    if (c->r[6] != c->r[5]) {
        ARG(0) = c->r[16]; f_088679BC(c);
        last = c->r[2] == c->r[20];
    }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 9;
    *B(c->r[16] + 6) = 3;
    *B(c->r[16] + 7) = last ? 0 : 1;
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_08809BE4(Cpu *c);
void f_08824AA0(Cpu *c);

/* A sound (a0) played (0x08809BE4), then fn (a0, a1) with the caller's two arguments. */
static void sound_then(Cpu *c, uint32_t snd, uint32_t b1, void (*fn)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = c->r[5];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = snd; c->r[31] = b1; f_08809BE4(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17];
    c->r[31] = b2; fn(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a, b): sound 0x96, then 0x08824AA0 (a, b). */
SFA_FUNC(08824D34, sound96_then_4aa0_a) { sound_then(c, 0x96, 0x08824D54u, f_08824AA0, 0x08824D60u); }

/* (a, b): sound 0x96, then 0x08824AA0 (a, b) (a second caller). */
SFA_FUNC(08824EE8, sound96_then_4aa0_b) { sound_then(c, 0x96, 0x08824F08u, f_08824AA0, 0x08824F14u); }



void f_08824AA0(Cpu *c);
void f_0887C6E4(Cpu *c);

/* (menu, side): the page (+8) on, the side unready (+15 / +72 / +43); the chosen side's record
 * (0x092E3EA0, or 0x092E4338 with +57 odd) takes character 0x15 on the other with +386 cleared and
 * both +415 -1 unless it already has +411 bit 5 (0x08824AA0); the side's +66 from the 0x08A0F508
 * table by its character, sound 0x10A unless that is -1 (0x08824AA0). */
SFA_FUNC(08824DA8, side_pick_char) {
    c->r[29] -= 0x20;
    c->r[6] = *H(ARG(0) + 8) + 1;
    *H(ARG(0) + 8) = (uint16_t)c->r[6];
    *B(c->r[5] + 15) = 0;
    *B(ARG(0) + 72) = 0;
    c->r[8] = 0x092E3EA0u;
    c->r[9] = (uint32_t)S8(ARG(0) + 57);
    c->r[6] = 0x092E0000u;
    c->r[7] = c->r[8];
    *B(ARG(0) + 43) = 0;
    c->r[9] &= 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] += 0x4338;
    if (c->r[9] == 0) { c->r[7] = c->r[6]; c->r[6] = c->r[8]; }
    c->r[8] = (uint32_t)S8(c->r[7] + 411);
    c->r[9] = c->r[8] & 0x20;
    c->r[8] |= 0x20;
    if (c->r[9] != 0) { f_08824AA0(c); }
    else {
        *B(c->r[7] + 411) = (uint8_t)c->r[8];
        c->r[8] = 0x15;
        *B(c->r[6] + 338) = (uint8_t)c->r[8];
        c->r[8] = 0xFFFFFFFFu;
        *B(c->r[6] + 386) = 0;
        *B(c->r[6] + 415) = (uint8_t)c->r[8];
        c->r[6] = (uint32_t)S8(c->r[7] + 338);
        *B(c->r[7] + 415) = (uint8_t)c->r[8];
        c->r[7] = 0x08A0F508u;
        c->r[6] += c->r[7];
        c->r[6] = (uint32_t)S8(c->r[6]);
        *B(c->r[5] + 66) = (uint8_t)c->r[6];
        if (c->r[6] == c->r[8]) { f_08824AA0(c); }
        else { ARG(0) = 0x10A; f_0887C6E4(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08824AA0(Cpu *c);
void f_0887C6E4(Cpu *c);

/* (a, b): a's +8 step on and flags cleared; the side picked by a's +57 bit 0 already flagged
 * (+411 bit 5) goes to 0x08824AA0; else it is flagged, +338 0x1E/0x1F, +386 cleared and +415 -1 for
 * it and the two 0x092E47D0/0x092E4C68 slots, b's +66 from the 0x08A0F508 table by +338 and
 * 0x0887C6E4 (0x10A), or 0x08824AA0 when that is -1. */
SFA_FUNC(08824C2C, side_flag_select) {
    c->r[29] -= 0x20;
    c->r[6] = *H(ARG(0) + 8);
    *B(ARG(0) + 72) = 0;
    c->r[6] += 1;
    *H(ARG(0) + 8) = (uint16_t)c->r[6];
    *B(c->r[5] + 15) = 0;
    c->r[6] = (uint32_t)S8(ARG(0) + 57);
    *B(ARG(0) + 43) = 0;
    c->r[10] = 0x092E47D0u;
    c->r[6] &= 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[9] = 0x092E4C68u;
    c->r[8] = c->r[6] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[7] = (uint32_t)S8(c->r[8] + 411);
    c->r[6] = c->r[7] & 0x20;
    {
        int set = c->r[6] != 0;
        c->r[6] = c->r[7] | 0x20;
        if (set) { f_08824AA0(c); goto done; }
    }
    *B(c->r[8] + 411) = (uint8_t)c->r[6];
    c->r[6] = 0x1E;
    *B(c->r[10] + 338) = (uint8_t)c->r[6];
    c->r[6] = 0x1F;
    *B(c->r[9] + 338) = (uint8_t)c->r[6];
    *B(c->r[10] + 386) = 0;
    *B(c->r[9] + 386) = 0;
    c->r[6] = 0xFFFFFFFFu;
    *B(c->r[8] + 415) = (uint8_t)c->r[6];
    *B(c->r[10] + 415) = (uint8_t)c->r[6];
    *B(c->r[9] + 415) = (uint8_t)c->r[6];
    c->r[7] = (uint32_t)S8(c->r[8] + 338);
    c->r[8] = 0x08A0F508u;
    c->r[7] += c->r[8];
    c->r[7] = (uint32_t)S8(c->r[7]);
    *B(c->r[5] + 66) = (uint8_t)c->r[7];
    if (c->r[7] == c->r[6]) { f_08824AA0(c); }
    else { ARG(0) = 0x10A; f_0887C6E4(c); }
done:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088054F0(Cpu *c);
void f_08805564(Cpu *c);
void f_0880A39C(Cpu *c);
void f_08820C94(Cpu *c);
void f_08821FEC(Cpu *c);
void f_088235C0(Cpu *c);
void f_0882362C(Cpu *c);
void f_088859C8(Cpu *c);
void f_088D425C(Cpu *c);

/* What both of the link play's loops clear before they begin. */
static void loop_begin(Cpu *c, uint32_t s0, uint32_t s1, uint32_t ra, uint32_t back) {
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 20) = s1;
    c->r[17] = GAME;
    *B(GAME + 89) = 0;
    *B(GAME + 138) = 0;
    *W(sp + 16) = s0;
    *B(GAME + 135) = 0;
    *W(sp + 24) = ra;
    c->r[16] = BATTLE;
    c->r[31] = back; f_0880A39C(c);
}

/* The other (it never returns either): the same set-up with one more routine; each turn the
   game's count goes up and the frame's routines run, the last of them (0x0882362C) in place of
   the frame's end. A 0x20 frame. */
SFA_FUNC(088D41B0, link_loop_b) {
    loop_begin(c, c->r[16], c->r[17], c->r[31], 0x088D41E0u);
    *B(GAME + 82) = 0; *B(GAME + 81) = 0; *B(GAME + 93) = 0; *B(GAME + 92) = 0;
    ARG(0) = 3; f_08805564(c);
    ARG(0) = 0xFFFFFFFFu;
    *B(GAME + 54) = 0xFF;
    f_08821FEC(c);
    ARG(0) = 1; f_088054F0(c);
    for (;;) {
        ARG(1) = 0xFFFFFFFFu;
        *B(GAME + 36) = 0xFF;
        *B(GAME + 32) = (uint8_t)(*B(GAME + 32) + 1);
        ARG(0) = GAME; ARG(1) = BATTLE; f_088235C0(c);
        f_08820C94(c);
        f_088859C8(c);
        ARG(0) = GAME; ARG(1) = BATTLE; f_088D425C(c);
        ARG(0) = GAME; ARG(1) = BATTLE; f_0882362C(c);
    }
}

#include "../object/step.h"

SFA_FUNC(08824BF8, step_08824BF8) { run_step(c, *H(ARG(0) + 8), 0x08A0E1D8u, 6, 0x08824C20u); }

SFA_FUNC(08824D74, step_08824D74) { run_step(c, *H(ARG(0) + 8), 0x08A0E1E4u, 6, 0x08824D9Cu); }

