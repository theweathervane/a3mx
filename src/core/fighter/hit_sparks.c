/* The sparks a fighter's hit leaves: after the hit's cue (0x0887C65C) one spark for each strength level
 * from the fighter's strength down, or a single bigger one in the cases below.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"

void f_0887C65C(Cpu *c);   /* (fighter, x, y): the hit's cue */
void f_08822EAC(Cpu *c);   /* (list, kind): an object made */

#define F_FACING       11
#define F_X            18            /* s16: whole pixels */
#define F_Y            22            /* s16: whole pixels */
#define F_PICTURE      24
#define F_STRENGTH     194
#define F_CHARACTER    338
#define F_CHOICE       386
#define SPARK_LIST     7
#define SPARK_PLACES   0x08A24798u   /* (dx, dy) s16 pairs by character */

static gaddr spark_made(Cpu *c, uint32_t kind) { ARG(0) = SPARK_LIST; ARG(1) = kind; f_08822EAC(c); return RESULT; }

/* A spark tied to its fighter, drawn with its picture. */
static void spark_from(gaddr spark, gaddr fighter, uint8_t shown) {
    *B(spark + 9) = shown; *B(spark + 13) = 0;
    *B(spark + 14) = *B(fighter + 14);
    *H(spark + 86) = 5; *H(spark + F_PICTURE) = *H(fighter + F_PICTURE);
    *W(spark + 88) = fighter;
}

/* One spark of each level from the fighter's strength down (+78 the level, +112 / +114 the offset).
   On the ground (+73 cleared) the PSP code leaves a0 the last spark and a1 the fighter's picture,
   which callers read; in the air (+73 = -1) the strength-0 sparks are drawn above. */
static void sparks_by_level(Cpu *c, gaddr fighter, int32_t dx, int32_t dy, uint8_t layer, int ground) {
    if (ground) { ARG(0) = SPARK_LIST; ARG(1) = 0xFFFFFFFFu; }
    for (int32_t level = S8(fighter + F_STRENGTH); level >= 0; level--) {
        gaddr spark = spark_made(c, (uint32_t)S8(fighter + F_STRENGTH) & 0xFF);
        if (spark != 0) {
            *B(spark + 12) = layer; *B(spark + 73) = (uint8_t)(ground ? 0 : 0xFF);
            *B(spark + 78) = (uint8_t)level;
            spark_from(spark, fighter, 1);
            *H(spark + 112) = (uint16_t)dx; *H(spark + 114) = (uint16_t)dy;
            if (!ground && S8(fighter + F_STRENGTH) == 0) *B(spark + 4) = 2;
            if (ground) ARG(1) = *H(fighter + F_PICTURE);
        }
        if (ground) ARG(0) = spark;
    }
}

/* (fighter, x, y): the cue, then with no choice made one spark (kind 3; 0x46 for character 0x1C, else
   0x45) placed by the character's offset toward its facing, giving 1 (0 when it can't be made);
   otherwise a spark of each level, giving 1. Callers read the scratch registers this leaves
   (0x089072BC ticks whatever a0 holds), so they are set as the PSP code leaves them. */
SFA_FUNC(0887FD2C, cue_effects) {
    gaddr fighter = ARG(0);
    int32_t x = (int16_t)ARG(1), y = (int16_t)ARG(2);
    f_0887C65C(c);
    if (S8(fighter + F_CHOICE) != -1) { sparks_by_level(c, fighter, x, y, *B(fighter + 12), 1); RETURN(1); return; }
    gaddr spark = spark_made(c, 3);
    c->r[8] = spark;
    if (spark == 0) { RETURN(0); return; }
    spark_from(spark, fighter, 0);
    *B(spark + 12) = 0; *B(spark + 73) = 0;
    int32_t who = S8(fighter + F_CHARACTER);
    *B(spark + 78) = who == 0x1C ? 0x46 : 0x45;
    uint32_t facing = *B(fighter + F_FACING);
    *B(spark + F_FACING) = (uint8_t)facing;
    int32_t dx = S16(SPARK_PLACES + (uint32_t)(who * 4)), dy = S16(SPARK_PLACES + (uint32_t)(who * 4) + 2);
    *H(spark + F_X) = (uint16_t)(facing == 0 ? S16(fighter + F_X) + dx : S16(fighter + F_X) - dx);
    *H(spark + F_Y) = (uint16_t)(S16(fighter + F_Y) + dy);
    ARG(0) = (uint32_t)dy; ARG(1) = SPARK_PLACES; ARG(2) = (uint32_t)dx; ARG(3) = 1; c->r[9] = facing;
    RETURN(1);
}

/* (fighter, x, y): the cue, then for character 0's strength 2 with no choice made one big spark (kind 4,
   0x51) at the offset toward its facing, giving 0; otherwise a spark of each level (in the air, and
   drawn above at strength 0), giving 1. */
SFA_FUNC(08880034, hit_sparks_at) {
    gaddr fighter = ARG(0);
    int32_t x = (int16_t)ARG(1), y = (int16_t)ARG(2);
    f_0887C65C(c);
    if (!(S8(fighter + F_STRENGTH) == 2 && S8(fighter + F_CHARACTER) == 0 && S8(fighter + F_CHOICE) == -1)) {
        sparks_by_level(c, fighter, x, y, 0, 0);
        RETURN(1);
        return;
    }
    gaddr spark = spark_made(c, 4);
    if (spark != 0) {
        spark_from(spark, fighter, 1);
        *B(spark + 12) = 0; *B(spark + 78) = 0x51;
        int32_t at = S16(fighter + F_X);
        *H(spark + F_X) = (uint16_t)(*B(fighter + F_FACING) == 0 ? at + x : at - x);
        *H(spark + F_Y) = (uint16_t)(S16(fighter + F_Y) + y);
    }
    RETURN(0);
}

/* ---- the spark a fighter takes from a hit ---- */

#define HIT_RECORD_S   0x09358410u   /* +24 the attacker, +44 / +46 flags */
#define F_BOX_SIZES    722           /* three u16 */
#define F_SPARK_BOX    714           /* four s16: x1, x2, y1, y2 */
#define F_REACTION_S   117           /* bit 7: a special reaction */
#define F_OVER_S       590           /* s8 */
#define F_SIDE_S       121
#define F_LIFE_S       112           /* s16 */
#define R_COUNT        15
#define R_SPECIAL      18
#define R_TYPE         20
#define SPECIAL_SPARKS 0x08A2210Au   /* (type, count) by the record's type */
#define EFFECT_LIST    4

void f_08873448(Cpu *c);   /* (other, n): the count for the other fighter */

/* (fighter, hit): a spark for the hit: type and count from the record (special reactions from their
   own pairs, or 13 / 0 without one), 12 / 18 past the count limit, the count through 0x08873448. Placed
   halfway across the fighter's spark box (from the box of the smallest of its three sizes), the
   attacker's side and picture, +139 from the hit's flags or a fighter with no life. */
SFA_FUNC(08875DBC, fighter_hit_spark) {
    gaddr fighter = ARG(0), record = ARG(1);
    int32_t a = *H(fighter + F_BOX_SIZES), b = *H(fighter + F_BOX_SIZES + 2), d = *H(fighter + F_BOX_SIZES + 4);
    uint32_t from = a < b ? (a < d ? 728 : 744) : (b < d ? 736 : 744);
    for (int i = 0; i < 4; i++) *H(fighter + F_SPARK_BOX + 2 * i) = (uint16_t)S16(fighter + from + 2 * i);
    gaddr other = *W(HIT_RECORD_S + 24);
    uint32_t type, count;
    if (S8(fighter + F_OVER_S) != 0) { type = 0xC; count = 0x12; }
    else if ((*B(fighter + F_REACTION_S) & 0x80) == 0) { type = *B(record + R_TYPE); count = *B(record + R_COUNT); }
    else if (*B(record + R_SPECIAL) == 0) { type = 0xD; count = 0; }
    else {
        gaddr pair = SPECIAL_SPARKS + (uint32_t)*B(record + R_TYPE) * 2;
        type = *B(pair); count = *B(pair + 1);
    }
    ARG(0) = other; ARG(1) = count; f_08873448(c);
    count = RESULT;
    ARG(0) = EFFECT_LIST; ARG(1) = type; f_08822EAC(c);
    gaddr spark = RESULT;
    if (spark == 0) return;
    *B(spark + 119) = (uint8_t)count;
    *W(spark + 88) = fighter;
    *B(spark + 135) = 0;
    *B(spark + 121) = (uint8_t)S8(*W(HIT_RECORD_S + 24) + F_SIDE_S);
    *H(spark + 82) = 0;
    *B(spark + 139) = 0;
    *H(spark + 24) = *H(*W(HIT_RECORD_S + 24) + 24);
    if (*B(HIT_RECORD_S + 44) != 0) { *H(spark + 82) = 2; *B(spark + 139) = 2; }
    if (S16(fighter + F_LIFE_S) < 0 || *B(HIT_RECORD_S + 46) != 0) *B(spark + 139) = 1;
    int32_t x1 = S16(fighter + F_SPARK_BOX), x2 = S16(fighter + F_SPARK_BOX + 2);
    int32_t y1 = S16(fighter + F_SPARK_BOX + 4), y2 = S16(fighter + F_SPARK_BOX + 6);
    *H(spark + 18) = (uint16_t)(((x1 - x2) >> 1) + x2);
    *H(spark + 22) = (uint16_t)(((y1 - y2) >> 1) + y2);
}


void f_08822EAC(Cpu *c);

/* (owner, x, y): three objects 0x08822EAC (7, 2) owned by it (+88) with +9 and +73 cleared, +78 = 2, 1,
 * 0 in turn, its +12, +13, +14 and +24, +86 = 5 and the target (x, y) in +112 / +114; r2 = 1, or 0 when
 * one cannot be had (s0..s4 kept, 0x30 frame). */
SFA_FUNC(0887FF58, spawn_three_7_targets) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = (uint32_t)(int32_t)(int16_t)ARG(1);
    c->r[19] = (uint32_t)(int32_t)(int16_t)ARG(2);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 2;
    c->r[17] = 5;
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    c->r[2] = 1;
    do {
        ARG(0) = 7;
        ARG(1) = 2; call(c, f_08822EAC, 0x0887FF9Cu);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { c->r[2] = 0; break; }
        *B(ARG(0) + 9) = 0;
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        ARG(1) = *B(c->r[16] + 13);
        *B(ARG(0) + 73) = 0;
        *B(ARG(0) + 13) = (uint8_t)ARG(1);
        *B(ARG(0) + 78) = (uint8_t)c->r[18];
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        c->r[18] -= 1;
        ARG(1) = *H(c->r[16] + 24);
        *H(ARG(0) + 86) = (uint16_t)c->r[17];
        *H(ARG(0) + 24) = (uint16_t)ARG(1);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 112) = (uint16_t)c->r[20];
        *H(ARG(0) + 114) = (uint16_t)c->r[19];
        c->r[2] = 1;
    } while ((int32_t)c->r[18] >= 0);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

