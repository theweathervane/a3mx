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
