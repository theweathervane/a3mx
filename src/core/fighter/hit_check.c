/* A hit, from the boxes touching to the fighter that takes it.
 *
 * In the order a hit goes through them:
 *   - the box tests: may this attack touch that fighter at all, and do its hit box and the fighter's
 *     three hurt boxes overlap (hit_try, hit_hurtboxes, hit_boxes);
 *   - two hits meeting (hit_clash), and a hit landing (hit_land_full, hit_land): the defender's
 *     reaction, its state, the damage, the sparks and the score;
 *   - throws, which skip the boxes (throw_land, throw_hold_land, throw_hit);
 *   - the check an attack makes on its opponent's health once its damage is in (hit_check), and the
 *     knock-out that follows (hit_apply, hit_start).
 *
 * The hit being worked on is in the record at 0x09358410 (HIT): its two fighters, the damage, and a
 * few flags the steps leave for each other. Several of these functions answer nothing of their own:
 * what the PSP code leaves as the result is whatever the last function called answered, and that is
 * kept by calling the same functions in the same order.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

void f_088261E0(Cpu *c); void f_08826260(Cpu *c); void f_0882A410(Cpu *c); void f_0887260C(Cpu *c);
void f_08872570(Cpu *c); void f_0886B6C4(Cpu *c); void f_08875B58(Cpu *c); void f_0886B2DC(Cpu *c);
void f_08875594(Cpu *c); void f_08870A24(Cpu *c); void f_08873850(Cpu *c); void f_08873570(Cpu *c);
void f_08875090(Cpu *c);

void f_088262C0(Cpu *c);   /* (game, battle): the sides that are down, by the layout */
void f_088726EC(Cpu *c);   /* (object, fighter, hit) */
void f_0887E84C(Cpu *c);   /* (fighter): the round's object for a knock-out */
void f_08871358(Cpu *c);   /* (defender, hit): the defender takes the hit */
void f_088711F0(Cpu *c);   /* (attacker, defender, hit): the defender is sent flying */
void f_0887335C(Cpu *c);   /* (defender): the combo count */
void f_0887DD64(Cpu *c);   /* (attacker, defender, hit): the hit's effect */
void f_08872B54(Cpu *c);   /* (attacker, defender, hit, value): the damage of a hit */
void f_08873094(Cpu *c);   /* (hit, value): scaled by the damage setting */
void f_08872F68(Cpu *c);   /* (attacker, defender, hit, value): by both fighters' attack and defence */
void f_08872540(Cpu *c);   /* (defender, value): halved for some defenders */
void f_08872D20(Cpu *c);   /* (defender, hit, value): a throw's damage */
void f_088729C4(Cpu *c);   /* (attacker, defender, hit): takes the damage (HIT_DAMAGE) off the health */
void f_088734B4(Cpu *c);   /* (defender, hit): the score */
void f_088748FC(Cpu *c);   /* (defender): the first knock-out of the round */
void f_08870AF8(Cpu *c);   /* (attacker, defender, hit): the defender's reaction takes the hit over */
void f_08874C90(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887C408(Cpu *c); void f_08872368(Cpu *c);
void f_088758E8(Cpu *c);   /* (defender, reaction, hit's +21): whether the defender catches it */
void f_08871AC4(Cpu *c); void f_08821368(Cpu *c); void f_088724C0(Cpu *c); void f_088721B8(Cpu *c);
void f_08872410(Cpu *c); void f_0887223C(Cpu *c); void f_08875DBC(Cpu *c); void f_0887347C(Cpu *c);
void f_08874CDC(Cpu *c); void f_08873728(Cpu *c); void f_08872080(Cpu *c); void f_0886B4D4(Cpu *c);
void f_0886CA2C(Cpu *c); void f_08861A14(Cpu *c);

#define GAME          0x08E75910u
#define G_BUSY        38
#define G_53          53
#define G_57          57
#define G_MODE        114            /* 2, 0xD and 0x12 have rules of their own here */
#define G_137         137
#define CPU_FLAGS     0x0950FF6Eu    /* a bit a fighter, and bit 7: by chance */

#define BATTLE        0x092E1228u
#define B_BUSY        13             /* two bytes */
#define B_KO_PICTURE  43
#define B_LAYOUT      56             /* s16: 0 one against one, 1 to 3 the team layouts */
#define B_KO_FIGHTER  64
#define B_79          79
#define B_109         109

#define FIGHTER(n)    (0x092E3EA0u + (uint32_t)(n) * 0x498u)

/* a fighter (an attack that is an object has the same fields where they are used here) */
#define F_COUNT       0              /* objects: counts their hits */
#define F_KIND        2
#define F_STATE       4              /* four bytes */
#define F_IS_OBJECT   8              /* a projectile or other object (2: one that does not count hits) */
#define F_FACING      11
#define F_X           18             /* s16 */
#define F_Y           22             /* s16 */
#define F_AIRBORNE    80
#define F_OPPONENT    92
#define F_HEALTH      112            /* s16; below zero: knocked out */
#define F_REACTION    117            /* how it takes the hit; 0xFF: a throw's */
#define F_ATTACK_SLOT 122            /* which of the defender's per-attack bytes this attack uses */
#define F_HURT_BOXES  208            /* three tables of 8-byte boxes */
#define F_HITS        224            /* the attack's hit records, 32 bytes each */
#define F_HURT_NOW    256            /* which box of each table is live (0: none) */
#define F_HIT_TAKEN   272            /* the hit record that touched it */
#define F_HIT_BY      276            /* and whose it was */
#define F_FRAME       296            /* the animation frame's data: +1 its hit record, +5 its reaction */
#define F_ARMOUR      308
#define F_ID          337            /* 0..3 */
#define F_CHARACTER   338
#define F_CHOICE      386
#define F_HITS_SEEN   0x23A          /* by attack slot: the last hit taken from it */
#define F_HIT_COUNTS  0x270          /* by attack slot */
#define F_TOUCHED     195            /* a bit for each hurt box the attack overlaps */

/* a hit record */
#define H_DAMAGE      8
#define H_SEEN_AS     14
#define H_18          18
#define H_KO_PICTURE  23
#define H_CLASS       25             /* high nibble its kind, low its strength, for two hits meeting */
#define CLASH_ODDS    0x08A220FAu    /* by a random 0..7: the strength gaps that still trade */
#define OBJECT_SIDES  0x08B0267Eu    /* by the two fighters' ids */

/* the hit being worked on */
#define HIT           0x09358410u
#define HIT_PAIR      16             /* two words: a copy of the two below, for a clash */
#define HIT_ATTACKER  24
#define HIT_DEFENDER  28
#define HIT_DAMAGE    32             /* s16 */
#define HIT_IS_THROW  36             /* s16 */
#define HIT_BLOCKED   44
#define HIT_TAKEN_OVER 45            /* a reaction took the hit over */
#define HIT_46        46
#define HIT_CAUGHT    72
#define HIT_PARTNERS  81             /* by layout */

static int16_t health(gaddr fighter) { return S16(fighter + F_HEALTH); }
static uint8_t reaction_of(gaddr fighter) { return *B(*W(fighter + F_FRAME) + 5); }
static uint32_t id_bit(gaddr fighter) { return 1u << ((uint32_t)S8(fighter + F_ID) & 31); }

static void set_state(gaddr fighter, int a, int b, int d, int e) {
    *B(fighter + F_STATE) = (uint8_t)a; *B(fighter + F_STATE + 1) = (uint8_t)b;
    *B(fighter + F_STATE + 2) = (uint8_t)d; *B(fighter + F_STATE + 3) = (uint8_t)e;
}

static void set_pair(gaddr attacker, gaddr defender) {
    *W(HIT + HIT_ATTACKER) = attacker; *W(HIT + HIT_DEFENDER) = defender;
}

static int fight_is_busy(void) {
    return (S8(BATTLE + B_BUSY) | S8(BATTLE + B_BUSY + 1) | S8(GAME + G_BUSY)) != 0;
}

/* ---- which sides are down ----------------------------------------------------------------- */

/* (game, battle): in mode 0x12, one against one: bit 0 when fighter 1 is down, bit 1 when fighter 0
   is; both down counts as one of them only. */
SFA_FUNC(08826260, hit_side_12) {
    gaddr game = ARG(0), battle = ARG(1);
    uint32_t down = 0;
    if (S16(battle + B_LAYOUT) == 0) {
        if (health(FIGHTER(1)) < 0) down = 1;
        if (health(FIGHTER(0)) < 0) down += 2;
        if (down == 3) down = S8(game + G_53) == 2 ? 1 : 2;
    }
    RETURN(down);
}

/* (game, battle): the same by the layout, for a battle with +79 set: bit 0 for the far side (not
   with +109), bit 1 for the near side. */
SFA_FUNC(0882A410, hit_side) {
    gaddr game = ARG(0), battle = ARG(1);
    int far_counts = S8(battle + B_109) == 0;
    int16_t h0 = health(FIGHTER(0)), h1 = health(FIGHTER(1)), h2 = health(FIGHTER(2)), h3 = health(FIGHTER(3));
    uint32_t down = 0;
    switch (S16(battle + B_LAYOUT)) {
    case 0:
        if (S8(battle + B_79) == 7) {
            int swapped = (S8(game + G_57) & 2) != 0;
            if (far_counts && (swapped ? h0 : h1) < 0) down = 1;
            if ((swapped ? h1 : h0) < 0) down |= 2;
        } else {
            if (h1 < 0) down = 1;
            if (h0 < 0) down |= 2;
        }
        break;
    case 1:
        if (far_counts && h2 < 0 && h3 < 0) down = 1;
        if (h0 < 0) down |= 2;
        break;
    case 2:
        if (far_counts && h2 < 0 && h3 < 0) down = 1;
        if (h1 < 0) down |= 2;
        break;
    case 3:
        if (far_counts && h2 < 0) down = 1;
        if (S8(game + G_137) == 0 ? (h0 < 0 && h1 < 0) : (h0 < 0 || h1 < 0)) down += 2;
        break;
    }
    RETURN(down);
}

/* (game, battle): which sides are down, by whichever of the three rules applies. */
SFA_FUNC(088261E0, hit_sides) {
    gaddr game = ARG(0), battle = ARG(1);
    if (S8(game + G_MODE) == 0x12) RETURN(CALL2(f_08826260, game, battle));
    else if (S8(battle + B_79) != 0) RETURN(CALL2(f_0882A410, game, battle));
    else RETURN(CALL3(f_088262C0, game, battle, battle));
}

/* ---- a knock-out -------------------------------------------------------------------------- */

/* (fighter, hit): when a side is down: the battle notes who (the hit's attacker) and which
   knock-out picture: the hit's own on the ground (mirrored by the facing for the ones with bit 7),
   picture 9 in the air (the attacker's +366 drops by 0x48, not below 0). */
SFA_FUNC(0887260C, hit_apply) {
    gaddr fighter = ARG(0), hit = ARG(1);
    if (CALL2(f_088261E0, GAME, BATTLE) == 0) return;
    gaddr attacker = *W(HIT + HIT_ATTACKER);
    *B(BATTLE + B_KO_FIGHTER) = (uint8_t)S8(attacker + F_ID);
    CALL3(f_088726EC, fighter, attacker, hit);
    uint32_t picture;
    if (S8(fighter + F_AIRBORNE) == 0) {
        picture = *B(hit + H_KO_PICTURE);
        if (picture == 0) return;
        if (picture & 0x80) {
            picture &= 0x7F;
            if (*B(fighter + F_FACING) == 0) picture = (picture ^ 1) & 0xFF;
        }
        picture -= 1;
    } else {
        int16_t left = (int16_t)(S16(attacker + 366) - 0x48);
        *H(attacker + 366) = (uint16_t)(left < 0 ? 0 : left);
        picture = 9;
    }
    *B(BATTLE + B_KO_PICTURE) = (uint8_t)picture;
    CALL1(f_0887E84C, attacker);
}

/* (attacker, defender, hit): the defender starts its knock-out: its health and +114 at -1, state
   1 / 1 / 0 / 0, hit_apply, then it takes the hit (sent flying when a reaction caught it). */
SFA_FUNC(08872570, hit_start) {
    gaddr attacker = ARG(0), defender = ARG(1), hit = ARG(2);
    *H(defender + 114) = 0xFFFF;
    *H(defender + F_HEALTH) = 0xFFFF;
    *B(defender + 590) = 0;
    set_state(defender, 1, 1, 0, 0);
    CALL2(f_0887260C, attacker, hit);
    if (*B(HIT + HIT_CAUGHT) == 0) CALL2(f_08871358, defender, hit);
    else CALL3(f_088711F0, attacker, defender, hit);
}

/* (fighter, hit number, quick): an attack's damage on its opponent, and whether that knocked it
   out. Unless `quick`, the combo count and the hit's effect first. While the fight is busy nothing
   more happens. The damage is the hit's, through the damage rules; health gone below zero is a
   knock-out (in mode 2 it is put back to 0 instead): 1. */
SFA_FUNC(0886B6C4, hit_check) {
    gaddr fighter = ARG(0);
    uint32_t number = ARG(1), quick = ARG(2);
    gaddr opponent = *W(fighter + F_OPPONENT);
    gaddr hit = *W(fighter + F_HITS) + (number << 5);
    *B(HIT + HIT_CAUGHT) = 0;
    set_pair(fighter, opponent);
    if (quick == 0) {
        CALL1(f_0887335C, opponent);
        CALL3(f_0887DD64, fighter, opponent, hit);
    }
    if (fight_is_busy()) { RETURN(0); return; }

    *H(HIT + HIT_DAMAGE) = 0;
    int32_t damage = S8(hit + H_DAMAGE);
    if (damage != 0) damage = (int8_t)CALL4(f_08872B54, fighter, opponent, hit, (uint32_t)damage);
    if (S8(GAME + G_137) != 0 && S8(fighter + 373) != 0)
        damage = (int8_t)CALL4(f_08873094, hit, (uint32_t)damage, 0, (uint32_t)damage);
    damage = (int8_t)CALL4(f_08872F68, fighter, opponent, hit, (uint32_t)damage);
    *H(HIT + HIT_DAMAGE) = (uint16_t)damage;
    CALL3(f_088729C4, fighter, opponent, hit);
    CALL2(f_088734B4, opponent, hit);

    if (health(opponent) >= 0) { RETURN(0); return; }
    if (S8(GAME + G_MODE) == 2) { *H(opponent + F_HEALTH) = 0; RETURN(0); return; }
    *H(opponent + F_HEALTH) = 0xFFFF;
    *B(opponent + 698) = 1;
    CALL1(f_088748FC, opponent);
    set_pair(fighter, opponent);
    CALL2(f_0887260C, fighter, hit);
    RETURN(1);
}

/* (fighter, hit number) */
SFA_FUNC(0886B68C, hit_check_full)  { RETURN(CALL3(f_0886B6C4, ARG(0), ARG(1), 0)); }
SFA_FUNC(0886B6A8, hit_check_quick) { RETURN(CALL3(f_0886B6C4, ARG(0), ARG(1), 1)); }

/* ---- throws ------------------------------------------------------------------------------- */

/* A throw's damage when the defender is in a throw's reaction and the attacker's rule (+790) is none
   of 1, 2, 4, 5: a quarter, an eighth or a sixteenth by the two fighters' choices, at least 1, then
   tripled or doubled by the attacker's +792. */
static int32_t throw_scaled(gaddr attacker, gaddr defender, int32_t value) {
    int choices = S8(attacker + F_CHOICE) + S8(defender + F_CHOICE) + 2;
    uint32_t flags = *W(attacker + 792);
    value >>= (choices == 0 || choices == 1) ? 2 : choices == 2 ? 3 : 4;
    if (value == 0) value = 1;
    if (flags & 0x10000) value *= 3;
    else if (flags & 0x1000) value *= 2;
    return value;
}

/* (thrower, defender, hit): the damage of a throw, or of a hit that landed, on the pair in HIT. Not
   while the fight is busy, nor on a defender already down. A defender in a throw's reaction takes no
   damage from a hit without +18, with its +792 bit 3, or under the attacker's rules 1 and 5. Health
   gone below zero starts the knock-out (mode 2: back to 0). In mode 0xD a team's partner may be
   called in (+690). */
SFA_FUNC(08875B58, throw_hit) {
    gaddr thrower = ARG(0), defender = ARG(1), hit = ARG(2);
    gaddr attacker = *W(HIT + HIT_ATTACKER);
    if (fight_is_busy() || health(defender) < 0) return;
    *H(HIT + HIT_DAMAGE) = 0;
    *H(HIT + HIT_IS_THROW) = 1;

    uint32_t value = *B(hit + H_DAMAGE);
    int no_damage = 0;
    if (value != 0) {
        uint32_t damage = CALL4(f_08872B54, thrower, defender, hit, value);
        int32_t x = (int32_t)CALL2(f_08872540, defender, damage);
        int scaled = 0;
        if (*B(defender + F_REACTION) == 0xFF) {
            int rule = S8(attacker + 790);
            if (*B(hit + H_18) == 0 || (*W(defender + 792) & 8) || rule == 1 || rule == 5) no_damage = 1;
            else scaled = rule != 2 && rule != 4;
        }
        if (!no_damage) {
            if (scaled) x = throw_scaled(attacker, defender, x);
            value = CALL3(f_08872D20, defender, hit, (uint32_t)x);
        }
    }
    if (!no_damage) {
        *H(HIT + HIT_DAMAGE) = (uint16_t)CALL4(f_08872F68, attacker, defender, hit, value);
        CALL3(f_088729C4, attacker, defender, hit);
    }

    int mode = S8(GAME + G_MODE);
    if (health(defender) < 0) {
        if (mode == 2) *H(defender + F_HEALTH) = 0;
        else CALL3(f_08872570, thrower, defender, hit);
    } else if (mode == 0xD) {
        int layout = S16(BATTLE + B_LAYOUT);
        if ((layout == 1 || layout == 2) && *B(thrower + F_IS_OBJECT) == 0 && (S8(defender + F_ID) & 2) == 0
            && *B(defender + F_REACTION) != 0xFF && S8(defender + 135) == 0
            && S8(HIT + HIT_PARTNERS + (uint32_t)layout) != 0)
            *B(thrower + 690) = 0x18;
    }
}

/* (thrower, defender, hit number): a throw lands. The defender goes to state 1 / 1 / 0 / 0 with the
   hit's reaction, the thrower gains meter (not from state 8), the throw's damage and score follow,
   and the defender's stun and recovery timers are set. A defender still held is marked as the
   thrower's (characters from 38 on) and the battle told (+356 = 6). */
SFA_FUNC(0886B2DC, throw_land) {
    gaddr thrower = ARG(0), defender = ARG(1);
    gaddr hit = *W(thrower + F_HITS) + (ARG(2) << 5);
    *B(HIT + HIT_CAUGHT) = 0;
    set_pair(thrower, defender);
    set_state(defender, 1, 1, 0, 0);
    *B(defender + 655) = *B(hit + 10);
    *B(defender + 119) = *B(hit + 9);
    *B(defender + F_REACTION) = *B(hit + 13);
    *B(defender + 283) = *B(hit + 28);
    *B(defender + F_FACING) = (uint8_t)(*B(defender + F_FACING) & 0xFD);
    *B(defender + 538) = 1;
    if (*B(thrower + F_STATE + 2) != 8) CALL2(f_0886CA2C, thrower, 1);
    if (*B(hit + H_18) != 0) *B(defender + 698) = 1;
    CALL3(f_088721B8, thrower, defender, hit);
    CALL3(f_08875B58, thrower, defender, hit);
    CALL2(f_088734B4, defender, hit);
    *B(thrower + 135) = 0; *B(defender + 135) = 0;
    *B(defender + 579) = 0; *B(defender + 572) = 0; *B(defender + 637) = 0;
    *B(defender + 555) = 0x5A;
    *B(defender + 586) = (uint8_t)(*B(hit + 27) + 0x18);
    *B(defender + 587) = (uint8_t)(S8(defender + 586) >> 2);
    CALL2(f_08872080, defender, hit);
    *B(defender + 568) = 0xFF;
    *B(thrower + 634) = 0x1E; *B(defender + 634) = 0x1E;
    if (health(defender) < 0) *B(defender + 698) = 1;
    if (S8(defender + 698) != 0) return;
    if (S8(thrower + F_CHARACTER) >= 38) *B(defender + 1145) = (uint8_t)id_bit(thrower);
    *B(CALL1(f_0886B4D4, thrower) + 356) = 6;
}

/* (thrower, hit number): a throw lands on the opponent. */
SFA_FUNC(0886B144, throw_land_opp) {
    gaddr thrower = ARG(0);
    RETURN(CALL3(f_0886B2DC, thrower, *W(thrower + F_OPPONENT), ARG(1)));
}

/* (thrower, hit number): a hold lands on the opponent: it goes to state 1 / 1 / 1 / 1 in reaction
   0x20, takes the throw's damage, and the thrower starts its holding animation (0x1B, 2). */
SFA_FUNC(0886B164, throw_hold_land) {
    gaddr thrower = ARG(0);
    gaddr held = *W(thrower + F_OPPONENT);
    gaddr hit = *W(thrower + F_HITS) + (ARG(1) << 5);
    *B(HIT + HIT_CAUGHT) = 0;
    set_pair(thrower, held);
    set_state(held, 1, 1, 1, 1);
    *B(held + 116) = 7; *B(held + F_REACTION) = 0x20; *B(held + 538) = 1; *B(held + 73) = 0;
    *B(thrower + 634) = 0x1E; *B(held + 634) = 0x1E;
    *H(held + 82) = 0x40; *B(held + 568) = 0xFF; *B(held + 555) = 0x5A;
    CALL3(f_08875B58, thrower, held, hit);
    CALL2(f_088734B4, held, hit);
    *B(thrower + 135) = 0; *B(held + 135) = 0; *B(held + 579) = 0; *B(held + 572) = 0;
    *B(held + 134) = *B(thrower + F_FACING);
    CALL3(f_08861A14, thrower, 0x1B, 2);
}

/* ---- a hit lands -------------------------------------------------------------------------- */

/* In mode 2 a computer defender may block the hit after all: its bit in CPU_FLAGS, by chance when
   bit 7 is set there too, and only without +126 or with +703. */
static void cpu_late_block(Cpu *c, gaddr defender) {
    uint32_t flags = *B(CPU_FLAGS);
    if (S8(GAME + G_MODE) != 2 || (flags & id_bit(defender)) == 0) return;
    if ((flags & 0x80) && (CALL1(f_08821368, flags & 0x80) & 0x80) == 0) return;
    if (S8(defender + 126) != 0 && S8(defender + 703) == 0) return;
    *B(defender + 588) = 1;
    *B(HIT + HIT_BLOCKED) = 1;
    *B(defender + 575) = 1;
}

/* (attacker, defender, hit): the defender takes the hit. Its reaction (4 to 0x7F) may take the hit
   over. Otherwise the hit is noted by attack slot, a stun or a standing hit state is broken, the
   hit's reaction and timers are copied to the defender, and it goes to state 1 / 1 / 0 / 0. A
   defender that catches the hit (a reaction, unless +816) takes it as a throw's; else it may block
   late, and is sent flying unless a thrower holds it. */
SFA_FUNC(08875594, hit_land) {
    gaddr attacker = ARG(0), defender = ARG(1), hit = ARG(2);
    int slot = S8(attacker + F_ATTACK_SLOT);
    *B(defender + F_HITS_SEEN + (uint32_t)slot) = (uint8_t)(*B(hit + H_SEEN_AS) & 0x7F);
    uint32_t reaction = reaction_of(defender);
    if (reaction >= 4 && reaction < 0x80 && CALL3(f_08870AF8, attacker, defender, hit) != 0) return;

    CALL1(f_08874C90, attacker);
    *B(attacker + 123) = 1;
    *W(attacker + 316) = defender;
    *B(HIT + HIT_CAUGHT) = 0;
    *B(defender + 699) = 0xB4; *B(defender + 555) = 0x5A;
    *B(defender + 538) = 0; *B(defender + 588) = 0; *B(defender + 283) = 0;
    *B(HIT + HIT_46) = 0; *B(HIT + HIT_BLOCKED) = 0;
    int stunned = S8(defender + 702) != 0;
    *B(defender + 537) = 0;
    if (stunned) { *B(defender + 703) = 0; *B(defender + 702) = 0; }
    if (stunned || (*B(defender + F_STATE) == 1 && *B(defender + F_STATE + 1) == 1 && *B(defender + 116) == 6)) {
        CALL3(f_0886E3CC, defender, 0, 1);
        CALL3(f_0887C408, defender, (uint32_t)S8(defender + F_ID), 0x2E);
    }
    if (*B(attacker + F_IS_OBJECT) != 2) {
        gaddr count = defender + F_HIT_COUNTS + (uint32_t)S8(attacker + F_ATTACK_SLOT);
        *B(count) = (uint8_t)(*B(count) + 1);
    }
    *B(defender + 655) = *B(hit + 10);
    *B(defender + 283) = *B(hit + 28);
    int held_by = S8(defender + 1145);
    int follow_up = *B(attacker + F_IS_OBJECT) != 0 && *B(attacker + F_KIND) == 0x22;
    *B(defender + 119) = follow_up ? 0 : *B(hit + 9);
    if (S8(defender + 637) == 0) *B(defender + 637) = (uint8_t)S8(attacker + F_AIRBORNE);
    if (held_by != 0) {
        if (*B(attacker + F_IS_OBJECT) == 0 && ((uint32_t)held_by & id_bit(attacker))) {
            *B(defender + F_REACTION) = 0x1C; *B(defender + 538) = 1; *B(defender + 698) = 0;
        } else *B(defender + 1145) = 0;
    }
    CALL1(f_08872368, defender);
    set_state(defender, 1, 1, 0, 0);

    reaction = reaction_of(defender);
    if (reaction != 0 && reaction < 0x80 && *W(defender + 816) == 0
        && CALL3(f_088758E8, defender, reaction, *B(hit + 21)) != 0) {
        *B(HIT + HIT_CAUGHT) = 1;
        *B(defender + F_REACTION) = 0xFF; *B(defender + 555) = 0x78; *B(defender + 598) = 0x1E;
        CALL2(f_08871AC4, defender, hit);
    } else {
        cpu_late_block(c, defender);
        if (S8(defender + 1145) == 0) CALL3(f_088711F0, attacker, defender, hit);
    }
    CALL2(f_088724C0, attacker, defender);
    CALL3(f_088721B8, attacker, defender, hit);
    CALL2(f_08872410, defender, hit);
}

/* (attacker, defender, hit): everything a landed hit does: hit_land, and unless a reaction took the
   hit over, its damage, the frames both hold still, the spark, the score and the pad's rumble. The
   attacker in HIT remembers whom it has hit (+594). */
SFA_FUNC_WRAPPED(08870A24, hit_land_full, anthology_hit_land) {
    gaddr attacker = ARG(0), defender = ARG(1), hit = ARG(2);
    gaddr owner = *W(HIT + HIT_ATTACKER);
    *B(HIT + HIT_TAKEN_OVER) = 0;
    *B(owner + 594) = (uint8_t)((uint32_t)S8(owner + 594) | id_bit(defender));
    CALL3(f_08875594, attacker, defender, hit);
    if (*B(HIT + HIT_TAKEN_OVER) != 0) return;
    CALL3(f_08875B58, attacker, defender, hit);
    CALL3(f_0887223C, attacker, defender, hit);
    CALL2(f_08875DBC, defender, hit);
    CALL2(f_0887347C, attacker, defender);
    CALL2(f_088734B4, defender, hit);
    CALL3(f_08874CDC, attacker, defender, hit);
}

/* (object, defender): a projectile's (or other object's) hit lands, and the object counts it: most
   kinds have a number of hits (+112) and go to state 1 / 1 while any are left, 2 / 0 once spent;
   kinds 0x2C and 0x2E only count; kind 0x17 does nothing. A hit a reaction took over (other than
   reaction 0xC) only counts. */
SFA_FUNC(088740E8, hit_object_land) {
    gaddr object = ARG(0), defender = ARG(1);
    CALL3(f_08870A24, object, defender, *W(defender + F_HIT_TAKEN));
    int taken_over = *B(HIT + HIT_TAKEN_OVER) != 0 && reaction_of(defender) != 0xC;
    uint32_t kind = *B(object + F_KIND);
    if (!taken_over && kind == 0x17) return;
    *B(object + F_COUNT) = (uint8_t)(*B(object + F_COUNT) + 1);
    if (taken_over || kind == 0x2C || kind == 0x2E) return;
    int16_t left = (int16_t)(S16(object + 112) - 1);
    *H(object + 112) = (uint16_t)left;
    if (left < 0) set_state(object, 2, 0, 0, 0);
    else set_state(object, 1, 1, 0, 0);
}

/* ---- two hits meet ------------------------------------------------------------------------ */

/* One side's hit lands on the other, with HIT set for it. */
static void clash_lands(Cpu *c, gaddr attacker, gaddr defender, gaddr hit) {
    *W(HIT + HIT_ATTACKER) = attacker; *W(HIT + HIT_PAIR) = attacker;
    *W(HIT + HIT_DEFENDER) = defender; *W(HIT + HIT_PAIR + 4) = defender;
    CALL3(f_08870A24, attacker, defender, hit);
}

/* An object's hit lands on the fighter, if that fighter is the one its box touched. */
static void clash_object_lands(Cpu *c, gaddr object, gaddr fighter, gaddr hit) {
    if (*W(object + F_HIT_BY) != fighter) return;
    *W(HIT + HIT_ATTACKER) = fighter; *W(HIT + HIT_PAIR) = fighter;
    *W(HIT + HIT_DEFENDER) = object; *W(HIT + HIT_PAIR + 4) = object;
    *B(fighter + F_TOUCHED) = *B(OBJECT_SIDES + (uint32_t)(S8(fighter + F_ID) * 4 + S8(object + F_ID)));
    CALL3(f_08870A24, fighter, object, hit);
}

/* The weaker side of a clash loses its hit. */
static void clash_loser(gaddr loser) {
    *B(loser + 669) = 6; *B(loser + 670) = 9; *B(loser + 605) = 0xC;
}

/* (a, b, a's hit, b's hit): two live attacks (neither with +661) whose boxes met. With only one hit
   between them, it lands on the other. With two: armour (+308) on one side alone wins; hits of the
   same class, of different kinds, or of kind 0x20 trade; otherwise the stronger wins, unless the
   gap in strength is one a random row of CLASH_ODDS lets trade. A trade lands both. */
SFA_FUNC(0887530C, hit_clash) {
    gaddr a = ARG(0), b = ARG(1), a_hit = ARG(2), b_hit = ARG(3);
    if (*B(a) == 0 || *B(b) == 0 || S8(a + 661) != 0 || S8(b + 661) != 0) return;
    if (a_hit == 0 && b_hit == 0) return;
    if (a_hit == 0) { clash_object_lands(c, b, a, b_hit); return; }
    if (b_hit == 0) { clash_object_lands(c, a, b, a_hit); return; }

    int a_armour = S8(a + F_ARMOUR) != 0, b_armour = S8(b + F_ARMOUR) != 0;
    enum { A_WINS, B_WINS, TRADE } result;
    if (a_armour && !b_armour) result = A_WINS;
    else if (b_armour && !a_armour) result = B_WINS;
    else {
        uint32_t a_class = *B(a_hit + H_CLASS), b_class = *B(b_hit + H_CLASS);
        if (a_class == b_class || (a_class & 0xF0) != (b_class & 0xF0) || (a_class & 0xF0) == 0x20) result = TRADE;
        else {
            int gap = (int)(a_class & 0xF) - (int)(b_class & 0xF);
            if (gap < 0) gap = -gap;
            int odds = S16(CLASH_ODDS + ((CALL0(f_08821368) & 7) << 1));
            if (odds & (1 << gap)) result = TRADE;
            else result = (*B(a_hit + H_CLASS) & 0xF) < (*B(b_hit + H_CLASS) & 0xF) ? B_WINS : A_WINS;
        }
    }
    if (result == TRADE) {
        clash_lands(c, a, b, b_hit);
        clash_lands(c, b, a, a_hit);
    } else if (result == A_WINS) {
        clash_loser(b);
        clash_object_lands(c, a, b, a_hit);
    } else {
        clash_loser(a);
        clash_object_lands(c, b, a, b_hit);
    }
}

/* ---- the boxes ---------------------------------------------------------------------------- */

/* A box is four s16: its x and y from the owner's place (x mirrored by the facing) and its half
   width and height. The tests leave the two centres in b's +714 / +716 (x) and +718 / +720 (y). */
static int16_t box_x(gaddr owner, gaddr box) {
    if (*B(owner + F_FACING) != 0) return (int16_t)(S16(owner + F_X) - S16(box));
    return (int16_t)(S16(box) + S16(owner + F_X));
}
static int16_t box_y(gaddr owner, gaddr box) { return (int16_t)(S16(box + 2) + S16(owner + F_Y)); }
static int16_t distance(int16_t a, int16_t b) { int16_t d = (int16_t)(b - a); return d < 0 ? (int16_t)-d : d; }

/* a's half size against b's, for a defender in HIT with armour: a's less 4 (at least 1), and 4 more
   for the armour. */
static int16_t padded_reach(gaddr a_box, gaddr b_box, int at) {
    int16_t reach = (int16_t)(S16(a_box + at) - 4);
    if (reach <= 0) reach = 1;
    reach = (int16_t)(reach + S16(b_box + at));
    if (S8(*W(HIT + HIT_DEFENDER) + F_ARMOUR) != 0) reach = (int16_t)(reach + 4);
    return reach;
}

/* (a, b, a's box, b's box): whether the boxes overlap, with the padding above. */
SFA_FUNC(08873850, boxes_overlap) {
    gaddr a = ARG(0), b = ARG(1), a_box = ARG(2), b_box = ARG(3);
    int16_t ax = box_x(a, a_box), bx = box_x(b, b_box);
    *H(b + 714) = (uint16_t)ax; *H(b + 716) = (uint16_t)bx;
    if (padded_reach(a_box, b_box, 4) < distance(ax, bx)) { RETURN(0); return; }
    int16_t ay = box_y(a, a_box), by = box_y(b, b_box);
    *H(b + 718) = (uint16_t)ay; *H(b + 720) = (uint16_t)by;
    RETURN(padded_reach(a_box, b_box, 6) >= distance(ay, by));
}

/* (a, b, a's box, b's box): the box test a hit uses: the padded one when the attacker in HIT has
   armour, the objects' own (0x08873728) for an object, else the plain overlap. */
SFA_FUNC(08873570, hit_boxes) {
    gaddr a = ARG(0), b = ARG(1), a_box = ARG(2), b_box = ARG(3);
    gaddr attacker = *W(HIT + HIT_ATTACKER);
    if (attacker != 0 && S8(attacker + F_ARMOUR) != 0) { RETURN(CALL4(f_08873850, a, b, a_box, b_box)); return; }
    if (*B(a + F_IS_OBJECT) != 0) { RETURN(CALL4(f_08873728, a, b, a_box, b_box)); return; }
    int16_t ax = box_x(a, a_box), bx = box_x(b, b_box);
    *H(b + 714) = (uint16_t)ax; *H(b + 716) = (uint16_t)bx;
    if ((int16_t)(S16(a_box + 4) + S16(b_box + 4)) < distance(ax, bx)) { RETURN(0); return; }
    int16_t ay = box_y(a, a_box), by = box_y(b, b_box);
    *H(b + 718) = (uint16_t)ay; *H(b + 720) = (uint16_t)by;
    RETURN((int16_t)(S16(a_box + 6) + S16(b_box + 6)) >= distance(ay, by));
}

/* (attacker, defender, hit number): the attack's hit record against the defender's three hurt
   boxes; not a hit the defender has already taken from this attack slot (objects always try). Each
   box touched sets its bit in the attacker's +195 and keeps where: the centres at +728 on (eight
   bytes a box) and how far apart they were at +722 on. (For the third box the PSP code keeps the
   attacker's own x and y there, signed by which side it was on.) A touch notes the hit and the
   attacker on the defender: 1. */
SFA_FUNC(08875090, hit_hurtboxes) {
    gaddr attacker = ARG(0), defender = ARG(1);
    gaddr hit = *W(attacker + F_HITS) + (ARG(2) << 5);
    if (*B(attacker + F_IS_OBJECT) == 0
        && *B(defender + F_HITS_SEEN + (uint32_t)S8(attacker + F_ATTACK_SLOT)) == *B(hit + H_SEEN_AS)) { RETURN(0); return; }
    gaddr live_boxes = *W(defender + F_HURT_NOW);   /* four bytes; the fourth has no table */
    if ((*B(live_boxes) | *B(live_boxes + 1) | *B(live_boxes + 2) | *B(live_boxes + 3)) == 0) { RETURN(0); return; }

    for (uint32_t i = 0; i < 3; i++) {
        uint32_t live = *B(*W(defender + F_HURT_NOW) + i);
        if (live == 0) continue;
        gaddr box = *W(defender + F_HURT_BOXES + 4 * i) + (live << 3);
        if (CALL4(f_08873570, attacker, defender, hit, box) == 0) continue;
        *B(attacker + F_TOUCHED) = (uint8_t)(*B(attacker + F_TOUCHED) + (1u << i));
        int x1 = S16(defender + 714), x2 = S16(defender + 716), y1 = S16(defender + 718), y2 = S16(defender + 720);
        gaddr centres = defender + 728 + 8 * i, apart = defender + 722 + 2 * i;
        int dx, dy;
        if (i < 2) {
            dx = x1 - x2 < 0 ? x2 - x1 : x1 - x2;
            dy = y1 - y2 < 0 ? y2 - y1 : y1 - y2;
        } else {
            dx = x1 - x2 < 0 ? -x1 : x1;
            dy = y1 - y2 < 0 ? -y1 : y1;
        }
        *H(centres) = (uint16_t)x1; *H(centres + 2) = (uint16_t)x2;
        *H(centres + 4) = (uint16_t)y1; *H(centres + 6) = (uint16_t)y2;
        *H(apart) = (uint16_t)(dx + dy);
    }
    if (*B(attacker + F_TOUCHED) == 0) { RETURN(0); return; }
    *W(defender + F_HIT_TAKEN) = hit;
    *W(defender + F_HIT_BY) = attacker;
    RETURN(1);
}

/* (attacker, defender): whether the attack's current frame can hit this defender, and if so the box
   test. An attack with +281 bit 7 hits anyone; one with other bits of +281 only a defender in
   reaction 0xFF; any other attack everyone but those. A frame without a hit record hits nothing. */
SFA_FUNC(08870918, hit_try) {
    gaddr attacker = ARG(0), defender = ARG(1);
    int who = S8(attacker + 281);
    int thrown = reaction_of(defender) == 0xFF;
    if (!(who & 0x80) && (who != 0) != thrown) { RETURN(0); return; }
    uint32_t number = *B(*W(attacker + F_FRAME) + 1);
    if (number == 0) { RETURN(0); return; }
    RETURN(CALL3(f_08875090, attacker, defender, number));
}

/* (a, b, box a, box b, x << 16): 1 when the two boxes (centre +0 / +2, half sizes +4 / +6) overlap: a's
   x the offset (turned for its facing), b's at its place (turned for its facing); the y's at their
   places. */
SFA_FUNC(08873AD8, boxes_overlap_offset) {
    gaddr a = ARG(0), b = ARG(1), box_a = ARG(2), box_b = ARG(3);
    int32_t off = (int32_t)ARG(4) >> 16;
    int16_t xa = *B(a + 11) == 0 ? (int16_t)(S16(box_a) + off) : (int16_t)(off - S16(box_a));
    int16_t xb = *B(b + 11) != 0 ? (int16_t)(S16(b + 18) - S16(box_b)) : (int16_t)(S16(box_b) + S16(b + 18));
    int16_t d = (int16_t)(xb - xa);
    if (d < 0) d = (int16_t)-d;
    if ((uint16_t)(int16_t)(S16(box_a + 4) + S16(box_b + 4)) < (uint16_t)d) { RETURN(0); return; }
    d = (int16_t)((S16(box_b + 2) + S16(b + 22)) - (S16(box_a + 2) + S16(a + 22)));
    if (d < 0) d = (int16_t)-d;
    RETURN(!((uint16_t)(int16_t)(S16(box_a + 6) + S16(box_b + 6)) < (uint16_t)d));
}

void f_08821330(Cpu *c);   /* (fighter): the other fighter */

/* (fighter): 1 when the other fighter is 0 - 511 behind it plus 0x40 (by x; for kind +14 = 2 less the
   other's +18 - +10 times its +38 / 128). */
SFA_FUNC(088D3BEC, fighter_other_in_range) {
    gaddr fighter = ARG(0);
    gaddr other = CALL1(f_08821330, fighter);
    int32_t d = (int16_t)(S16(fighter + 18) - S16(other + 18) + 0x40);
    if (*B(fighter + 14) == 2 && S16(fighter + 38) != 0) {
        int32_t product = (S16(other + 18) - S16(other + 10)) * S16(fighter + 38);
        int32_t q = (product + (int32_t)((uint32_t)(product >> 7) >> 25)) >> 7;
        d = (int16_t)(d - q);
    }
    RETURN(d >= 0 && d < 512);
}

/* (a, fighter): for a live character 0x1B, its +0x33C = -1 while a is within 0x28 of it either way
   (else 0); then 1 when the +11 flag of its frame is set. 0 for anyone else. */
SFA_FUNC(0898155C, near_character_1B) {
    gaddr a = ARG(0), fighter = ARG(1);
    if (*B(fighter) == 0 || S8(fighter + 338) != 0x1B) { RETURN(0); return; }
    *B(fighter + 0x33C) = 0;
    uint32_t d = ((((uint32_t)(S16(a + 18) - S16(fighter + 18))) & 0xFFFF) + 0x28) & 0xFFFF;
    if ((int32_t)d >= 81) { RETURN(0); return; }
    *B(fighter + 0x33C) = 0xFF;
    RETURN(*B(*W(fighter + 296) + 11) != 0);
}

#define HIT_BOXES      0x08A8BA70u   /* 8 bytes: x, y, half width, half height */

/* (attacker, fighter): 1 when the attacker's hit box (its frame's +0 through its +200 list) overlaps
   the fighter's body box (its frame's +1 entry of its +224 boxes, 32 bytes each), each placed at its
   fighter (x turned by its facing); else 0. a2 / a3 are left as the PSP code leaves them. */
SFA_FUNC(089701B0, hitbox_vs_body) {
    gaddr a = ARG(0), b = ARG(1);
    uint32_t frame_a = *B(*W(a + 296));
    if (frame_a == 0) { RETURN(0); return; }
    gaddr box_a = HIT_BOXES + 8u * *B(*W(a + 200) + (frame_a << 2));
    uint32_t frame_b = *B(*W(b + 296) + 1);
    ARG(2) = box_a;
    if (frame_b == 0) { RETURN(0); return; }
    gaddr box_b = *W(b + 224) + (frame_b << 5);
    ARG(3) = box_b;
    int16_t ya = (int16_t)(S16(box_a + 2) + S16(a + 22));
    int16_t dy = (int16_t)((S16(box_b + 2) + S16(b + 22)) - ya);
    if (dy < 0) dy = (int16_t)-dy;
    if ((int16_t)(dy - (int16_t)(S16(box_a + 6) + S16(box_b + 6))) >= 0) { RETURN(0); return; }
    int16_t xa = (int16_t)(S16(a + 18) + (*B(a + 11) != 0 ? (int16_t)-S16(box_a) : S16(box_a)));
    int16_t xb = (int16_t)(S16(b + 18) + (*B(b + 11) != 0 ? (int16_t)-S16(box_b) : S16(box_b)));
    int16_t dx = (int16_t)(xb - xa);
    if (dx < 0) dx = (int16_t)-dx;
    RETURN((int16_t)(dx - (int16_t)(S16(box_a + 4) + S16(box_b + 4))) <= 0);
}

void f_0886A9FC(Cpu *c);   /* (fighter, target, kind): 1 when the throw takes */

#define FIGHTERS_BY_BIT 0x08A17F88u  /* the four fighters, a pointer each */

/* (fighter, kind): unless +80, each fighter in its +263 bits that is on the ground and not blocking
   (+543, +573) is tried when it is in state 1 / 2 or 1 / 0, holds something (+816), or is in 1 / 1 with
   +116 = 6; the first the throw takes becomes its opponent: 1. Else 0. */
SFA_FUNC(0886A890, throw_find_target) {
    gaddr fighter = ARG(0);
    uint32_t kind = ARG(1);
    if (S8(fighter + 80) != 0) { RETURN(0); return; }
    for (int32_t i = 0; i < 4; i++) {
        if (!(S8(fighter + 263) & (1 << i))) continue;
        gaddr target = *W(FIGHTERS_BY_BIT + ((uint32_t)i << 2));
        if (S8(target + 73) != 0 || (S8(target + 543) | S8(target + 573)) != 0) continue;
        uint32_t a = *B(target + 4), b = *B(target + 5);
        if (!((a == 1 && (b == 2 || b == 0)) || *W(target + 816) != 0 || (a == 1 && b == 1 && *B(target + 116) == 6))) continue;
        ARG(0) = fighter; ARG(1) = target; ARG(2) = kind; f_0886A9FC(c);
        if (c->r[2] != 0) { *W(fighter + 92) = target; RETURN(1); return; }
    }
    RETURN(0);
}


void f_08981640(Cpu *c);   /* (x, fighter) */

/* (x): 0x08981640 with x and each of the four fighters. */
SFA_FUNC(089815C0, each_fighter_81640) {
    gaddr x = ARG(0);
    for (uint32_t side = 0; side < 4; side++) CALL2(f_08981640, x, fighter_at(side));
}

/* ---- push boxes against the other side, an attacker's hit against every fighter -------------------- */

void f_08876304(Cpu *c);   /* (object, fighter): pushed apart */

#define B_LINEUP_56    (0x092E1228u + 56)   /* s16 */

/* (object): while in use, pushed apart from the fighters of the other side (+121) by the line-up: 0 the
   other player; 1 the first player, or both partners; 2 the second player, or both partners; 3 the
   first partner, or both players. */
SFA_FUNC(08874934, object_push_apart) {
    gaddr object = ARG(0);
    if (*B(object) == 0) return;
    int far = S8(object + 121) != 0;
    switch (S16(B_LINEUP_56)) {
    case 0: CALL2(f_08876304, object, fighter_at(far ? 0 : 1)); break;
    case 1:
    case 2:
        if (far) CALL2(f_08876304, object, fighter_at(S16(B_LINEUP_56) == 1 ? 0 : 1));
        else { CALL2(f_08876304, object, fighter_at(2)); CALL2(f_08876304, object, fighter_at(3)); }
        break;
    case 3:
        if (!far) CALL2(f_08876304, object, fighter_at(2));
        else { CALL2(f_08876304, object, fighter_at(0)); CALL2(f_08876304, object, fighter_at(1)); }
        break;
    }
}

/* (attacker): for kinds 1 and 2 (+0) the fighter its hit box touches: its owner first, then (kind 2)
   each of the four fighters in use other than the owner; 0 for none. */
SFA_FUNC(08970008, attacker_hit_any) {
    gaddr attacker = ARG(0);
    uint32_t kind = *B(attacker);
    if (((kind - 1) & 0xFF) >= 2) { RETURN(0); return; }
    gaddr owner = *W(attacker + 88);
    if (CALL2(f_089701B0, attacker, owner) != 0) { RETURN(owner); return; }
    if (kind != 1)
        for (uint32_t side = 0; side < 4; side++) {
            gaddr fighter = fighter_at(side);
            if (*B(fighter) == 0 || fighter == *W(attacker + 88)) continue;
            if (CALL2(f_089701B0, attacker, fighter) != 0) { RETURN(fighter); return; }
        }
    RETURN(0);
}

void f_0886AAE8(Cpu *c);   /* (fighter, opponent, box): the throw taken */

/* (fighter, box, extra): against an opponent that is not blocking, is in state 1 / 2 or 1 / 0 (or holds
   something, or is in 1 / 1 with +116 = 6), with no side held, on the ground and not held, and with a
   live hit box (its +256's bytes 0 - 2): our box (+224 + 32 x box) against its (+220 + 8 x its +3); on a
   hit the throw is taken (1), unless it crouches on a frame of kind 1 - 3 or 6 (-1). Else 0. */
SFA_FUNC(0893B674, throw_check_box) {
    gaddr fighter = ARG(0);
    uint32_t box = ARG(1), extra = ARG(2);
    gaddr other = *W(fighter + 92);
    int ok = (S8(other + 543) | S8(other + 573)) == 0;
    if (ok) {
        uint32_t a = *B(other + 4), b = *B(other + 5);
        ok = (a == 1 && (b == 2 || b == 0)) || *W(other + 816) != 0 || (a == 1 && b == 1 && *B(other + 116) == 6);
    }
    if (ok) ok = (S8(0x092E1228u + 14) | S8(other + 73) | S8(other + 135)) == 0;
    gaddr live = *W(other + 256);
    if (ok) ok = *B(live) != 0 || *B(live + 1) != 0 || *B(live + 2) != 0;
    if (!ok) { RETURN(0); return; }
    gaddr mine = *W(fighter + 224) + (box << 5);
    gaddr theirs = *W(other + 220) + ((uint32_t)*B(live + 3) << 3);
    ARG(0) = fighter; ARG(1) = other; ARG(2) = mine; ARG(3) = theirs; ARG(4) = extra; f_08873AD8(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    uint32_t kind = *B(*W(other + 296) + 5);
    if (kind != 0 && S8(other + 696) != 0 && ((int32_t)kind < 4 || kind == 6)) { RETURN((uint32_t)-1); return; }
    CALL3(f_0886AAE8, fighter, other, mine);
    RETURN(1);
}

/* ---- two fighters' push boxes kept apart ------------------------------------------------------- */

/* (a, b): with b on the ground and both push boxes (the +3 entry of each one's +256 frame, from its
   +220 boxes: x, y, half width, half height) overlapping, b is pushed out along x by the overlap, or
   (with b's +238 set) b's opponent and a are pushed the other way. */
SFA_FUNC(08876304, push_boxes_apart) {
    gaddr a = ARG(0), b = ARG(1);
    if (S8(b + 73) != 0) return;
    uint32_t which_a = *B(*W(a + 256) + 3);
    if (which_a == 0) return;
    uint32_t which_b = *B(*W(b + 256) + 3);
    if (which_b == 0) return;
    gaddr box_a = *W(a + 220) + 8 * which_a, box_b = *W(b + 220) + 8 * which_b;
    int16_t dy = (int16_t)((int16_t)(S16(box_b + 2) + S16(b + 22)) - (int16_t)(S16(box_a + 2) + S16(a + 22)));
    if (dy < 0) dy = (int16_t)-dy;
    if ((int16_t)(dy - (int16_t)(S16(box_a + 6) + S16(box_b + 6))) >= 0) return;
    c->r[2] = *B(a + 11);
    int16_t xa = *B(a + 11) != 0 ? (int16_t)(S16(a + 18) - S16(box_a)) : (int16_t)(S16(box_a) + S16(a + 18));
    int32_t bx = S16(b + 18);
    int16_t xb = *B(b + 11) != 0 ? (int16_t)(bx - S16(box_b)) : (int16_t)(S16(box_b) + bx);
    int16_t apart = (int16_t)(xb - xa);
    int left = apart < 0;
    if (left) apart = (int16_t)-apart;
    int16_t overlap = (int16_t)(apart - (int16_t)(S16(box_a + 4) + S16(box_b + 4)));
    if (overlap >= 0) return;
    int16_t push = left ? overlap : (int16_t)-overlap;
    if (S8(b + 238) == 0) *H(b + 18) = (uint16_t)(bx + push);
    else {
        gaddr other = *W(b + 92);
        *H(other + 18) = (uint16_t)(S16(other + 18) - push);
        *H(a + 18) = (uint16_t)(S16(a + 18) - push);
    }
}

/* ---- whether something stands near the other side ---- */

#define SHOTS_1        0x0950FFB0u   /* 12 records of 0x168 bytes: +0 1 in use, +136 bit 7 gone */
#define SHOTS_2        0x09511090u
#define SHOT_SIZE      0x168u
#define SHOTS_EACH     12
#define FIGHTER_TABLE  0x08A17F88u   /* the four fighters' addresses */
#define O_SIDE_N       121
#define O_FIGHTER_BITS 263           /* s8: a bit for each fighter it looks at */
#define F_FREEZE_N     251
#define F_502_N        502
#define F_235_N        235

void f_088627D0(Cpu *c);   /* (object, fighter): the fighter within its box's range */

/* (object): 1 when a record in use of the other side stands within 80 of its x; 2 when a fighter of
   its bits has +251 or +502 set, or with +235 is within its box's range; else 0. */
SFA_FUNC(088625C0, near_other_side) {
    gaddr o = ARG(0);
    int8_t side = S8(o + O_SIDE_N);
    int16_t x = S16(o + F_X);
    static const gaddr LISTS[2] = { SHOTS_1, SHOTS_2 };
    for (int l = 0; l < 2; l++)
        for (uint32_t k = 0; k < SHOTS_EACH; k++) {
            gaddr shot = LISTS[l] + k * SHOT_SIZE;
            if (*B(shot) != 1 || (S8(shot + 136) & 0x80) || S8(shot + O_SIDE_N) == side) continue;
            if ((uint32_t)(S16(shot + F_X) - x + 0x50) < 0xA0u) { RETURN(1); return; }
        }
    for (uint32_t k = 0; k < 4; k++) {
        if ((S8(o + O_FIGHTER_BITS) & (1 << k)) == 0) continue;
        gaddr fighter = *W(FIGHTER_TABLE + 4 * k);
        if (S8(fighter + F_FREEZE_N) != 0 || S8(fighter + F_502_N) != 0) { RETURN(2); return; }
        if (S8(fighter + F_235_N) == 0) continue;
        ARG(0) = o; ARG(1) = fighter; f_088627D0(c);
        if (c->r[2] != 0) { RETURN(2); return; }
    }
    RETURN(0);
}
