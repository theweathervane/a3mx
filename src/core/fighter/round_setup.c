/* A round's line-up: which of the four fighters take part, and who faces whom.
 *
 * The battle's layout (+56) says how the sides are made up: 0 one against one (fighters 0 and 1),
 * 1 and 2 two against one (fighters 2 and 3 against fighter 0 or 1), 3 two against one the other way
 * (fighters 0 and 1 against fighter 2). A fighter's first byte says whether it takes part, +92 is
 * the fighter it faces, and the battle's +136 / +140 are the two leading fighters.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08823F50(Cpu *c);
void f_08822C4C(Cpu *c);   /* (-, battle) */
void f_08824164(Cpu *c);   /* (opponent, cpu fighter): the computer's set-up against it */
void f_08824114(Cpu *c);   /* (fighter): a team member's set-up */
void f_08824200(Cpu *c);   /* (solo, a, b, flag): the two-against-one set-up */
void f_08823ED4(Cpu *c);   /* (game, battle, fighter): the computer's handicap in the timed modes */
void f_088237DC(Cpu *c);   /* (game, battle): a continued match's line-up */
void f_088D7C4C(Cpu *c);   /* (): whether the computers choose again in a continued match */
void f_088D5E44(Cpu *c);   /* (): a network battle */

#define GAME           0x08E75910u
#define G_53           53
#define G_SIDES        57            /* bit 0 and bit 1: which side the one fighter is on */
#define G_MODE         114
#define G_137          137
#define TIMED          0x095179E0u   /* +8 (s16) counts the timed modes' fights, +15 holds it */

#define B_LAYOUT       56            /* s16 */
#define B_72           72            /* s16 */
#define B_KIND         79
#define B_CONTINUED    90
#define B_106          106           /* a bit for each side whose members are set up again */
#define B_HANDICAPS    109           /* how many handicaps are still to give */
#define B_LEADERS      136           /* two words */
#define B_159          159

#define FIGHTER(n)     (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define F_TAKES_PART   0
#define F_OPPONENT     92
#define F_ID           337
#define F_372          372
#define F_IS_CPU       373
#define F_CPU_LEVEL    376
#define F_CHOICE       386
#define F_415          415
#define F_PAD          775           /* its player slot */

static void set_leaders(gaddr battle, gaddr first, gaddr second) {
    *W(battle + B_LEADERS) = first; *W(battle + B_LEADERS + 4) = second;
}

static void clear_372_415(gaddr fighter) { *B(fighter + F_372) = 0; *B(fighter + F_415) = 0; }

/* A computer fighter's level for the round, from its choice, and its set-up against its opponent. */
static void cpu_chooses(Cpu *c, gaddr fighter, gaddr opponent) {
    if (S8(fighter + F_IS_CPU) <= 0) return;
    *B(fighter + F_CPU_LEVEL) = (uint8_t)((S8(fighter + F_CHOICE) + 1) << 1);
    CALL2(f_08824164, opponent, fighter);
}

/* One handicap of those still to give goes to a fighter, and the timed modes' count goes on. */
static void give_handicap(Cpu *c, gaddr battle, gaddr fighter) {
    *B(battle + B_HANDICAPS) = (uint8_t)(S8(battle + B_HANDICAPS) - 1);
    CALL3(f_08823ED4, GAME, battle, fighter);
    *H(TIMED + 8) = (uint16_t)(S16(TIMED + 8) + 1);
}

/* (game, battle): one against one: fighters 0 and 1 face each other, 2 and 3 are out. Outside mode
   0x10 the computers choose. In the game's mode 7 the handicap count drops, the computer sides get
   theirs, and battles of kind 8 count for the timed modes. */
SFA_FUNC(08823D3C, round_setup_1v1) {
    gaddr game = ARG(0), battle = ARG(1);
    gaddr f0 = FIGHTER(0), f1 = FIGHTER(1), f2 = FIGHTER(2), f3 = FIGHTER(3);
    *H(battle + B_LAYOUT) = 0;
    CALL2(f_08822C4C, 0x092E0000u, battle);
    *B(f0 + F_TAKES_PART) = 1; *B(f1 + F_TAKES_PART) = 1;
    *B(f2 + F_TAKES_PART) = 0; *B(f3 + F_TAKES_PART) = 0;
    clear_372_415(f2); clear_372_415(f3);
    *B(f2 + F_ID) = 2; *B(f2 + 2) = 2; *B(f3 + F_ID) = 3; *B(f3 + 2) = 3;
    *W(f0 + F_OPPONENT) = f1; *W(f1 + F_OPPONENT) = f0;
    set_leaders(battle, f0, f1);
    if (S8(GAME + G_MODE) != 0x10) {
        cpu_chooses(c, f0, f1);
        cpu_chooses(c, f1, f0);
    }
    if (S8(game + G_MODE) != 7) return;
    int left = S8(battle + B_HANDICAPS);
    if (left != 0) *B(battle + B_HANDICAPS) = (uint8_t)(left - 1);
    if (S8(f0 + F_IS_CPU) != 0) CALL3(f_08823ED4, game, battle, f0);
    if (S8(f1 + F_IS_CPU) != 0) CALL3(f_08823ED4, game, battle, f1);
    if (S8(battle + B_KIND) == 8) *H(TIMED + 8) = (uint16_t)(S16(TIMED + 8) + 1);
}

/* (battle, a, b, solo, out): two against one: a and b face solo, solo faces a, and the fourth
   fighter is out. In a plain battle (no kind) the team is set up, except in modes 0xD and 0x13. In a
   battle with a kind, each member is set up again when its side is marked, and gets a handicap
   while any are left (the first only while the timed modes' hold is off). */
SFA_FUNC(08823F50, round_setup_2v1) {
    gaddr battle = ARG(0), a = ARG(1), b = ARG(2), solo = ARG(3), out = ARG(4);
    *B(solo + F_TAKES_PART) = 1;
    *B(out + F_TAKES_PART) = 0;
    int layout = S16(battle + B_LAYOUT);
    if (layout == 1) set_leaders(battle, solo, a);
    if (layout == 2) set_leaders(battle, a, solo);
    *B(out + F_415) = 0; *B(out + F_372) = 0;
    *W(a + F_OPPONENT) = solo; *W(b + F_OPPONENT) = solo; *W(solo + F_OPPONENT) = a;

    if (S8(battle + B_KIND) == 0) {
        int mode = S8(GAME + G_MODE);
        if (mode == 0xD || mode == 0x13) return;
        CALL1(f_08824114, a);
        CALL1(f_08824114, b);
        CALL4(f_08824200, solo, a, b, 0);
        return;
    }
    if (S8(battle + B_106) & (1 << ((uint32_t)S8(a + F_ID) & 1))) CALL1(f_08824114, a);
    if (S8(battle + B_HANDICAPS) != 0 && S8(TIMED + 15) == 0) give_handicap(c, battle, a);
    if (S8(battle + B_106) & (1 << ((uint32_t)S8(b + F_ID) & 1))) CALL1(f_08824114, b);
    if (S8(battle + B_HANDICAPS) != 0) give_handicap(c, battle, b);
    CALL4(f_08824200, solo, a, b, 0);
}

/* Fighters 0 and 1 against fighter 2 (layout 3); fighter 3 is out. */
static void lineup_two_on_fighter_2(Cpu *c, gaddr game, gaddr battle) {
    gaddr f0 = FIGHTER(0), f1 = FIGHTER(1), f2 = FIGHTER(2), f3 = FIGHTER(3);
    *H(battle + B_LAYOUT) = 3;
    *B(f0 + F_TAKES_PART) = 1; *B(f1 + F_TAKES_PART) = 1;
    clear_372_415(f0); clear_372_415(f1); clear_372_415(f2); clear_372_415(f3);
    *B(f3 + F_TAKES_PART) = 0;
    *W(f2 + F_OPPONENT) = f0; *W(f0 + F_OPPONENT) = f2; *W(f1 + F_OPPONENT) = f2;
    if (S8(game + G_SIDES) & 1) set_leaders(battle, f0, f2);
    else { *W(battle + B_LEADERS + 4) = f1; *W(battle + B_LEADERS) = f2; }
    CALL1(f_08824114, f2);
    CALL4(f_08824200, f2, f0, f1, 1);
}

/* The team modes (0xD, 0x13): fighters 2 and 3 against the one the layout names; in a network
   battle (unless the game's +53 bit 2) the first fighter on pad 2 is played by the computer. */
static void lineup_team_mode(Cpu *c, gaddr game, gaddr battle) {
    gaddr f0 = FIGHTER(0), f1 = FIGHTER(1), f2 = FIGHTER(2), f3 = FIGHTER(3);
    if (S16(battle + B_LAYOUT) == 1) CALL5(f_08823F50, battle, f2, f3, f0, f1);
    if (S16(battle + B_LAYOUT) == 2) CALL5(f_08823F50, battle, f2, f3, f1, f0);
    *B(f3 + F_IS_CPU) = 0; *B(f2 + F_IS_CPU) = 0;
    if (CALL0(f_088D5E44) != 0 && (S8(game + G_53) & 4) == 0) {
        for (int n = 0; n < 4; n++)
            if (S8(FIGHTER(n) + F_PAD) == 2) { *B(FIGHTER(n) + F_IS_CPU) = 1; break; }
    }
    for (int n = 3; n >= 0; n--) *B(FIGHTER(n) + F_372) = 0;
    for (int n = 3; n >= 0; n--) *B(FIGHTER(n) + F_415) = 0;
}

/* (game, battle): the round's line-up. A continued match takes its own line-up (the computers
   choosing again when allowed) and then the layout-3 one; so do the battles that are always two on
   fighter 2. The team modes go by the layout already set; any other battle is two against one, the
   one fighter by the game's side bit. */
SFA_FUNC(08829460, round_lineup) {
    gaddr game = ARG(0), battle = ARG(1);
    gaddr f0 = FIGHTER(0), f1 = FIGHTER(1), f2 = FIGHTER(2), f3 = FIGHTER(3);
    *B(f2 + F_ID) = 2; *B(f3 + F_ID) = 3;

    if (S8(battle + B_CONTINUED) != 0) {
        CALL2(f_088237DC, game, battle);
        if (CALL0(f_088D7C4C) != 0) {
            cpu_chooses(c, f0, f1);
            cpu_chooses(c, f1, f0);
        }
        lineup_two_on_fighter_2(c, game, battle);
        return;
    }
    int kind = S8(battle + B_KIND), b159 = S8(battle + B_159);
    if (S8(game + G_137) != 0 && S8(0x09517E00u) == 4) { lineup_two_on_fighter_2(c, game, battle); return; }
    if (b159 == 4 || b159 == 3) { lineup_two_on_fighter_2(c, game, battle); return; }
    if (kind == 4 || kind == 5) {
        *H(battle + B_72) = 0x25;
        lineup_two_on_fighter_2(c, game, battle);
        return;
    }
    if (kind == 0xA) {
        *B(battle + B_HANDICAPS) = (uint8_t)(S8(battle + B_HANDICAPS) - 1);
        lineup_two_on_fighter_2(c, game, battle);
        return;
    }
    int mode = S8(game + G_MODE);
    if (mode == 0xD || mode == 0x13) { lineup_team_mode(c, game, battle); return; }
    if (S8(game + G_SIDES) & 2) {
        *H(battle + B_LAYOUT) = 2;
        CALL5(f_08823F50, battle, f2, f3, f1, f0);
    } else {
        *H(battle + B_LAYOUT) = 1;
        CALL5(f_08823F50, battle, f2, f3, f0, f1);
    }
}
