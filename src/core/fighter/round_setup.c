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
#include "../frames.h"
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
    gaddr object = RESULT;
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
    ARG(2) = 4;
    *B(fighter + F_WINS) = (uint8_t)n;
    gaddr mark = fighter + F_WIN_MARKS;
    for (int32_t i = n - 1; i >= 0; i--, mark++) {
        ARG(3) = (uint32_t)S8(mark);
        if (ARG(3) == 0) *B(mark) = 4;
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
    uint32_t back = return_address(c);   /* the caller's return address comes back as the PSP code leaves it */
    frame_alloc(c, 0x40);
    gaddr sides = frame_at(c, 16);   /* where 0x08826148 writes the two sides' fighters */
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
    frame_free(c, 0x40);
    set_return_address(c, back);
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

/* ---- the list of opponents ---- */

#define OPPONENT_COUNTS 0x08A0F22Eu  /* s8 by kind: how many more than one */
#define OPPONENT_STARTS 0x08A0F234u  /* s16 by kind: where its list starts */
#define OPPONENT_LISTS 0x08A0F23Eu
#define NO_CHOICE      0x08A0F2D2u   /* s8 by character: takes no choice */
#define OPPONENTS      0x09517988u
#define OPPONENT_CHOICES 0x095179B0u
#define G_AFTER_29     192

/* (-, battle, choices): the opponents for the kind of fight (from 1): how many (kept at the battle's
   +72) and who from the kind's list, each with its choice (0 for those that take none, else the next
   given; -1 turns characters 4 and 6 into 0x12 and 0x14). Whoever follows character 0x29 is also kept
   at GAME + 192. */
SFA_FUNC(0882EBB0, opponents_list) {
    gaddr battle = ARG(1), choices = ARG(2);
    int32_t kind = (int16_t)(S8(battle + B_KIND) - 1);
    int32_t more = S8(OPPONENT_COUNTS + (uint32_t)kind);
    gaddr list = OPPONENT_LISTS + (uint32_t)(int32_t)S16(OPPONENT_STARTS + (uint32_t)(kind * 2));
    *H(battle + B_72) = (uint16_t)more;
    if (more + 1 > 0) { RETURN(OPPONENTS); c->r[3] = 6; }
    for (int32_t i = 0; i < more + 1; i = (int16_t)(i + 1)) {
        uint32_t character = *B(list++), choice = 0;
        if (S8(NO_CHOICE + character) == 0) {
            choice = *B(choices++);
            if (choice == 0xFF) {
                if (character == 4) character = 0x12;
                if (character == 6) character = 0x14;
            }
        }
        *B(OPPONENTS + (uint32_t)i) = (uint8_t)character;
        *B(OPPONENT_CHOICES + (uint32_t)i) = (uint8_t)choice;
        if (i > 0 && *B(OPPONENTS + (uint32_t)i - 1) == 0x29) *B(GAME + G_AFTER_29) = *B(OPPONENTS + (uint32_t)i);
    }
}

/* ---- three random opponents, and a fighter's stored entry at a round's start ---- */

#define F_CPU_441      441
#define B_STAGE_100    100
#define ENTRY_RECORDS  0x09358528u   /* 0x354 bytes by side */
#define SAVED_RECORDS  0x09519588u   /* six of 0x354 */
#define RECORD_BYTES   0x354u
#define G_EDIT_137     137
#define G_SIDES_53     53

void f_0882F9D0(Cpu *c);   /* (character at, kind at, d, e): a random opponent */
void f_0883021C(Cpu *c);   /* (character): its stage at random */
void f_088D5E44(Cpu *c);   /* (1): a network battle */
void f_08838C88(Cpu *c);   /* (fighter, which): its stored entry started */

static void random_opponent(Cpu *c, gaddr party, uint32_t i) {
    ARG(0) = party + 3 + i; ARG(1) = party + 6 + i;
    ARG(2) = fighter_at(1) + 0x1B6; ARG(3) = fighter_at(1) + 0x495;
    f_0882F9D0(c);
}

/* (): three random opponents for the second side's list (length 2) with fighter 1 the computer: the
   second drawn again while it is the first (sixteen tries at most), the third while it is either of
   the others; the stage at random by the first. */
SFA_FUNC(0882FB0C, random_three) {
    gaddr cpu = fighter_at(1);
    *B(cpu + F_IS_CPU) = 1; *B(cpu + F_CPU_441) = 1;
    *B(PARTY_2) = 2;
    random_opponent(c, PARTY_2, 0);
    uint32_t tries = 0x10;
    do { random_opponent(c, PARTY_2, 1); tries = (tries - 1) & 0xFF; }
    while (tries != 0 && S8(PARTY_2 + 4) == S8(PARTY_2 + 3));
    tries = 0x10;
    do { random_opponent(c, PARTY_2, 2); tries = (tries - 1) & 0xFF; }
    while (tries != 0 && (S8(PARTY_2 + 5) == S8(PARTY_2 + 3) || S8(PARTY_2 + 5) == S8(PARTY_2 + 4)));
    ARG(0) = (uint32_t)(int32_t)S8(PARTY_2 + 3); f_0883021C(c);
    *H(0x092E1228u + B_STAGE_100) = (uint16_t)RESULT;
}

/* (fighter, set): a fighter's stored entry at a round's start. In the edit mode, for a side not
   marked in GAME + 53: choice 2 becomes 0 with +440 and +371 = 2 (+439 for character 10), and in a
   network battle the stored entry is started; a marked side stops here. Then the side's entry record
   cleared, or copied from the saved entry the set picks. */
SFA_FUNC(08831924, stored_block_round_start) {
    gaddr fighter = ARG(0), set = ARG(1);
    int32_t which = S8(set + 1);
    if (S8(GAME + G_EDIT_137) != 0) {
        if ((uint32_t)S8(GAME + G_SIDES_53) & (1u << (S8(fighter + F_ID) & 31))) return;
        if (S8(fighter + F_CHOICE) == 2) {
            *B(fighter + F_CHOICE) = 0;
            *B(fighter + 440) = 1;
            int32_t character = S8(fighter + F_CHARACTER);
            *B(fighter + 371) = 2;
            if (character == 0xA) *B(fighter + 439) = 1;
        }
        ARG(0) = 1; f_088D5E44(c);
        if (RESULT != 0) { ARG(0) = fighter; ARG(1) = (uint32_t)which; f_08838C88(c); }
    }
    gaddr record = ENTRY_RECORDS + (uint32_t)(S8(fighter + F_ID) * RECORD_BYTES);
    int32_t pick = S8(set + (uint32_t)which + 18);
    if (pick == 0) { for (uint32_t i = 0; i < RECORD_BYTES; i++) *B(record + i) = 0; return; }
    gaddr saved = SAVED_RECORDS + (uint32_t)((pick - 1) * RECORD_BYTES);
    for (uint32_t i = 0; i < RECORD_BYTES; i += 4) *W(record + i) = *W(saved + i);
}

/* ---- lists of opponents: at random, from the kind's table, in pairs and in random pairs ---- */

#define RUN_COUNT      0x095179E0u   /* a word: fights so far in the run */
#define LIST_ENTRIES   0x095179F8u   /* four bytes each: +1, the characters at +2 / +3 */
#define B_RANDOM_33    33
#define B_RANDOM_34    34
#define B_RANDOM_80    80
#define B_OUR_SIDE     48
#define B_LIST_AT      20            /* s16 */
#define RANDOM_10_SHIFT 0x08B01F38u
#define RANDOM_PAIRS_SHIFT 0x08B01F48u
#define PLACE_RULES    0x08A0F1EEu
#define KIND_CHOICES   0x08A0EE08u   /* ten by +34's low three bits */
#define PAIR_LIST      0x08A0F1F5u   /* nineteen of (character, character, choice) */
#define PAIR_COUNTS    0x08A0F414u   /* s8 by +33's low three bits */
#define PAIR_FIRSTS    0x08A0F41Cu   /* three bytes by pick */
#define PAIR_RULES_EARLY 0x08A0F408u
#define PAIR_RULES_LATE 0x08A0F40Fu
#define CHARACTERS_N   0x2A

void f_08836538(Cpu *c);   /* (n): the run's start */
void f_08821368(Cpu *c);   /* (): a random number */
void f_0882F024(Cpu *c);   /* (character, place, rules): allowed there */
void f_0882EB74(Cpu *c);   /* (character, choice): the character for the choice */
void f_08831A78(Cpu *c);   /* (battle, character): the fight set up */
void f_08830384(Cpu *c);   /* (character, fighter): held back */
void f_089F3430(Cpu *c);   /* (to, from, n): copied */

static uint32_t random_byte(Cpu *c) { f_08821368(c); return RESULT; }

/* A random choice: -1, 0 or 1. */
static uint8_t random_choice(Cpu *c) { random_byte(c); DIV(c, RESULT, 3); return (uint8_t)(c->hi - 1); }

/* A random character the place's rules allow, made right for the choice. */
static uint32_t random_for_place(Cpu *c, uint32_t place, gaddr rules, gaddr choice_at) {
    uint32_t character;
    do {
        random_byte(c);
        DIV(c, RESULT, CHARACTERS_N);
        character = c->hi & 0xFF;
        ARG(0) = character; ARG(1) = place; ARG(2) = rules; f_0882F024(c);
    } while (RESULT == 0);
    ARG(0) = character; ARG(1) = *B(choice_at); f_0882EB74(c);
    return RESULT;
}

/* At a run's start (no fights yet): its start, and the battle's three random bytes. */
static void run_start(Cpu *c, gaddr battle, uint32_t a0) {
    ARG(0) = a0; f_08836538(c);
    *B(battle + B_RANDOM_33) = (uint8_t)random_byte(c);
    *B(battle + B_RANDOM_34) = (uint8_t)random_byte(c);
    *B(battle + B_RANDOM_80) = (uint8_t)random_byte(c);
}

/* (-, battle): ten random opponents (+72 = 9), each a random choice and a random character its place
   allows; the first, every 50 fights, character 0x24 or 10 by chance with choice 0. Then the fight
   set up. */
SFA_FUNC(0882E5A0, random_ten) {
    gaddr battle = ARG(1);
    if (*W(RUN_COUNT) == 0) {
        run_start(c, battle, LIST_ENTRIES);
        *W(RANDOM_10_SHIFT) = ((uint32_t)S8(battle + B_RANDOM_80) & 0xF) << 3;
    }
    *H(battle + B_72) = 9;
    for (int32_t i = 0; i < 10; i = (int16_t)(i + 1)) {
        uint32_t fights = *W(RUN_COUNT);
        DIV(c, fights, 0x32);
        gaddr how = OPPONENT_CHOICES + (uint32_t)i, who = OPPONENTS + (uint32_t)i;
        gaddr entry = LIST_ENTRIES + ((uint32_t)i << 2);
        if ((c->hi | (uint32_t)i) == 0 && fights != 0) {
            *B(how) = 0;
            uint32_t character = (random_byte(c) & 1) != 0 ? 0x24 : 0xA;
            *B(who) = (uint8_t)character;
            *B(entry + 2) = (uint8_t)character;
            continue;
        }
        *B(how) = random_choice(c);
        *B(who) = (uint8_t)random_for_place(c, (uint32_t)i & 0xFF, PLACE_RULES, how);
        *B(entry + 2) = *B(who);
    }
    ARG(0) = battle; ARG(1) = 0; f_08831A78(c);
}

/* (game, battle): the kind's list of opponents (with the ten choices +34 picks), then the first
   fight: in kinds 4 and 5 fighters 0 and 1 share +400 / +404 and the opponent is fighter 2, else the
   fighter across from GAME + 57's side. The first on the list not held back (up to its length) is
   kept and becomes the opponent's character and choice; then the fight set up. */
SFA_FUNC(0882E790, list_first_fight) {
    gaddr game = ARG(0), battle = ARG(1);
    uint32_t pick = (uint32_t)S8(battle + B_RANDOM_34) & 7;
    ARG(0) = game; ARG(1) = battle; ARG(2) = KIND_CHOICES + ((pick * 10) & 0xFF); f_0882EBB0(c);
    int32_t kind = S8(battle + B_KIND);
    gaddr us, them;
    if (kind == 4 || kind == 5) {
        gaddr a = fighter_at(0), b = fighter_at(1);
        uint32_t w = *W(a + 400) | *W(b + 400);
        uint16_t h = (uint16_t)(S16(a + 404) | S16(b + 404));
        *W(b + 400) = w; *W(a + 400) = w; *H(b + 404) = h; *H(a + 404) = h;
        us = a; them = fighter_at(2);
    } else if (S8(game + G_SIDES) & 1) { us = fighter_at(0); them = fighter_at(1); }
    else { us = fighter_at(1); them = fighter_at(0); }
    *B(battle + B_OUR_SIDE) = (uint8_t)S8(us + F_ID);
    int32_t at = 0;
    uint32_t character;
    for (;;) {
        character = *B(OPPONENTS + (uint32_t)at);
        if (S16(battle + B_72) < at) break;
        ARG(0) = (uint32_t)(int32_t)(int16_t)character; ARG(1) = us; f_08830384(c);
        if (RESULT == 0) break;
        at = (int16_t)(at + 1);
    }
    *H(battle + B_LIST_AT) = (uint16_t)at;
    *B(them + F_CHARACTER) = (uint8_t)character;
    *B(them + F_CHOICE) = *B(OPPONENT_CHOICES + (uint32_t)at);
    ARG(0) = battle; ARG(1) = (uint32_t)(int32_t)S8(them + F_CHARACTER); f_08831A78(c);
}

/* (game, battle): nineteen pairs of opponents (+72 = 0x12) from the pairs' list, copied to the stack:
   two characters and a choice (-2 a random one), the characters made right for the choice; our side
   by GAME + 57, fighters 2 and 3 the pair at the list's place; then the fight set up. */
SFA_FUNC(0882E920, list_of_pairs) {
    gaddr game = ARG(0), battle = ARG(1);
    frame_alloc(c, 0x80);
    gaddr copy = frame_at(c, 0x10);
    ARG(0) = copy; ARG(1) = PAIR_LIST; ARG(2) = 0x39; f_089F3430(c);
    *H(battle + B_72) = 0x12;
    for (int32_t i = 0; i < 19; i = (int16_t)(i + 1)) {
        gaddr pair = copy + (uint32_t)i * 3;
        uint32_t first = *B(pair), second = *B(pair + 1);
        int32_t choice = S8(pair + 2);
        if (choice == -2) choice = (int8_t)random_choice(c);
        *B(OPPONENT_CHOICES + (uint32_t)i) = (uint8_t)choice;
        gaddr entry = LIST_ENTRIES + ((uint32_t)i << 2);
        ARG(0) = first; ARG(1) = (uint32_t)choice & 0xFF; f_0882EB74(c);
        *B(entry + 2) = (uint8_t)RESULT;
        ARG(0) = second; ARG(1) = (uint32_t)choice & 0xFF; f_0882EB74(c);
        *B(entry + 3) = (uint8_t)RESULT;
    }
    gaddr mine = (S8(game + G_SIDES) & 1) ? fighter_at(0) : fighter_at(1);
    uint32_t place = (uint32_t)(int32_t)S16(battle + B_LIST_AT);
    *B(battle + B_OUR_SIDE) = (uint8_t)S8(mine + F_ID);
    gaddr entry = LIST_ENTRIES + (place << 2);
    *B(fighter_at(2) + F_CHARACTER) = (uint8_t)S8(entry + 2);
    *B(fighter_at(2) + F_CHOICE) = *B(OPPONENT_CHOICES + place);
    *B(fighter_at(3) + F_CHARACTER) = (uint8_t)S8(entry + 3);
    *B(fighter_at(3) + F_CHOICE) = *B(OPPONENT_CHOICES + place);
    ARG(3) = fighter_at(2); c->r[8] = fighter_at(3);
    ARG(0) = battle; ARG(1) = (uint32_t)(int32_t)S8(fighter_at(2) + F_CHARACTER); f_08831A78(c);
    frame_free(c, 0x80);
}

/* (-, battle): random pairs of opponents. At a run's start its start and the random bytes. +33 picks
   how many pairs and each entry's first byte; each pair gets a random choice and two random
   characters for its two places (the early rules below 100 fights, then the late), the entry's +1 set
   one time in sixteen, and the fight set up after each. */
SFA_FUNC(08830FE4, random_pairs) {
    gaddr battle = ARG(1);
    if (*W(RUN_COUNT) == 0) {
        run_start(c, battle, 0);
        *W(RANDOM_PAIRS_SHIFT) = ((uint32_t)S8(battle + B_RANDOM_80) & 3) << 5;
    }
    uint32_t pick = (uint32_t)S8(battle + B_RANDOM_33) & 7;
    int32_t pairs = S8(PAIR_COUNTS + pick);
    for (int32_t j = 0; j < pairs; j = (int16_t)(j + 1))
        *B(LIST_ENTRIES + ((uint32_t)j << 2)) = (uint8_t)S8(PAIR_FIRSTS + pick * 3 + (uint32_t)j);
    *H(battle + B_72) = (uint16_t)(pairs - 1);
    for (int32_t i = 0; i < pairs; i = (int16_t)(i + 1)) {
        uint8_t choice = random_choice(c);
        gaddr how = OPPONENT_CHOICES + (uint32_t)i, entry = LIST_ENTRIES + ((uint32_t)i << 2);
        gaddr who = OPPONENTS + (uint32_t)(i * 2);
        gaddr rules = (int32_t)*W(RUN_COUNT) < 100 ? PAIR_RULES_EARLY : PAIR_RULES_LATE;
        *B(how) = choice;
        *B(who) = (uint8_t)random_for_place(c, (uint32_t)(i * 2) & 0xFF, rules, how);
        *B(entry + 2) = *B(who);
        *B(who + 1) = (uint8_t)random_for_place(c, (uint32_t)(i * 2 + 1) & 0xFF, rules, how);
        *B(entry + 3) = *B(who + 1);
        *B(entry + 1) = (random_byte(c) & 0xF) == 0 ? 1 : 0;
        ARG(0) = battle; ARG(1) = 0; f_08831A78(c);
    }
}

/* (): the computers' levels by the line-up: 1 fighter 0 at 0x18, 2 and 3 by the growing value / 8; 2
   fighter 1 at 0x18 and the same; 3 fighters 0 and 1 at 8, 2 by it. */
#define F_CPU_LEVEL_RS 375
SFA_FUNC(0883680C, cpu_levels_by_layout) {
    int32_t layout = S16(0x092E1228u + B_LAYOUT);
    uint8_t v = (uint8_t)(((int32_t)S16(0x09524A68u) >> 3) & 0x1F);
    if (layout == 1) { *B(fighter_at(0) + F_CPU_LEVEL_RS) = 0x18; *B(fighter_at(3) + F_CPU_LEVEL_RS) = v; *B(fighter_at(2) + F_CPU_LEVEL_RS) = v; }
    else if (layout == 2) { *B(fighter_at(1) + F_CPU_LEVEL_RS) = 0x18; *B(fighter_at(3) + F_CPU_LEVEL_RS) = v; *B(fighter_at(2) + F_CPU_LEVEL_RS) = v; }
    else if (layout == 3) { *B(fighter_at(0) + F_CPU_LEVEL_RS) = 8; *B(fighter_at(1) + F_CPU_LEVEL_RS) = 8; *B(fighter_at(2) + F_CPU_LEVEL_RS) = v; }
}


void f_0882F354(Cpu *c);
void f_0882FC2C(Cpu *c);
void f_08830384(Cpu *c);

/* (a, b): the round's sides (x 0x092E3EA0, y 0x092E4338, swapped by a's +57/+41/b's +49): with a's
 * +114 8 y takes x's +386/+450 and both their +338 stance is mirrored (4/0x12 and 6/0x14 by
 * +386's sign); the +400/+404 flags shared; 0x0882F354 on +114 8 or 0xF; b's +20 the first of
 * the 0x09517988 picks that 0x08830384 refuses (up to b's +72), the third side 0x092E47D0's +338
 * and +386 from it and 0x095179B0, then 0x0882FC2C (a, b, x). */
SFA_FUNC(08831318, round_sides_pick) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, ARG(1));
    ARG(0) = 0x092E3EA0u;
    t1 = set_reg(c, R_T1, (uint32_t)S8(s0 + 57));
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 32, 4);
    gaddr s2 = set_s(c, 2, ARG(0));
    ARG(2) = 3;
    t0 = set_reg(c, R_T0, (uint32_t)S8(s0 + 114));
    ARG(3) = 8;
    ARG(1) = 0x092E4338u;
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 36, 5);
    frame_keep_ra(c, 40);
    gaddr s4 = set_s(c, 4, 0x09517988u);
    if (t1 == ARG(2)) {
        t1 = set_reg(c, R_T1, ARG(2));
        ARG(2) = (uint32_t)S8(s0 + 41);
        int other = ARG(2) != t1;
        ARG(2) &= 0x1;
        int swap;
        if (!other) {
            ARG(2) = (uint32_t)S8(s1 + 49);
            swap = ARG(2) == 0;
        } else {
            swap = ARG(2) != 0;
        }
        if (swap) { s2 = set_s(c, 2, ARG(1)); ARG(1) = ARG(0); }
    }
    if (t0 == ARG(3)) {
        ARG(0) = (uint32_t)S8(s2 + 386);
        *B(ARG(1) + 386) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(s2 + 450);
        *B(ARG(1) + 450) = (uint8_t)ARG(0);
        ARG(2) = (uint32_t)S8(s2 + 386);
        {
            int fwd = (int32_t)ARG(2) >= 0;
            ARG(0) = (uint32_t)S8(s2 + 338);
            t0 = set_reg(c, R_T0, fwd ? 0x12 : 4);
            ARG(2) = fwd ? 0x14 : 6;
            if (ARG(0) == t0) {
                ARG(0) = fwd ? 4 : 0x12;
                *B(s2 + 338) = (uint8_t)ARG(0);
                ARG(0) = (uint32_t)S8(s2 + 338);
            }
            int eq = ARG(0) == ARG(2);
            ARG(0) = fwd ? 6 : 0x14;
            if (eq) *B(s2 + 338) = (uint8_t)ARG(0);
        }
        ARG(0) = (uint32_t)S8(ARG(1) + 386);
        {
            int fwd = (int32_t)ARG(0) >= 0;
            ARG(2) = (uint32_t)S8(ARG(1) + 338);
            t0 = set_reg(c, R_T0, fwd ? 0x12 : 4);
            ARG(0) = fwd ? 0x14 : 6;
            if (ARG(2) == t0) {
                ARG(2) = fwd ? 4 : 0x12;
                *B(ARG(1) + 338) = (uint8_t)ARG(2);
                ARG(2) = (uint32_t)S8(ARG(1) + 338);
            }
            int eq = ARG(2) == ARG(0);
            ARG(0) = fwd ? 6 : 0x14;
            if (eq) *B(ARG(1) + 338) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = *W(s2 + 400);
    ARG(2) = *W(ARG(1) + 400);
    ARG(0) |= ARG(2);
    *W(ARG(1) + 400) = ARG(0);
    *W(s2 + 400) = ARG(0);
    ARG(0) = (uint32_t)S16(s2 + 404);
    ARG(2) = (uint32_t)S16(ARG(1) + 404);
    ARG(0) |= ARG(2);
    *H(ARG(1) + 404) = (uint16_t)ARG(0);
    *H(s2 + 404) = (uint16_t)ARG(0);
    ARG(1) = (uint32_t)S8(s0 + 114);
    ARG(0) = s0;
    if (ARG(1) == ARG(3) || (ARG(0) = 0xF, ARG(1) == ARG(0))) {
        ARG(0) = s0;
        ARG(1) = s1; call(c, f_0882F354, 0x088314BCu);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    }
    ARG(0) = (uint32_t)S16(s1 + 72);
    gaddr s3 = set_s(c, 3, 0);
    ARG(0) = (int32_t)ARG(0) < 0;
    gaddr s5 = set_s(c, 5, s4);
    if (ARG(0) != 0) {
        *H(s1 + 20) = (uint16_t)s3;
    } else {
        for (;;) {
            ARG(0) = *B(s5);
            ARG(1) = s2; call(c, f_08830384, 0x088314DCu);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
            if (RESULT == 0) { *H(s1 + 20) = (uint16_t)s3; break; }
            ARG(0) = (uint32_t)S16(s1 + 72);
            s3 = set_s(c, 3, s3 + (1));
            ARG(0) = (int32_t)ARG(0) < (int32_t)s3;
            s5 = set_s(c, 5, s3 + s4);
            if (ARG(0) != 0) { *H(s1 + 20) = (uint16_t)s3; break; }
        }
    }
    ARG(0) = *B(s5);
    ARG(1) = 0x092E47D0u;
    *B(ARG(1) + 338) = (uint8_t)ARG(0);
    ARG(0) = *B(s3 + 0x095179B0u);
    ARG(3) = (uint32_t)S8(ARG(1) + 338);
    *B(ARG(1) + 386) = (uint8_t)ARG(0);
    ARG(0) = s0;
    ARG(1) = s1;
    ARG(2) = s2; call(c, f_0882FC2C, 0x08831534u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_s(c, 36, 5);
    frame_take_ra(c, 40);
    frame_free(c, 0x30);
}



/* (fighter, other): when they are the same character, or 0x15 and 0x25 either way round, and their
   +376 are equal, the other's +376 flips. */
SFA_FUNC(088BE788, flip_376_if_same) {
    gaddr a = ARG(0), b = ARG(1);
    uint32_t ca = *B(a + 338), cb = *B(b + 338);
    if (!(ca == cb || (ca == 0x15 && cb == 0x25) || (ca == 0x25 && cb == 0x15))) return;
    int8_t mine = S8(a + 376), theirs = S8(b + 376);
    if (mine == theirs) *B(b + 376) = (uint8_t)(theirs ^ 1);
}

