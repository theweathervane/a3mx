/* Which tune a fight plays.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

int arcadeplus_fight(int fight);         /* extensions/arcadeplus.c: ARCADE MODE+'s fight on the 12-stage ladder as the arcade's 10-fight one (the fight itself outside it) */

void f_08821368(Cpu *c);   /* (): a random number */

#define GAME          0x08E75910u
#define G_53          53
#define G_MODE        114
#define G_NETWORK     146           /* a network session is on */

#define BATTLE        0x092E1228u
#define B_STAGE       0             /* s16 */
#define B_FIGHT       20            /* s16: the fight's number */
#define B_48          48
#define B_LAYOUT      56            /* s16 */
#define B_61          61
#define B_KIND        79

#define FIGHTER(n)    (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define F_CHARACTER   338
#define F_FINAL       430           /* its final fight */

#define TUNES         0x08A22D60u   /* the cue for each tune number */
#define ALTERNATE     0x08A22DBCu   /* a word that flips between the two tunes that take turns */

enum {
    TUNE_STAGE_6_OTHER = 0x14,
    TUNE_ARCADE_NINTH  = 0x17,
    TUNE_STAGE_41      = 0x1D,
    TUNE_EIGHTH_2      = 0x24,
    TUNE_FINAL         = 0x2A,
    TUNE_TURNS         = 0x2B,      /* and 0x2C, by ALTERNATE; also the eighth fight's on stage 10 */
    TUNE_STAGES_37_40  = 0x2C,
    TUNE_MODE_2        = 0x2D,
};

/* how a mode picks its tune */
typedef enum { BY_CHARACTER, BY_STAGE, FIXED, PLAYERS_FINAL, CHARACTER_ONLY, TURNS_IN_KIND_7, TURNS, BY_NETWORK } TuneRule;

static const uint8_t MODE_RULES[18] = {   /* modes 1 to 18; any other mode: BY_CHARACTER */
    BY_STAGE, FIXED, PLAYERS_FINAL, BY_CHARACTER, BY_CHARACTER, CHARACTER_ONLY, TURNS_IN_KIND_7, TURNS, BY_CHARACTER,
    BY_CHARACTER, BY_CHARACTER, BY_NETWORK, BY_STAGE, BY_CHARACTER, TURNS, BY_STAGE, TURNS, BY_STAGE,
};

/* One of the two tunes that take turns. */
static uint32_t next_turn(void) {
    uint32_t turn = *W(ALTERNATE);
    *W(ALTERNATE) = turn ^ 1;
    return (turn + TUNE_TURNS) & 0xFFFF;
}

/* (cue): the fight's tune. A cue above 255 is answered as it is. Otherwise the tune's number comes
   from the mode: the character's own tune (the leading fighter's; character 41 has the stage's), the
   stage's, or a fixed one, with the final fights and a few of the arcade's having theirs; and the
   answer is that tune's cue. */
SFA_FUNC(0887C724, fight_tune) {
    uint32_t cue = ARG(0) & 0xFFFF;
    if (cue & 0xFF00) { RETURN(cue); return; }

    int mode = S8(GAME + G_MODE);
    gaddr fighter = FIGHTER(2);
    if (S16(BATTLE + B_LAYOUT) == 0) fighter = S8(BATTLE + B_48) != 0 ? FIGHTER(0) : FIGHTER(1);
    int character = S8(fighter + F_CHARACTER);
    uint32_t own = character == 0x29 ? (uint16_t)S16(BATTLE + B_STAGE) : (uint16_t)character;
    uint32_t tune = own;

    TuneRule rule = (uint32_t)(mode - 1) < 18u ? (TuneRule)MODE_RULES[mode - 1] : BY_CHARACTER;
    if (rule == BY_NETWORK) rule = S8(GAME + G_NETWORK) != 0 ? BY_STAGE : BY_CHARACTER;
    switch (rule) {
    case BY_STAGE:
        tune = (uint16_t)S16(BATTLE + B_STAGE);
        if (tune >= 37 && tune < 41) tune = TUNE_STAGES_37_40;
        else if (tune == 41) tune = TUNE_STAGE_41;
        else if (tune == 6 && (CALL1(f_08821368, 6) & 1)) tune = TUNE_STAGE_6_OTHER;
        break;
    case FIXED:
        tune = TUNE_MODE_2;
        break;
    case PLAYERS_FINAL:
        if (S8(((S8(GAME + G_53) & 1) ? FIGHTER(1) : FIGHTER(0)) + F_FINAL) != 0) tune = TUNE_FINAL;
        break;
    case TURNS:
        if (S8(fighter + F_FINAL) == 0) tune = next_turn();
        else tune = TUNE_FINAL;
        break;
    case TURNS_IN_KIND_7:
        if (S8(BATTLE + B_KIND) == 7) tune = next_turn();
        else if (S8(fighter + F_FINAL) != 0) tune = TUNE_FINAL;
        break;
    case BY_CHARACTER:
        if (S8(BATTLE + B_61) != 0) break;
        if (S8(fighter + F_FINAL) != 0) { tune = TUNE_FINAL; break; }
        if (mode == 3 || S8(BATTLE + B_KIND) != 0) break;
        {
            int fight = arcadeplus_fight(S16(BATTLE + B_FIGHT)), stage = S16(BATTLE + B_STAGE);
            if (fight == 9 && own == 0) tune = TUNE_ARCADE_NINTH;
            else if (fight == 8 && stage == 10) tune = TUNE_TURNS;
            else if (fight == 8 && stage == 2) tune = TUNE_EIGHTH_2;
        }
        break;
    default:   /* CHARACTER_ONLY */
        break;
    }
    RETURN(*H(TUNES + 2 * tune));
}
