/* The super meter: a fighter's gain or loss, scaled by how it plays, fed to the team meter on the
 * line-ups that share one.
 *
 * The meter is the fighter's +366 (s16), full at 144. On a line-up (BATTLE + 56) a side's meter is the
 * pair's: the first pair (fighters 0 / 1) on line-up 3, the partners (2 / 3) on the others, fed through
 * 0x0886CBFC and copied to the other of the pair. The fighters are reached through fighter_at() in
 * select/slot_tables.h.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

void f_0886CBFC(Cpu *c);   /* (fighter, amount): the team meter */
void f_0887C408(Cpu *c);   /* (fighter, side, n): a voice */

#define BATTLE         0x092E1228u
#define B_OVER         7             /* s8: the round is over */
#define B_LAYOUT       56            /* s16: the line-up */
#define F_OPPONENT     92
#define F_LIFE         112           /* s16: below 0 knocked out */
#define F_NO_METER_136 136
#define F_NO_METER_313 313
#define F_SIDE         337
#define F_METER        366           /* s16: 0 - 144 */
#define F_IS_CPU_371   371
#define F_CHOICE       386           /* s8 */
#define F_METER_KIND   789           /* s8: 1 gains doubled, 2 no losses */
#define F_FLAGS_792    792           /* a word: bit 28 no gains without +812 */
#define F_812          812
#define METER_FULL     0x90

/* (fighter, amount): unless held back (+136, +313, the round over, no amount or a knocked-out
   opponent) the meter changes. A gain (none with +792 bit 28 and no +812) grows by half for the
   computer or with no choice made, doubles with meter kind 1, then is taken to three quarters (at
   least 1); a loss is dropped with meter kind 2. On a line-up the pair's meter takes it; else the
   fighter's moves within 0 - 144, with voice 0x31 as it fills. */
SFA_FUNC_WRAPPED(0886CA2C, meter_gain, anthology_meter_gain) {
    gaddr fighter = ARG(0);
    int32_t amount = (int32_t)ARG(1);
    gaddr other = *W(fighter + F_OPPONENT);
    if (S8(fighter + F_NO_METER_136) != 0 || S8(fighter + F_NO_METER_313) != 0 || S8(BATTLE + B_OVER) != 0
        || amount == 0 || S16(other + F_LIFE) < 0) return;
    if (amount > 0) {
        if ((*W(fighter + F_FLAGS_792) & 0x10000000u) && S8(fighter + F_812) == 0) return;
        if (S8(fighter + F_IS_CPU_371) != 0 || S8(fighter + F_CHOICE) == -1) amount += amount >> 1;
        if (S8(fighter + F_METER_KIND) == 1) amount <<= 1;
        amount = (amount >> 1) + (amount >> 2);
        if (amount == 0) amount = 1;
    } else if (S8(fighter + F_METER_KIND) == 2) return;
    int32_t layout = S16(BATTLE + B_LAYOUT);
    if (layout != 0) {
        int second_side = (S8(fighter + F_SIDE) & 2) != 0;
        int pair = layout == 3 ? !second_side : second_side;
        gaddr mate = layout == 3 ? fighter_at(0) : fighter_at(2);
        gaddr copy = layout == 3 ? fighter_at(1) : fighter_at(3);
        if (pair) {
            ARG(0) = mate; ARG(1) = (uint32_t)amount; f_0886CBFC(c);
            *H(copy + F_METER) = (uint16_t)S16(mate + F_METER);
        } else { ARG(0) = fighter; ARG(1) = (uint32_t)amount; f_0886CBFC(c); }
        return;
    }
    int32_t before = S16(fighter + F_METER);
    int16_t now = (int16_t)(before + amount);
    *H(fighter + F_METER) = (uint16_t)(now < 0 ? 0 : now >= METER_FULL ? METER_FULL : now);
    if (before != S16(fighter + F_METER) && S16(fighter + F_METER) == METER_FULL) {
        ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_SIDE); ARG(2) = 0x31; f_0887C408(c);
    }
}

/* ---- the meter a special costs or gives --------------------------------------------------------- */

void f_0886CA2C(Cpu *c);   /* meter_gain above */

#define METER_BY_STRENGTH 0x08A1BDF8u  /* s16 by strength: what a special gives (a cost below 0) */
#define METER_RATES_TENTHS 0x08A1BDFEu /* u8 by +804 */
#define F_STRENGTH     194
#define F_KEPT_STRENGTH 552
#define F_IS_CPU       373
#define F_RATE_804     804           /* s16 */

/* (fighter): the meter for its special: a person's by the strength kept at +552; the computer's by its
   strength when it has the meter for it (kept at +552), else by what its meter allows (below 96 light,
   below 144 middle, else heavy), which becomes its strength. With no choice made and a rate (+804) it
   is scaled by that many tenths. Then the meter changes by it. */
SFA_FUNC(0886D468, meter_by_distance) {
    gaddr fighter = ARG(0);
    int32_t amount;
    if (S8(fighter + F_IS_CPU) == 0) amount = S16(METER_BY_STRENGTH + (uint32_t)(S8(fighter + F_KEPT_STRENGTH) * 2));
    else {
        int32_t strength = S8(fighter + F_STRENGTH);
        int32_t cost = S16(METER_BY_STRENGTH + (uint32_t)(strength * 2));
        int32_t meter = S16(fighter + F_METER);
        if ((int16_t)(-cost) < meter) { amount = (int16_t)cost; *B(fighter + F_KEPT_STRENGTH) = (uint8_t)strength; }
        else {
            int32_t afford = meter >= 144 ? 2 : meter >= 96 ? 1 : 0;
            *B(fighter + F_STRENGTH) = (uint8_t)afford; *B(fighter + F_KEPT_STRENGTH) = (uint8_t)afford;
            amount = S16(METER_BY_STRENGTH + (uint32_t)(afford * 2));
        }
    }
    if (S8(fighter + F_CHOICE) == -1) {
        int32_t rate = S16(fighter + F_RATE_804);
        if (rate != 0) {
            DIV(c, (uint32_t)(amount * (int32_t)*B(METER_RATES_TENTHS + (uint32_t)rate)), 10);
            amount = (int16_t)c->lo;
        }
    }
    ARG(0) = fighter; ARG(1) = (uint32_t)amount; f_0886CA2C(c);
}

/* (fighter, amount): the meter gain with the amount taken as 16 bits. */
SFA_FUNC(088D34F4, meter_gain16) {
    ARG(1) = (uint32_t)(int16_t)ARG(1);
    f_0886CA2C(c);
}

/* ---- the meter filled and changed, with its "ready" cue ---- */

#define METER_READY    0x31          /* the voice when the meter is full */
#define METER_WAIT     0x09517A00u   /* u32 */

/* (attacker, fighter, meter's fighter): unless held off (the attacker's +137 clear and a fighter in
   state 7 whose meter waits (+373 clear, METER_WAIT set), or in state 4 / 5 with side bit 2 clear and
   +20 set), a live meter (+0 set, +313 clear) fills by 2; reaching 144 it plays the "ready" voice from
   its side once, and is held at 144. */
SFA_FUNC(08825908, gauge_fill) {
    gaddr a = ARG(0), f = ARG(1), g = ARG(2);
    if (S8(a + 137) == 0) {
        int32_t state = S8(f + 79);
        if (state == 7 && S8(g + 373) == 0 && *W(METER_WAIT) != 0) return;
        if ((state == 4 || state == 5) && (S8(g + F_SIDE) & 2) == 0 && S16(f + 20) != 0) return;
    }
    if (*B(g) == 0 || S8(g + F_NO_METER_313) != 0) return;
    int16_t v = (int16_t)(S16(g + F_METER) + 2);
    *H(g + F_METER) = (uint16_t)v;
    if (v < 144) return;
    if (S16(g + F_METER) != 0x90) *H(g + F_METER) = 0x90;
    else { ARG(0) = g; ARG(1) = (uint32_t)(int32_t)S8(g + F_SIDE); ARG(2) = METER_READY; f_0887C408(c); }
}

/* (fighter, change): the meter changed, held to 0 - 144; reaching 144 from below plays the "ready"
   voice from its side. */
SFA_FUNC(0886CBFC, gauge_change) {
    gaddr g = ARG(0);
    int32_t old = S16(g + F_METER);
    int16_t v = (int16_t)((uint32_t)old + ARG(1));
    *H(g + F_METER) = (uint16_t)v;
    if (v < 0) *H(g + F_METER) = 0;
    else if (S16(g + F_METER) >= 144) *H(g + F_METER) = 0x90;
    int32_t now = S16(g + F_METER);
    if (old != now && now == 0x90) { ARG(0) = g; ARG(1) = (uint32_t)(int32_t)S8(g + F_SIDE); ARG(2) = METER_READY; f_0887C408(c); }
}


/* (fighter, n): unless the round's +13 / +14 or the game's +38 is set, its +112 grows by n while it is
 * not below zero, up to 144. */
SFA_FUNC(0886CC70, fighter_112_grow) {
    ARG(2) = 0x092E1228u;
    ARG(3) = (uint32_t)S8(0x092E1228u + 13);
    ARG(2) = (uint32_t)S8(0x092E1228u + 14);
    ARG(2) |= ARG(3);
    ARG(3) = (uint32_t)S8(0x08E75910u + 38);
    ARG(2) |= ARG(3);
    if (ARG(2) != 0) return;
    ARG(2) = (uint32_t)S16(ARG(0) + 112);
    int negative = (int32_t)ARG(2) < 0;
    ARG(1) += ARG(2);
    if (negative) return;
    ARG(2) = (int32_t)ARG(1) < 144;
    if (ARG(2) == 0) ARG(1) = 0x90;
    *H(ARG(0) + 112) = (uint16_t)ARG(1);
}


void f_0887C408(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* The end of a routine in a 0x20 frame (a0 a fighter, a1 a rec, a2 a kind): unless kind 4 or 5 with bit
 * 1 of +337 clear and the rec's +20 set, when its +0 is set and its +313 clear, +366 up by 2 to at most
 * 0x90; on reaching 0x90 exactly, 0x0887C408 (fighter, +337, 0x31). */
SFA_FUNC(0882594C, tail_366_up_to_90_c408_31) {
    ARG(3) = 4;
    int four = ARG(2) == ARG(3);
    ARG(3) = 5;
    int check = four || ARG(2) == ARG(3);
    if (check) {
        ARG(2) = (uint32_t)S8(ARG(0) + 337) & 2;
        if (ARG(2) == 0) {
            ARG(1) = (uint32_t)S16(ARG(1) + 20);
            if (ARG(1) != 0) { frame_out(c); return; }
        }
    }
    ARG(1) = *B(ARG(0));
    if (ARG(1) == 0) { frame_out(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 313);
    if (ARG(1) != 0) { frame_out(c); return; }
    ARG(1) = (uint32_t)S16(ARG(0) + 366) + 2;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 366) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(1) = (int32_t)ARG(1) < 144;
    if (ARG(1) != 0) { frame_out(c); return; }
    ARG(2) = (uint32_t)S16(ARG(0) + 366);
    ARG(1) = 0x90;
    if (ARG(2) != ARG(1)) { *H(ARG(0) + 366) = 0x90; frame_out(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 337);
    ARG(2) = 0x31; f_0887C408(c);
    frame_out(c);
}



/* (fighter): v0 = 1 when the 8-entry row for its +508 + 0x10 (below 257) and its height gap to its owner
 * (+92, below 128) at 0x08A1BF94 names a record (not 0xFF); then +192..+194 and +290 from that 4-byte
 * record at 0x08A1BD98; else v0 = 0 (leaf). */
SFA_FUNC(0886CCC0, pick_192_by_508_height) {
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(3) = (uint32_t)S16(ARG(1) + 22);
    ARG(1) = (uint32_t)S16(ARG(0) + 508);
    ARG(2) -= ARG(3);
    if ((int32_t)ARG(2) < 0) ARG(2) = 0 - ARG(2);
    ARG(1) += 0x10;
    ARG(3) = (int32_t)ARG(1) < 257;
    int ok = ARG(3) != 0;
    ARG(3) = (int32_t)ARG(2) < 128;
    if (!ok) { c->r[2] = 0; return; }
    ok = ARG(3) != 0;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 4);
    if (!ok) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 5);
    ARG(2) <<= 2;
    ARG(1) += ARG(2);
    ARG(2) = 0x08A1BF94u;
    ARG(2) = ARG(1) + ARG(2);
    ARG(2) = *B(ARG(2));
    ARG(1) = 0xFF;
    int none = ARG(2) == ARG(1);
    ARG(1) = ARG(2) << 2;
    if (none) { c->r[2] = 0; return; }
    ARG(2) = 0x08A1BD98u;
    ARG(1) += ARG(2);
    ARG(2) = *B(ARG(1));
    *B(ARG(0) + 192) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 1);
    *B(ARG(0) + 193) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 2);
    c->r[2] = 1;
    *B(ARG(0) + 194) = (uint8_t)ARG(2);
    ARG(1) = *B(ARG(1) + 3) & 0xFF;
    *H(ARG(0) + 290) = (uint16_t)ARG(1);
}

