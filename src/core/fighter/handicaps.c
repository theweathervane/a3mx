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
#include "../frames.h"
#include "../guest_mem.h"

int arcadeplus_fight(int fight);         /* extensions/arcadeplus.c: ARCADE MODE+'s fight on the 12-stage ladder as the arcade's 10-fight one (the fight itself outside it) */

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
        int round = S16(BATTLE + B_ROUND), fight = arcadeplus_fight(S16(BATTLE + B_FIGHT));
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

/* ---- the CPU levels for a versus fight ---- */

#define F_ROUNDS_374   374           /* s8 */
#define LEVEL_STEPS    0x08A0F9F0u   /* s8 by a random 0 - 15 */
#define ENTRY_LEVELS   0x08A0FA00u   /* by a saved entry's total level */
#define SAVED_ENTRIES  0x09358528u   /* two of 0x354: +0 in use, +4 total level */
#define SAVED_ENTRY_SIZE 0x354

/* (): both levels 0x10, the side behind on +374 raised by a random step; a CPU playing a saved entry
   takes its level from that entry. */
SFA_FUNC(088366D8, cpu_levels_versus) {
    gaddr f0 = FIGHTER(0), f1 = FIGHTER(1);
    *B(f0 + F_LEVEL) = 0x10;
    *B(f1 + F_LEVEL) = 0x10;
    int32_t step = S8(LEVEL_STEPS + (CALL0(f_08821368) & 0xF));
    int16_t ahead = (int16_t)(S8(f0 + F_ROUNDS_374) - S8(f1 + F_ROUNDS_374));
    if (ahead > 0) *B(f1 + F_LEVEL) = (uint8_t)(S8(f1 + F_LEVEL) + step);
    else if (ahead < 0) *B(f0 + F_LEVEL) = (uint8_t)(S8(f0 + F_LEVEL) + step);
    for (uint32_t side = 0; side < 2; side++) {
        gaddr entry = SAVED_ENTRIES + side * SAVED_ENTRY_SIZE, f = FIGHTER(side);
        if (S8(entry) != 0 && S8(f + F_IS_CPU) < 0) *B(f + F_LEVEL) = *B(ENTRY_LEVELS + (*B(entry + 4) & 0x1F)) & 0x1F;
    }
}

/* ---- the CPU levels for a fight, and the character a CPU fights as ---- */

#define CPU_SPEED      0x09524A6Au   /* u16 */
#define F_CHARACTER_338 338          /* s8 */
#define B_66           66
#define G_146          146
#define CH_15       0x15          /* 0x25 counts as this character */
#define CH_25     0x25

void f_0883680C(Cpu *c);   /* (): the CPU levels by the line-up */
void f_088366D8(Cpu *c);   /* (): the CPU levels for a versus fight */
void f_088D5E44(Cpu *c);   /* (): 1 in a network battle */

/* (): the CPU levels for a fight: the CPU's speed 0x280 with GAME +137, else 0x780; then by the line-up
   when there is one, the versus way when both players fight, else 0x10 for each person. */
SFA_FUNC(08836624, cpu_levels_for_fight) {
    *H(CPU_SPEED) = S8(GAME + G_137) != 0 ? 0x280 : 0x780;
    if (S16(BATTLE + B_LAYOUT) != 0) f_0883680C(c);
    else if (S8(GAME + G_PLAYERS) == 3) f_088366D8(c);
    else {
        if (S8(FIGHTER(0) + F_IS_CPU) == 0) *B(FIGHTER(0) + F_LEVEL) = 0x10;
        if (S8(FIGHTER(1) + F_IS_CPU) == 0) *B(FIGHTER(1) + F_LEVEL) = 0x10;
    }
}

/* (fighter, character): the character a CPU fights as (0x25 counts as 0x15). Kept against an opponent of
   0x21 for 0x15 and 0x23 for 0x1E; in mode 0 against 0x28 with a line-up it is 0x21, against 0x29 with
   BATTLE +66 = 1 it is 0. Else, outside a network battle (or one with GAME +146), 0x15 (or any with a
   line-up) becomes 0xA. A person keeps it. */
SFA_FUNC(0889844C, cpu_character_swap) {
    gaddr f = ARG(0);
    uint32_t ch = ARG(1) == CH_25 ? CH_15 : ARG(1);
    RETURN(ch);
    if (S8(f + F_IS_CPU) == 0) return;
    int32_t against = S8(*W(f + F_OPPONENT) + F_CHARACTER_338);
    if (against == 0x21 && ch == CH_15) return;
    if (against == 0x23 && ch == 0x1E) return;
    if (S8(GAME + G_MODE) == 0) {
        if (against == 0x28 && S16(BATTLE + B_LAYOUT) != 0) { RETURN(0x21); return; }
        if (against == 0x29 && S8(BATTLE + B_66) == 1) { RETURN(0); return; }
    }
    f_088D5E44(c);
    int network = RESULT != 0;
    RETURN(ch);
    if (network && S8(GAME + G_146) == 0) return;
    if (ch == CH_15 || S16(BATTLE + B_LAYOUT) != 0) RETURN(0xA);
}


void f_088D5E44(Cpu *c);

/* (tail, a0 a kind, s0 the fighter, s1 its value, s2 the slot, s3 the setup): the fighter's +375 is the
 * round's +46 (kind 0x12, or when 0x088D5E44 holds), the half for the setup's +45 at 0x08A0FB48 (kind 2),
 * else by the round's mode +56 and the slot's +314: half of +46 in modes 1 / 2 with the setup's +114 not
 * 3 and the round's +79 below 4, 8 or +46 in mode 3 by its side and +137, otherwise s1 or +46; then the
 * caller's s0..s4 (+0..+16) and ra (+20) back and its 0x20 frame gone. */
SFA_FUNC(08836D48, value_375_by_mode) {
    ARG(1) = 0x12;
    c->r[20] = 2;
    uint32_t round = 0x092E1228u;
    if (ARG(0) == ARG(1)) {
        ARG(0) = round;
        c->r[17] = (uint32_t)S16(round + 46);
    } else if (ARG(0) == c->r[20]) {
        ARG(0) = (uint32_t)S8(c->r[19] + 45) * 2;
        ARG(1) = 0x08A0FB48u;
        ARG(0) += ARG(1);
        c->r[17] = (uint32_t)S16(ARG(0));
    } else {
        call(c, f_088D5E44, 0x08836D90u);
        ARG(0) = round;
        if (RESULT != 0) {
            c->r[17] = (uint32_t)S16(round + 46);
        } else {
            ARG(1) = (uint32_t)S8(c->r[18] + 314);
            c->r[18] = (uint32_t)S16(round + 56);
            ARG(2) = 3;
            if (ARG(1) == 0 && c->r[18] != ARG(2)) {
                ARG(1) = 1;
                int one = c->r[18] == ARG(1);
                c->r[17] = (uint32_t)S16(round + 46);
                if (one || c->r[18] == c->r[20]) {
                    ARG(1) = (uint32_t)S8(c->r[19] + 114);
                    if (ARG(1) != ARG(2)) {
                        ARG(0) = (int32_t)S8(round + 79) < 4;
                        if (ARG(0) != 0) c->r[17] = (uint32_t)((int32_t)c->r[17] >> 1);
                    }
                }
            } else if (c->r[18] == ARG(2)) {
                ARG(2) = (uint32_t)S8(c->r[16] + 337);
                ARG(3) = (uint32_t)S8(c->r[19] + 137);
                c->r[19] = ARG(2) & 2;
                if (ARG(3) != 0) {
                    if (c->r[19] == 0) c->r[17] = 8;
                    else if (ARG(1) == 0) c->r[17] = (uint32_t)S16(round + 46);
                } else {
                    c->r[17] = c->r[19] != 0 ? (uint32_t)S16(round + 46) : 8;
                }
            }
        }
    }
    *B(c->r[16] + 375) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[20] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);

/* (tail, a0 the level, a2 the counts, a3 the state, t0 the bar, s0, s1, s3, s4 the fighters): the
 * 32-byte bar filled with 0x40, then the two counts at a2 by the level (doubled; from 0x08A0F9B8 with
 * +79, else capped at 7) as zeros and 0x20s from its start; then a 0x08821368 roll & 31 picks a byte at
 * s2 + 6 set into +499 of each fighter with +373; then s0..s4 and ra back from +0 and the 0x20 frame
 * gone. */
SFA_FUNC(088373F4, bar_fill_and_pick_tail) {
    ARG(1) = (uint32_t)S8(ARG(3) + 79);
    int held = ARG(1) != 0;
    ARG(1) = (int32_t)ARG(0) < 8;
    if (held) {
        ARG(0) = (uint32_t)S8(ARG(0) + 0x08A0F9B8u);
        ARG(1) = 0x08A0F9B8u;
    } else if (ARG(1) == 0) {
        ARG(0) = 7;
    }
    ARG(0) += ARG(0);
    ARG(2) += ARG(0);
    ARG(5) = ARG(4);
    ARG(0) = 0x40;
    for (ARG(1) = 0x20; ARG(1) != 0; ARG(1)--) { *B(ARG(5)) = (uint8_t)ARG(0); ARG(5) += 1; }
    ARG(3) = ARG(2) + 1;
    ARG(2) = (uint32_t)S8(ARG(2));
    ARG(0) = ARG(2) - 1;
    if (ARG(2) != 0) {
        ARG(2) = 0;
        do { *B(ARG(4)) = 0; ARG(0) -= 1; ARG(4) += 1; } while ((int32_t)ARG(0) >= 0);
    }
    ARG(3) = (uint32_t)S8(ARG(3));
    int n = ARG(3) != 0;
    ARG(3) -= 1;
    if (n) {
        ARG(0) = 0x20;
        do { *B(ARG(4)) = 0x20; ARG(3) -= 1; ARG(4) += 1; } while ((int32_t)ARG(3) >= 0);
    }
    call(c, f_08821368, 0x08837490u);
    c->r[18] = (uint32_t)S8((RESULT & 0x1F) + c->r[18] + 6);
    ARG(3) = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = (uint32_t)S8(c->r[17] + 373);
    ARG(1) = (uint32_t)S8(c->r[19] + 373);
    ARG(2) = (uint32_t)S8(c->r[20] + 373);
    if (ARG(3) != 0) *B(c->r[16] + 499) = (uint8_t)c->r[18];
    if (ARG(0) != 0) *B(c->r[17] + 499) = (uint8_t)c->r[18];
    if (ARG(1) != 0) *B(c->r[19] + 499) = (uint8_t)c->r[18];
    if (ARG(2) != 0) *B(c->r[20] + 499) = (uint8_t)c->r[18];
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 4 * k);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



/* BATTLE +46 = the s16 at 0x09524A68 / 8. */
SFA_FUNC(088369AC, battle_46_from_09524A68) { *H(BATTLE + 46) = (uint16_t)(S16(0x09524A68u) >> 3); }
