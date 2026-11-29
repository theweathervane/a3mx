/* How strong the computer plays: each computer fighter's level for the round, and the lot the
 * computers draw.
 *
 * A computer fighter's level (+375) is 31 at its strongest. It comes from the difficulty the
 * battle carries (BATTLE + 46), a table by the game's own settings in some modes, or a fixed 8 for
 * the fighters that are only there to be beaten. The line-up's handicap set-up runs before a round.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08836C80(Cpu *c); void f_08836C3C(Cpu *c); void f_08837300(Cpu *c);
void f_088D5E44(Cpu *c);   /* (): a network battle */
void f_08821368(Cpu *c);   /* (): a random number */
void f_08837238(Cpu *c); void f_08836A3C(Cpu *c); void f_08836E90(Cpu *c); void f_088369AC(Cpu *c);
void f_08837688(Cpu *c); void f_0883680C(Cpu *c); void f_088366D8(Cpu *c); void f_08836AA8(Cpu *c);

#define GAME          0x08E75910u
#define G_45          45
#define G_PLAYERS     57            /* bit 0: player 1 fights, bit 1: player 2; 3: both */
#define G_73          73
#define G_MODE        114
#define G_137         137
#define G_190         190
#define G_191         191

#define BATTLE        0x092E1228u
#define B_ROUND       2             /* s16 */
#define B_FIGHT       20            /* s16 */
#define B_DIFFICULTY  46            /* s16 */
#define B_LAYOUT      56            /* s16: 0 one against one, 1 and 2 two against one, 3 two against fighter 2 */
#define B_KIND        79

#define FIGHTER(n)    (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define F_TAKES_PART  0
#define F_OPPONENT    92
#define F_HANDICAP    314           /* the other side's +432, as the round starts */
#define F_ID          337           /* bit 1: fighters 2 and 3 */
#define F_IS_CPU      373
#define F_LEVEL       375
#define F_432         432
#define F_CPU_LOT     499

#define LEVELS        0x08A0FB48u   /* s16 by a setting */
#define LOT_COUNTS    0x08A0FB88u   /* two bytes for each fight: how many of the 32 lots are 0, and 0x20 */
#define FIGHT_ROWS    0x08A0F9B8u   /* the row for a fight, in battles with a kind */
#define LOTS          0x09524A6Eu   /* the 32 lots drawn from */

#define LEVEL_FULL    0x1F
#define LEVEL_EASY    8

/* (fighter): a computer fighter's level for the round. */
SFA_FUNC(08836C80, fighter_level_set) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) == 0 || *B(fighter + F_TAKES_PART) == 0) return;
    gaddr opponent = *W(fighter + F_OPPONENT);
    int of_the_pair = (S8(fighter + F_ID) & 2) != 0;
    int mode = S8(GAME + G_MODE), layout;
    int level = LEVEL_FULL;

    if (S8(GAME + G_191) != 0) {
        level = (S8(fighter + F_432) != 0 || of_the_pair) ? LEVEL_FULL : LEVEL_EASY;
    } else if (mode == 0x10) {
        if (S16(BATTLE + B_LAYOUT) != 0 && !of_the_pair) level = LEVEL_EASY;
        else level = S16(LEVELS + 2 * (uint32_t)(int32_t)S8(GAME + G_190));
    } else if (mode == 0x12) {
        level = S16(BATTLE + B_DIFFICULTY);
    } else if (mode == 2) {
        level = S16(LEVELS + 2 * (uint32_t)(int32_t)S8(GAME + G_45));
    } else if (CALL2(f_088D5E44, (uint32_t)mode, 0x12) != 0) {
        level = S16(BATTLE + B_DIFFICULTY);
    } else if ((layout = S16(BATTLE + B_LAYOUT)) != 3) {
        /* against an opponent with no handicap: the battle's difficulty, halved for a pair's member
           in the early kinds of battle (not in mode 3) */
        if (S8(opponent + F_HANDICAP) == 0) {
            level = S16(BATTLE + B_DIFFICULTY);
            if ((layout == 1 || layout == 2) && S8(GAME + G_MODE) != 3 && S8(BATTLE + B_KIND) < 4) level >>= 1;
        }
    } else if (S8(GAME + G_137) == 0) {
        level = of_the_pair ? S16(BATTLE + B_DIFFICULTY) : LEVEL_EASY;
    } else if (!of_the_pair) {
        level = LEVEL_EASY;
    } else if (S8(opponent + F_HANDICAP) == 0) {
        level = S16(BATTLE + B_DIFFICULTY);
    }
    *B(fighter + F_LEVEL) = (uint8_t)level;
}

/* (): all four fighters' levels. */
SFA_FUNC(08836C3C, fighter_levels_set) {
    for (int n = 0; n < 4; n++) CALL1(f_08836C80, FIGHTER(n));
}

/* (): a round's handicap set-up. Unless both players fight: each of fighters 0 and 1 takes the
   other's +432 as its handicap, the pair (when the layout has one) their own; then the set-up
   functions and the levels. 0x08837688 always runs last. */
SFA_FUNC(088368E8, round_handicaps) {
    int players = S8(GAME + G_PLAYERS);
    if (players != 3) {
        int8_t first = S8(FIGHTER(0) + F_432), second = S8(FIGHTER(1) + F_432);
        *B(FIGHTER(0) + F_HANDICAP) = (uint8_t)second;
        *B(FIGHTER(1) + F_HANDICAP) = (uint8_t)first;
        if (S16(BATTLE + B_LAYOUT) != 0) {
            *B(FIGHTER(2) + F_HANDICAP) = (uint8_t)S8(FIGHTER(2) + F_432);
            *B(FIGHTER(3) + F_HANDICAP) = (uint8_t)S8(FIGHTER(3) + F_432);
        }
        CALL0(f_08837238);
        CALL0(f_08836A3C);
        CALL0(f_08836E90);
        CALL0(f_088369AC);
        CALL0(f_08836C3C);
    }
    CALL0(f_08837688);
}

/* (): the handicap set-up for a new line-up: its own for a layout with a pair, and for two players;
   else the one-player set-up and the levels. */
SFA_FUNC(088365A0, lineup_handicaps) {
    if (S16(BATTLE + B_LAYOUT) != 0) { CALL0(f_0883680C); return; }
    if (S8(GAME + G_PLAYERS) == 3) { CALL0(f_088366D8); return; }
    CALL0(f_08836AA8);
    CALL0(f_08836E90);
    CALL0(f_088369AC);
    CALL0(f_08836C3C);
}

/* Fills `count` lots from `at` (a count below zero fills one, as the PSP code's loop does). */
static gaddr fill_lots(gaddr at, int count, int lot) {
    if (count == 0) return at;
    if (count < 0) count = 1;
    while (count-- > 0) *B(at++) = (uint8_t)lot;
    return at;
}

/* The lot for every computer fighter. */
static void lots_set(int lot) {
    int cpu[4];
    for (int n = 0; n < 4; n++) cpu[n] = S8(FIGHTER(n) + F_IS_CPU) != 0;
    for (int n = 0; n < 4; n++) if (cpu[n]) *B(FIGHTER(n) + F_CPU_LOT) = (uint8_t)lot;
}

/* (): the lot (+499) all the computer fighters share for the round: 0x40 while either player has
   +432 set; else drawn from 32 lots, of which the first few are 0, the next few 0x20 and the rest
   0x40, the two counts by the game's +73, the round (the fourth on count as the third) and the
   fight (the eighth on as the eighth; by FIGHT_ROWS in battles with a kind). Mode 0x12 takes the
   counts by the fight alone. */
SFA_FUNC(08837300, cpu_draw_lots) {
    int lot = 0x40;
    if (S8(FIGHTER(0) + F_432) == 0 && S8(FIGHTER(1) + F_432) == 0) {
        int round = S16(BATTLE + B_ROUND), fight = S16(BATTLE + B_FIGHT);
        if (round > 3) round = 3;
        gaddr counts = LOT_COUNTS + ((uint32_t)(uint16_t)(int16_t)S8(GAME + G_73) << 6) + ((uint32_t)round << 4);
        if (S8(GAME + G_MODE) == 0x12) {
            counts = LOT_COUNTS + ((uint32_t)(fight / 4) << 4);
            fight %= 8;
        } else if (S8(BATTLE + B_KIND) != 0) fight = S8(FIGHT_ROWS + (uint32_t)fight);
        else if (fight > 7) fight = 7;
        counts += (uint32_t)(fight * 2);

        for (uint32_t i = 0; i < 32; i++) *B(LOTS + i) = 0x40;
        gaddr at = fill_lots(LOTS, S8(counts), 0);
        fill_lots(at, S8(counts + 1), 0x20);
        lot = S8(LOTS + (CALL0(f_08821368) & 0x1F));
    }
    lots_set(lot);
}


/* (): the computers' lot by mode: in mode 7 the pair's (0x40, or 0x20 from battle kind 7 on); in
   mode 0x10 0 for all; in a network battle 0x40 for all; while the game's +191, 0x40 for the
   players with +432 and for the pair; otherwise drawn (cpu_draw_lots). */
SFA_FUNC(088374EC, cpu_draw_by_mode) {
    int mode = S8(GAME + G_MODE);
    if (mode == 7) {
        int lot = S8(BATTLE + B_KIND) < 7 ? 0x40 : 0x20;
        *B(FIGHTER(2) + F_CPU_LOT) = (uint8_t)lot;
        *B(FIGHTER(3) + F_CPU_LOT) = (uint8_t)lot;
    } else if (mode == 0x10) {
        lots_set(0);
    } else if (CALL2(f_088D5E44, (uint32_t)mode, 0x092E0000u) != 0) {
        lots_set(0x40);
    } else if (S8(GAME + G_191) != 0) {
        if (S8(FIGHTER(0) + F_432) != 0) *B(FIGHTER(0) + F_CPU_LOT) = 0x40;
        if (S8(FIGHTER(1) + F_432) != 0) *B(FIGHTER(1) + F_CPU_LOT) = 0x40;
        *B(FIGHTER(2) + F_CPU_LOT) = 0x40;
        *B(FIGHTER(3) + F_CPU_LOT) = 0x40;
    } else {
        CALL0(f_08837300);
    }
}

#define TIMED_FIGHTS  0x095179E8u   /* s16: the timed modes' count of fights */
#define TIMED_SLOTS   0x08A0E138u   /* the handicap by count; 0x08A0E137 (s8) shifts the row */
#define F_HEALTH      112           /* s16 */
#define F_114         114           /* s16 */
#define F_420         420           /* s16 */

/* (game, battle, fighter): a computer fighter's handicap in battles of kind 6 and up: its health
   and two more halfwords from the table, by the timed modes' count of fights (50 at most, plus its
   last digit). */
SFA_FUNC(08823ED4, cpu_hit_slot) {
    gaddr battle = ARG(1), fighter = ARG(2);
    if (S8(fighter + F_IS_CPU) == 0) return;
    if (S8(battle + B_KIND) - 6 < 0) return;
    int fights = S16(TIMED_FIGHTS);
    int capped = fights < 51 ? fights : 50;
    int shift = S8(TIMED_SLOTS - 1);
    uint32_t value = *B(TIMED_SLOTS + (uint32_t)(fights % 10 + capped + shift));
    *H(fighter + F_114) = (uint16_t)value;
    *H(fighter + F_HEALTH) = (uint16_t)value;
    *H(fighter + F_420) = (uint16_t)value;
}
