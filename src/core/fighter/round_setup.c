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

void f_089E0038(Cpu *c); void f_089E00B0(Cpu *c); void f_089E0128(Cpu *c);

#define TEAMS          0x0951F950u   /* three team blocks, 152 bytes each: +0 on, +2 */
#define TEAM_SIZE      152

/* (match): the battle's +0 from its +134; the three team blocks on (+2 cleared) through 0x089E0038,
   0x089E00B0 and 0x089E0128 (0x09520000, 0x092E0000, 1); its +33, +37 and +41 = 1. */
SFA_FUNC(089DE9F0, teams_on) {
    gaddr match = ARG(0);
    *H(0x092E1228u) = (uint16_t)S16(match + 134);
    *B(TEAMS) = 1; *B(TEAMS + TEAM_SIZE) = 1; *B(TEAMS + 2 * TEAM_SIZE) = 1;
    ARG(0) = 0x09520000u; ARG(1) = 0x092E0000u; ARG(2) = 1;
    *B(TEAMS + 2) = 0;
    f_089E0038(c);
    *B(TEAMS + TEAM_SIZE + 2) = 0;
    f_089E00B0(c);
    *B(TEAMS + 2 * TEAM_SIZE + 2) = 0;
    f_089E0128(c);
    *B(match + 41) = 1; *B(match + 37) = 1; *B(match + 33) = 1;
}

void f_0887E884(Cpu *c);   /* the round-start object */

/* The round-start object made (0x0887E884), straight through. */
SFA_FUNC(0887E84C, round_object_start_wrap) { f_0887E884(c); }

void f_08822EAC(Cpu *c);   /* (list, n): an object made */
void f_0887EDD8(Cpu *c);   /* (object): the round-start object set up */

#define B_ROUND_OBJECT 84            /* s8: set once the round-start object is made */
#define B_43           43            /* s8 */
#define B_68           68            /* s8 */

/* (owner): once a round, an object of list 6 (by BATTLE + 43) with BATTLE + 43 / + 68 (as +3 / +73),
   the owner and its facing (+78), set up; BATTLE + 84 = -1, + 36 = 0x90, + 96 and the four fighters'
   +590 cleared; 1 then, else 0. */
SFA_FUNC(0887E884, round_object_start) {
    gaddr owner = ARG(0);
    if (S8(0x092E1228u + B_ROUND_OBJECT) != 0) { RETURN(0); return; }
    ARG(0) = 6; ARG(1) = (uint32_t)S8(0x092E1228u + B_43) & 0xFF; f_08822EAC(c);
    gaddr object = c->r[2];
    if (object == 0) { RETURN(0); return; }
    *B(object + 3) = (uint8_t)S8(0x092E1228u + B_43);
    *B(object + 73) = (uint8_t)S8(0x092E1228u + B_68);
    *W(object + 92) = owner;
    *B(object + 78) = *B(owner + 11);
    *B(0x092E1228u + B_ROUND_OBJECT) = 0xFF;
    *B(0x092E1228u + 36) = 0x90;
    *B(0x092E1228u + 96) = 0;
    for (int i = 3; i >= 0; i--) *B(0x092E3EA0u + (uint32_t)i * 0x498u + 590) = 0;
    ARG(0) = object; f_0887EDD8(c);
    RETURN(1);
}

/* ---- the opponents by mode, a fight between two parties ------------------------------------------ */

#include "../select/slot_tables.h"

void f_0882E920(Cpu *c); void f_08830FE4(Cpu *c); void f_0882E5A0(Cpu *c); void f_0882E790(Cpu *c);
void f_08831924(Cpu *c);   /* (fighter, party): its stored blocks */
void f_088303B8(Cpu *c);
void f_08824164(Cpu *c);   /* (fighter 1, fighter 2) */

#define PARTY_1        0x09517A28u   /* a side's party: +0 its size, +1 / +2 the member now, +3 / +6 / +9 / +12 by member */
#define PARTY_2        0x09517A50u
#define PARTY_VITALITY (0x09517A78u + 912)   /* u8: the vitality the side across starts on */
#define F_CHARACTER    338
#define F_CHOICE       386
#define F_376          376
#define F_439          439
#define F_MARKED_413   413
#define F_VITALITY     420           /* u16 */

/* (game, battle): the list of opponents by the battle's kind: 6 the pairs, 7 the random pairs, 8 the
   random ten, below 6 the kind's own table; others none. */
SFA_FUNC(0882EACC, opponents_by_mode) {
    gaddr battle = ARG(1);
    int32_t kind = S8(battle + B_KIND);
    ARG(2) = battle; ARG(3) = battle;
    if (kind == 6) f_0882E920(c);
    else if (kind == 7) f_08830FE4(c);
    else if (kind == 8) f_0882E5A0(c);
    else if (kind < 7) f_0882E790(c);
}

/* A party's first member becomes its side's fighter, and the party starts from it. */
static void first_of_party(gaddr fighter, gaddr party) {
    *B(fighter + F_CHARACTER) = (uint8_t)S8(party + 3);
    *B(fighter + F_CHOICE) = (uint8_t)S8(party + 6);
    *B(fighter + F_376) = (uint8_t)S8(party + 9);
    *B(fighter + F_439) = (uint8_t)S8(party + 12);
    *B(party + 2) = 0; *B(party + 1) = 0;
}

/* (game, battle): a fight between two parties starts: both sides' first fighters with their stored
   blocks, the game's +77 the larger party, both marked (+413). In mode 6, and in mode 0x10 with the
   battle's +159 = 2, both start on full vitality (0x90); else the fighter across from the game's side
   (+53) starts on the kept vitality. Then 0x088303B8 and 0x08824164 with the two fighters. */
SFA_FUNC(088317B4, lists_fight_start) {
    gaddr game = ARG(0), battle = ARG(1);
    gaddr one = fighter_at(0), two = fighter_at(1);
    first_of_party(one, PARTY_1);
    first_of_party(two, PARTY_2);
    ARG(0) = one; ARG(1) = PARTY_1; f_08831924(c);
    ARG(0) = two; ARG(1) = PARTY_2; f_08831924(c);
    int32_t size_2 = S8(PARTY_2), size_1 = S8(PARTY_1);
    *B(game + 77) = (uint8_t)(size_2 < size_1 ? size_1 : size_2);
    *B(one + F_MARKED_413) = 1; *B(two + F_MARKED_413) = 1;
    int32_t mode = S8(game + G_MODE);
    if (mode == 6 || (mode == 0x10 && S8(battle + B_159) == 2)) {
        *H(one + F_VITALITY) = 0x90; *H(two + F_VITALITY) = 0x90;
    } else {
        gaddr across = (S8(game + G_53) & 1) ? two : one;
        *H(across + F_VITALITY) = *B(PARTY_VITALITY);
    }
    ARG(0) = game; ARG(1) = battle; f_088303B8(c);
    ARG(0) = one; ARG(1) = two; f_08824164(c);
}

/* ---- a round's set-up ---------------------------------------------------------------------------- */

void f_08826148(Cpu *c);   /* (battle, out first, out second): the two sides' fighters */
void f_0887C6E4(Cpu *c);   /* (n): the music n */
void f_08836624(Cpu *c); void f_0881DF10(Cpu *c); void f_088379B8(Cpu *c); void f_0880B6CC(Cpu *c);
void f_08828378(Cpu *c);

#define F_WINS         374           /* s8: win marks */
#define F_WIN_MARKS    0x17A         /* the marks, a byte each */
#define F_ONE_WIN_428  428           /* s8: a person needs one win */
#define B_ROUND        2             /* s16 */
#define B_TO_WIN       8             /* s8: wins a side needs */
#define B_DECIDING     63
#define B_LINK_GAME    155
#define ROUND_SCORES   0x09523C9Au   /* four u16 */
#define DECIDING_MUSIC 0x114

/* (fighter, n): its win marks n, each of the first n that is empty marked 4. */
SFA_FUNC(08828378, win_marks_fill) {
    gaddr fighter = ARG(0);
    int32_t n = (int32_t)ARG(1);
    c->r[6] = 4;
    *B(fighter + F_WINS) = (uint8_t)n;
    gaddr mark = fighter + F_WIN_MARKS;
    for (int32_t i = n - 1; i >= 0; i--, mark++) {
        c->r[7] = (uint32_t)S8(mark);
        if (c->r[7] == 0) *B(mark) = 4;
    }
    ARG(1) = mark; ARG(0) = 0xFFFFFFFFu;
}

/* (game, battle): a round set up: the game's step on and a long run of the game's, the battle's and the
   fighters' fields cleared; the two sides' fighters found. Then whether this is the deciding round. In
   the link's game the wins needed are one more than the larger side's, and it is deciding when both
   parties' two counts match (the first round clears both fighters' marks instead). Otherwise each side
   needs the battle's wins, or 1 for a person with +428 (then in the first round the other side's marks
   start one short), and it is deciding when it is the last the two could need. The deciding round sets
   +63 and plays the music 0x114 (and outside the link's game fills every fighter's marks). Then the
   frame's routines. */
SFA_FUNC(08829788, round_setup) {
    gaddr game = ARG(0), battle = ARG(1);
    uint32_t back = c->r[31];   /* the caller's return address comes back as the PSP code leaves it */
    c->r[29] -= 0x40;
    gaddr sides = c->r[29] + 16;   /* where 0x08826148 writes the two sides' fighters */
    *H(game + 10) = 0;
    *H(game + 6) = (uint16_t)(*H(game + 6) + 1);
    *H(game + 8) = 0;
    *B(battle + 14) = 0xFF; *B(battle + 15) = 1;
    *B(game + 43) = 1; *B(game + 72) = 0;
    static const uint8_t cleared[] = { 13, 76, 53, 96, 84, 36, 44, 7, 11, 12, 30, 29, 28, 58, 35, 64, 42, 65, 66 };
    for (unsigned i = 0; i < sizeof cleared; i++) *B(battle + cleared[i]) = 0;
    *H(battle + 38) = 0; *W(battle + 112) = 0; *W(battle + 116) = 0;
    for (int i = 0; i < 4; i++) *H(ROUND_SCORES + 2 * (uint32_t)i) = 0;
    *B(battle + 50) = 0xFF; *B(battle + 51) = 0xFF;
    for (uint32_t side = 0; side < 4; side++) { *B(fighter_at(side) + 237) = 0; *B(fighter_at(side) + 356) = 0; }
    *W(fighter_at(0) + 396) = *W(fighter_at(0) + 352);
    *W(fighter_at(1) + 396) = *W(fighter_at(1) + 352);
    ARG(0) = battle; ARG(1) = sides; ARG(2) = sides + 4; f_08826148(c);
    int32_t round = S16(battle + B_ROUND);
    if (S8(battle + B_LINK_GAME) != 0) {
        int32_t wins_2 = S8(PARTY_2), wins_1 = S8(PARTY_1);
        *B(battle + B_TO_WIN) = (uint8_t)((wins_2 < wins_1 ? wins_1 : wins_2) + 1);
        int deciding = 0;
        if (round == 0) { *B(*W(sides) + F_WINS) = 0; *B(*W(sides + 4) + F_WINS) = 0; }
        else deciding = S8(PARTY_1) == S8(PARTY_1 + 1) && S8(PARTY_2) == S8(PARTY_2 + 1);
        if (deciding) { *B(battle + B_DECIDING) = 0xFF; ARG(0) = DECIDING_MUSIC; f_0887C6E4(c); }
    } else {
        int32_t to_win = S8(battle + B_TO_WIN), need_1 = to_win, need_2 = to_win;
        gaddr first = *W(sides), second = *W(sides + 4);
        if (S8(first + F_IS_CPU) == 0 && S8(first + F_ONE_WIN_428) != 0) {
            need_1 = 1;
            if (round == 0) { *B(second + F_WINS) = (uint8_t)(to_win - 1); round = S16(battle + B_ROUND); second = *W(sides + 4); }
        }
        if (S8(second + F_IS_CPU) == 0 && S8(second + F_ONE_WIN_428) != 0) {
            need_2 = 1;
            if (round == 0) { *B(*W(sides) + F_WINS) = (uint8_t)(S8(battle + B_TO_WIN) - 1); round = S16(battle + B_ROUND); }
        }
        if (need_1 + need_2 - 1 == round) {
            *B(battle + B_DECIDING) = 0xFF;
            ARG(0) = DECIDING_MUSIC; f_0887C6E4(c);
            for (uint32_t side = 0; side < 4; side++) {
                ARG(1) = (uint32_t)(S8(battle + B_TO_WIN) - 1); ARG(0) = fighter_at(side);
                f_08828378(c);
            }
        }
    }
    if (S8(game + 145) == 0) f_08836624(c);
    f_0881DF10(c);
    if (S8(game + 145) == 0) f_088379B8(c);
    f_0880B6CC(c);
    c->r[29] += 0x40;
    c->r[31] = back;
}

/* ---- a fighter's state cleared for a round ---- */

#define F_Y_WORD       20            /* its y, 16.16 */
#define F_FLOOR_RS     132           /* s16 */
#define F_PUSH_RS      268           /* s16 */
#define F_CHARACTER_RS 338
#define F_FACING_RS    11
#define F_TOWARDS_RS   697
#define F_FREEZE_RS    251
#define F_SETTLED      270           /* set where the opponent's states below end */
#define F_STATE_592    592           /* s8: 1 to 2, 3 cleared */
#define F_773          773
#define F_770          770
#define CHARACTER_1C   0x1C          /* keeps two words at +820 / +824 */

/* (fighter): its opponent's +592 / +770 settled (+270 set where they end) and +586 / +587 cleared;
   then its own y on the floor, push-back and some sixty flags and counters cleared, +820 / +824 for
   character 0x1C, facing the opponent, +235 / +502 kept only while a super freezes the screen. */
SFA_FUNC(0886731C, fighter_round_clear) {
    gaddr fighter = ARG(0), opponent = *W(fighter + F_OPPONENT);
    int32_t state = S8(opponent + F_STATE_592);
    if (state != 0) {
        if (S8(opponent + F_773) != 0) *B(opponent + F_SETTLED) = 1;
        else if (state == 3) { *B(opponent + F_STATE_592) = 0; *B(opponent + F_SETTLED) = 1; state = 0; }
        if (state == 1) *B(opponent + F_STATE_592) = 2;
    }
    if (S8(opponent + F_770) != 0) { *B(opponent + F_SETTLED) = 1; *B(opponent + F_770) = 0; *B(opponent + F_STATE_592) = 0; }
    *B(opponent + 587) = 0; *B(opponent + 586) = 0;
    static const uint16_t CLEARED[] = { 542, 541, 537, 239, 237, 698, 73, 773, 1146, 1145, 372, 768, 713, 310,
        260, 606, 693, 604, 538, 691, 671, 596, 234, 770, 592, 689, 539, 281, 282, 591, 559, 647, 595, 588, 575,
        270, 651, 503, 500, 496, 645, 644, 641, 81, 80, 637, 668, 627, 626, 625, 624, 262, 568, 567, 549, 563,
        562, 561, 560, 553, 551, 702 };
    *W(fighter + F_Y_WORD) = (uint32_t)(int32_t)S16(fighter + F_FLOOR_RS) << 16;
    *H(fighter + F_PUSH_RS) = 0;
    for (unsigned i = 0; i < sizeof CLEARED / sizeof CLEARED[0]; i++) *B(fighter + CLEARED[i]) = 0;
    if (S8(fighter + F_CHARACTER_RS) == CHARACTER_1C) { *W(fighter + 824) = 0; *W(fighter + 820) = 0; }
    *B(fighter + 656) = 0;
    *B(fighter + F_FACING_RS) = (uint8_t)S8(fighter + F_TOWARDS_RS);
    if (S8(fighter + F_FREEZE_RS) == 0) *B(fighter + 235) = 0;
    if (S8(opponent + F_FREEZE_RS) == 0) *B(fighter + 502) = 0;
    *B(fighter + 777) = 0;
}

/* ---- a fight's two fighters paired ---- */

#define F_COLOUR_RS    376
#define F_ISM_RS       386

void f_08822C4C(Cpu *c);   /* (): fighters 3 and 4 cleared */
void f_088BE788(Cpu *c);   /* (other, fighter): its colour flipped if both match */

/* A computer's colour from its ISM, flipped if it matches the other's. */
static void cpu_colour(Cpu *c, gaddr fighter, gaddr other) {
    if (S8(fighter + F_IS_CPU) == 0) return;
    *B(fighter + F_COLOUR_RS) = (uint8_t)((S8(fighter + F_ISM_RS) + 1) << 1);
    ARG(0) = other; ARG(1) = fighter; f_088BE788(c);
}

/* (-, battle): one against one: fighters 0 and 1 take part facing each other as the leaders, fighters
   2 and 3 out; a computer's colour by its ISM. */
SFA_FUNC(088BE69C, pair_fighters) {
    gaddr battle = ARG(1);
    *H(battle + B_LAYOUT) = 0;
    f_08822C4C(c);
    *B(fighter_at(0) + F_TAKES_PART) = 1; *B(fighter_at(1) + F_TAKES_PART) = 1;
    *B(fighter_at(2) + F_TAKES_PART) = 0; *B(fighter_at(3) + F_TAKES_PART) = 0;
    clear_372_415(fighter_at(2)); clear_372_415(fighter_at(3));
    *W(fighter_at(0) + F_OPPONENT) = fighter_at(1);
    *W(fighter_at(1) + F_OPPONENT) = fighter_at(0);
    set_leaders(battle, fighter_at(0), fighter_at(1));
    cpu_colour(c, fighter_at(0), fighter_at(1));
    cpu_colour(c, fighter_at(1), fighter_at(0));
}

/* ---- the fighters' routine tables for a fight ---- */

#define ROUTINE_TABLES 0x0951CE68u   /* 0xAA8 bytes a side */
#define ROUTINE_TABLE_SIZE 0xAA8u
#define B_59           59            /* s8: 2 the computers play character 0x15 */
#define F_ROUTINES_RS  416

void f_088D7EA0(Cpu *c);   /* (n): the network's count up (1) or down (0) */
void f_08812F90(Cpu *c);   /* (fighter, fighter, last): the step by the line-up */

/* (): each side's routine table, character 0x15 for the computers when BATTLE + 59 is 2, and the step
   by the line-up, with the network's count up and down around it. */
SFA_FUNC(088288F0, fight_routine_tables) {
    ARG(0) = 1; f_088D7EA0(c);
    if (S8(0x092E1228u + B_59) == 2) {
        if (S8(fighter_at(0) + F_IS_CPU) != 0) *B(fighter_at(0) + F_CHARACTER) = 0x15;
        if (S8(fighter_at(1) + F_IS_CPU) != 0) *B(fighter_at(1) + F_CHARACTER) = 0x15;
    }
    for (uint32_t side = 0; side < 4; side++) *W(fighter_at(side) + F_ROUTINES_RS) = ROUTINE_TABLES + side * ROUTINE_TABLE_SIZE;
    ARG(0) = fighter_at(0); ARG(1) = fighter_at(0); ARG(2) = fighter_at(3);
    f_08812F90(c);
    ARG(0) = 0; f_088D7EA0(c);
}
