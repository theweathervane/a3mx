/* Small adjustments made when a hit lands, and around it.
 *
 * Most take a value (damage, a count) and answer it changed. Fields keep their offsets until the hit
 * routine itself is decompiled. 0x09358410 is the hit's working record: +24 the other fighter, +44 a
 * flag.
 */
#include "../decomp.h"

#define BATTLE     0x092E1228u
#define HIT        0x09358410u
#define F_HEALTH   112
#define F_CHARACTER 338

#include "../guest_mem.h"

/* One of 48 flags of a fighter: bits 0 - 31 in the word +400, 32 on in the s16 +404. Answers the bit,
   not 0 or 1. */
SFA_FUNC(08830384, fighter_flag_400) {
    int32_t n = (int32_t)ARG(0);
    gaddr f = ARG(1);
    if (n < 32) RETURN(*W(f + 400) & (1u << (n & 31)));
    else RETURN((uint32_t)S16(f + 404) & (1u << ((n - 32) & 31)));
}

/* +586 grows by byte 27 of the hit's data; +587 is a quarter of it, or half while +588. */
SFA_FUNC(08872174, hit_add_586) {
    gaddr f = ARG(1);
    int8_t fast = S8(f + 588);
    *B(f + 586) = (uint8_t)(S8(f + 586) + *B(ARG(2) + 27));
    *B(f + 587) = (uint8_t)(S8(f + 586) >> (fast != 0 ? 1 : 2));
}

/* A fighter with +235 set and bit 7 of +307 clear: +588 and the hit record's flag are set; answers 1. */
SFA_FUNC(088723D4, hit_check_235) {
    gaddr f = ARG(0);
    if (S8(f + 235) == 0 || (*B(f + 307) & 0x80) != 0) { RETURN(0); return; }
    *B(f + 588) = 1;
    *B(HIT + 44) = 1;
    RETURN(1);
}

/* The value halved for a fighter with +135 set and +698 clear, or with +1145 set. */
SFA_FUNC(08872540, hit_halve_135) {
    gaddr f = ARG(0);
    int32_t v = (int32_t)ARG(1);
    if ((S8(f + 135) != 0 && S8(f + 698) == 0) || S8(f + 1145) != 0) v >>= 1;
    RETURN(v);
}

/* The value halved for an object of kind 0x22 with +8 set, or quartered when its owner has bit 30 of
   +792. */
SFA_FUNC(08872CD8, hit_halve_kind_22) {
    gaddr o = ARG(0);
    int32_t v = (int32_t)ARG(1);
    if (*B(o + 8) != 0 && *B(o + 2) == 0x22) v >>= (*W(*W(o + 88) + 792) & 0x40000000u) ? 2 : 1;
    RETURN(v);
}

/* The value less a sixteenth of how far the fighter's health is above the other's (nothing under 17
   above). */
SFA_FUNC(08873054, hit_less_for_the_lead) {
    int32_t v = (int32_t)ARG(1);
    int16_t lead = (int16_t)(S16(ARG(0) + F_HEALTH) - S16(*W(HIT + 24) + F_HEALTH));
    if (lead >= 17) v -= (lead >> 4) & 0x1F;
    RETURN(v);
}

/* A count as a byte; for character 0x14, 1 to 3 become 9 to 11. */
SFA_FUNC(08873448, hit_count_for_14) {
    uint32_t n = ARG(1) & 0xFF;
    if (S8(ARG(0) + F_CHARACTER) == 0x14 && n > 0 && n < 4) n = (n + 8) & 0xFF;
    RETURN(n);
}

/* When byte 117 of the second argument has bit 7: the first's +123 = -1 and, if its +8 is set, the other
   fighter's +537 = -1. */
SFA_FUNC(0887347C, hit_mark_123) {
    gaddr o = ARG(0);
    if ((*B(ARG(1) + 117) & 0x80) == 0) return;
    *B(o + 123) = 0xFF;
    if (*B(o + 8) != 0) *B(*W(HIT + 24) + 537) = 0xFF;
}

/* A fighter's +638 (unless its +8 is set): 12 with any of 0x300001 in +792, otherwise its character's
   value from 0x08A220D0. */
SFA_FUNC(08874C90, fighter_set_638) {
    gaddr f = ARG(0);
    if (*B(f + 8) != 0) return;
    *B(f + 638) = (*W(f + 792) & 0x300001u) != 0 ? 12 : *B(0x08A220D0u + (uint32_t)S8(f + F_CHARACTER));
}

/* Puts the fighter back at the start of routine 1 (steps +4 to +7 = 1, 0, 0, 0) unless it is there
   already (+7 aside); answers the second argument. */
SFA_FUNC(08877F44, fighter_to_routine_1) {
    gaddr f = ARG(0);
    if (!(*B(f + 4) == 1 && *B(f + 5) == 0 && *B(f + 6) == 0)) {
        *B(f + 4) = 1; *B(f + 7) = 0; *B(f + 6) = 0; *B(f + 5) = 0;
    }
    RETURN(ARG(1));
}

/* A move number (+656) outside 0 to 3 is put back to 0. */
SFA_FUNC(08864620, fighter_keep_move_0_3) {
    int8_t m = S8(ARG(0) + 656);
    if (m < 0 || m > 3) *B(ARG(0) + 656) = 0;
}

/* +13 (the fighter's fade slot) from the table 0x08A19622 by layout and side. */
SFA_FUNC(08864D40, fighter_set_slot) {
    gaddr f = ARG(0);
    *B(f + 13) = *B(0x08A19622u + (uint32_t)S16(BATTLE + 56) * 4u + (uint32_t)S8(f + 337));
}

/* Clears +644, +1146 and +80 (+80 set again while +251), and the opponent's +624, or +625 when the
   fighter's +122 is set. */
SFA_FUNC(0886DC3C, fighter_clear_644) {
    gaddr f = ARG(0), opponent = *W(f + 92);
    *B(f + 644) = 0;
    *B(f + 1146) = 0;
    *B(f + 80) = S8(f + 251) != 0;
    *B(opponent + (S8(f + 122) != 0 ? 625 : 624)) = 0;
}

/* The other fighter (not an object with +8) has +73 set, and this one has +588. */
SFA_FUNC(08871A44, hit_other_73_and_588) {
    gaddr other = *W(HIT + 24);
    RETURN(*B(other + 8) == 0 && S8(other + 73) != 0 && S8(ARG(0) + 588) != 0);
}

/* When the fighter at the record's +16 (not an object with +8) has +73 set, a +119 under 3 is cleared. */
SFA_FUNC(08871A84, hit_clear_119) {
    gaddr who = *W(HIT + 16), o = ARG(0);
    if (*B(who + 8) == 0 && S8(who + 73) != 0 && *B(o + 119) < 3) *B(o + 119) = 0;
}

/* ---- 0.68.0 ---- */

void f_088723D4(Cpu *c);   /* hit_check_235 */
#define CAMERA_LAYER 0x092E88A0u

/* Which way the one hit falls (+134 of the second argument): the attacker's facing; or, by byte 11 of
   the hit's data: with bit 7, away from the attacker; at 2, by which half of the screen it is in;
   otherwise the facing turned by that byte. */
SFA_FUNC(088721B8, hit_set_fall_side) {
    gaddr a = ARG(0), b = ARG(1);
    uint8_t how = *B(ARG(2) + 11);
    *B(b + 134) = *B(a + 11);
    if (how & 0x80) *B(b + 134) = S16(a + 18) < S16(b + 18);
    else if (how == 2) *B(b + 134) = S16(b + 18) - S16(CAMERA_LAYER + 18) < 193;
    else *B(b + 134) = (uint8_t)(S8(b + 134) ^ how);
}

/* +575: 3 with +637, else 2 with bit 7 of +73, else 1 when 0x088723D4 says so, else 0. */
SFA_FUNC(08872368, hit_set_575) {
    gaddr f = ARG(0), s16 = c->r[16], s17 = c->r[17];
    uint32_t v = 0;
    c->r[29] -= 0x20;
    c->r[16] = f;
    if (S8(f + 637) != 0) v = 3;
    else if (S8(f + 73) & 0x80) v = 2;
    else { c->r[17] = 0; c->r[4] = f; f_088723D4(c); if (c->r[2] != 0) v = 1; }
    *B(f + 575) = (uint8_t)v;
    c->r[29] += 0x20;
    c->r[16] = s16; c->r[17] = s17;
}

/* A hit by an object (+8 set): the one hit gets +661; and unless the object is of kind 0x17 or 0x22,
   the other fighter's +537 = 1 and the one hit's = -1, and (for a hit with byte 117 not 0xFF, health
   left, and the object's +271 set) BATTLE + 28 to + 30 = 15, 2, 2. */
SFA_FUNC(088724C0, hit_by_object) {
    gaddr o = ARG(0), f = ARG(1);
    if (*B(o + 8) == 0) return;
    *B(f + 661) = 1;
    if (*B(o + 2) == 0x17 || *B(o + 2) == 0x22) return;
    *B(*W(HIT + 24) + 537) = 1;
    *B(f + 537) = 0xFF;
    if (*B(f + 117) == 0xFF || S16(f + F_HEALTH) < 0 || S8(o + 271) == 0) return;
    *B(BATTLE + 28) = 0xF; *B(BATTLE + 29) = 2; *B(BATTLE + 30) = 2;
}

/* Damage by the other fighter's ISM (+386): a fifth less for 1, the value never under
   1, a fifth more for the others unless the hit's byte 19 is 2 (never over 127), unchanged for 0;
   then one less while the other's +308 is set, never under 1. Values of 0 or less are left. */
SFA_FUNC(08872C50, hit_damage_by_ism) {
    gaddr other = *W(HIT + 24);
    int32_t v = (int32_t)ARG(1);
    if (v > 0) {
        int32_t fifth = v / 5;
        int8_t ism = S8(other + 386);
        if (ism == 1) { v -= fifth; if (v <= 0) v = 1; }
        else if (ism != 0 && *B(ARG(0) + 19) != 2) { v += fifth; if (v >= 128) v = 0x7F; }
    }
    if (S8(other + 308) != 0) { v -= 1; if (v <= 0) v = 1; }
    RETURN(v);
}

/* The value scaled by +644 of the one hit (or of the first argument, when the one hit has +235 without
   bit 7 of +307 and the first's is set): doubled for 1, a quarter more for 2, a half more for 3. Not
   for objects (+8). */
SFA_FUNC(088732E0, hit_scale_by_644) {
    gaddr a = ARG(0), f = ARG(1);
    int32_t v = (int32_t)ARG(2);
    if (*B(a + 8) == 0) {
        int8_t k = S8(f + 644);
        if (S8(f + 235) != 0 && S8(a + 644) != 0 && (*B(f + 307) & 0x80) == 0) k = S8(a + 644);
        if (k == 1) v = (int32_t)((uint32_t)v << 1);
        else if (k == 2) v += v >> 2;
        else if (k == 3) v += v >> 1;
    }
    RETURN(v);
}

/* ---- 0.77.0 ---- */

/* (attacker, defender, hit, v): the damage of a hit: v (or the attacker's +260 when set) through the
   ISM and kind-0x22 adjustments; then, unless that leaves 0 (bits 0 - 6), the s8 from 0x08A1C0C8 by it
   and the hit record fighter's CPU level (+375), three quarters for a hit whose +19 is 2, at least 1,
   half as much more with the hit record fighter's +309, scaled by +644 and kept under 128. */
SFA_FUNC(08872B54, hit_damage) {
    gaddr a = ARG(0), d = ARG(1), hit = ARG(2), other = *W(HIT + 24);
    gaddr s[5] = { c->r[16], c->r[17], c->r[18], c->r[19], c->r[20] };
    uint32_t v = ARG(3);
    c->r[29] -= 0x30;
    c->r[16] = hit; c->r[17] = d; c->r[18] = a; c->r[19] = other; c->r[20] = HIT;
    if (S8(a + 260) != 0) v = (uint32_t)(int32_t)S8(a + 260);
    v = CALL2(f_08872C50, hit, v);
    v = CALL2(f_08872CD8, a, v) & 0x7F;
    if (v != 0) {
        int32_t n = S8(0x08A1C0C8u + (v << 5) + (uint32_t)(int32_t)S8(*W(HIT + 24) + 375));
        if (*B(hit + 19) == 2) n = (n >> 1) + (n >> 2);
        if (n == 0) n = 1;
        if (S8(other + 309) != 0) n += n >> 1;
        n = (int32_t)CALL3(f_088732E0, a, d, (uint32_t)n);
        v = (uint32_t)(n < 128 ? n : 0x7F);
    }
    c->r[29] += 0x30;
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2]; c->r[19] = s[3]; c->r[20] = s[4];
    RETURN(v);
}

/* ---- 0.80.0 ---- */

/* (attacker, defender, hit): the frames both fighters are held (+127 of each) from the pair at
   0x08A21EC4 by the hit's +16 (the second half of it for a defender with +117 bit 7); none for +16
   with bit 7, and nothing while the attacker's +136. A defender with +590 holds at least 16 each; one
   with +637 half (the defender's only for a hit not from an object, +8); while the hit record's +46,
   16 more each, at most 30. */
SFA_FUNC(0887223C, hit_hold_frames) {
    gaddr a = ARG(0), d = ARG(1);
    uint8_t k = *B(ARG(2) + 16);
    if (k & 0x80) { *B(a + 127) = 0; *B(d + 127) = 0; return; }
    if (S8(a + 136) != 0) return;
    gaddr p = 0x08A21EC4u + k * 4u;
    if (*B(d + 117) & 0x80) p += 2;
    if (S8(d + 590) != 0) {
        int8_t v = S8(p);
        *B(a + 127) = (uint8_t)(v < 16 ? 16 : v);
        v = S8(p + 1);
        *B(d + 127) = (uint8_t)(v < 16 ? 16 : v);
        return;
    }
    if (S8(d + 637) == 0) {
        *B(a + 127) = (uint8_t)S8(p);
        *B(d + 127) = (uint8_t)S8(p + 1);
    } else {
        *B(a + 127) = (uint8_t)(S8(p) >> 1);
        if (*B(a + 8) == 0) *B(d + 127) = (uint8_t)(S8(p + 1) >> 1);
    }
    if (*B(HIT + 46) == 0) return;
    *B(a + 127) = (uint8_t)(S8(a + 127) + 16);
    *B(d + 127) = (uint8_t)(S8(d + 127) + 16);
    if (S8(a + 127) >= 31) *B(a + 127) = 0x1E;
    if (S8(d + 127) >= 31) *B(d + 127) = 0x1E;
}

/* ---- 0.82.0 ---- */

void f_08821368(Cpu *c);   /* a random number */

/* (attacker, v): v lessened by the count of hits in a row (+126; the s8 at 0x08A21F5E, 3 from 16 on):
   0 halves it, 1 takes a quarter off, 2 an eighth, 3 a sixteenth, 4 a 32nd. +669 / +670 become 4 /
   10 unless +670 is 11. Only for a human attacker pressing a button (+760) against a CPU or an idle
   human, while the hit record's +44 is clear; in Training the side the flags at 0x0950FF70 name does it
   always (with bit 7, at random). */
SFA_FUNC(08873160, hit_scale_by_count) {
    gaddr a = ARG(0), other = *W(HIT + 24);
    int32_t v = (int32_t)ARG(1);
    gaddr s[4] = { c->r[16], c->r[17], c->r[18], c->r[19] };
    c->r[29] -= 0x20;
    c->r[16] = (uint32_t)v; c->r[17] = a; c->r[18] = other; c->r[19] = HIT;
    int scale = 0;
    if (S8(0x08E75910u + 114) == 2) {   /* GAME + 114, the mode: Training */
        uint8_t flags = *B(0x0950FF70u);
        if (flags & (1u << (S8(a + 337) & 31))) {
            if ((flags & 0x80) == 0) scale = 1;
            else { f_08821368(c); if (c->r[2] & 0x80) scale = 1; }
        }
    }
    if (!scale) {
        if (S8(a + 373) != 0 || *B(HIT + 44) != 0 || *H(a + 760) == 0) goto done;
        if (S8(other + 373) == 0 && *H(other + 760) != 0) goto done;
    }
    if (S8(a + 670) != 0xB) { *B(a + 669) = 4; *B(a + 670) = 0xA; }
    int8_t n = S8(a + 126);
    uint32_t k = n < 16 ? (uint32_t)(int32_t)S8(0x08A21F5Eu + (uint32_t)(int32_t)n) : 3;
    switch (k) {
    case 0: v >>= 1; break;
    case 1: v -= v >> 2; break;
    case 2: v -= v >> 3; break;
    case 3: v -= v >> 4; break;
    case 4: v -= v >> 5; break;
    default: break;
    }
done:
    c->r[29] += 0x20;
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2]; c->r[19] = s[3];
    RETURN(v);
}

void f_0886E3CC(Cpu *c);   /* fighter_call_08805310_by_kind (state.c) */

/* (attacker, defender, hit): 0x0886E3CC for the defender (and for some kinds the hit record's fighter
   too) with a kind and a length: 10 / 0x80 for a defender at health -1; with the hit record's +72, 9 /
   0x10 when the defender's +590 has the bit for its +122, else 7 / 5 for both; with +588, 9 and its
   +127; otherwise by the hit's +19: 0 → 8, 1 → 9 for both, 2 → 10 for both, with the length from the
   u16 at 0x08A1FF60 by the hit record fighter's +194 (entry 16 for a +194 of 2 with kind 2). */
SFA_FUNC(08874CDC, hit_pad_effects) {
    gaddr d = ARG(1), hit = ARG(2), other = *W(HIT + 24);
    gaddr s[4] = { c->r[16], c->r[17], c->r[18], c->r[19] };
    uint32_t k1 = 0xFF, len1 = 0, k2 = 0xFF, len2 = 0;
    c->r[29] -= 0x30;
    c->r[16] = d; c->r[19] = 0xFF;
    if (S16(d + 112) == -1) { k2 = 10; len2 = 0x80; }
    else if (*B(HIT + 72) != 0) {
        if (S8(d + 590) & (1 << (S8(d + 122) & 31))) { k2 = 9; len2 = 0x10; }
        else { k2 = 7; len2 = 5; k1 = 7; len1 = 5; }
    } else if (S8(d + 588) != 0) { k2 = 9; len2 = *B(d + 127); }
    else {
        uint8_t q = *B(hit + 19);
        int32_t which = S8(other + 194);
        if (q == 0) { k2 = 8; len2 = *H(0x08A1FF60u + (uint32_t)(which * 2)) & 0xFF; }
        else if (q == 1) { k2 = 9; len2 = *H(0x08A1FF60u + (uint32_t)(which * 2)) & 0xFF; k1 = k2; len1 = len2; }
        else if (q == 2) {
            k2 = 10; k1 = 10;
            len2 = (which == 2 ? *H(0x08A1FF60u + 32) : *H(0x08A1FF60u + (uint32_t)(which * 2))) & 0xFF;
            len1 = len2;
        }
    }
    c->r[17] = k2; c->r[18] = len2;
    if (k1 != 0xFF) { c->r[4] = other; c->r[5] = k1; c->r[6] = len1; f_0886E3CC(c); }
    if (k2 != 0xFF) { c->r[4] = d; c->r[5] = k2; c->r[6] = len2; f_0886E3CC(c); }
    c->r[29] += 0x30;
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2]; c->r[19] = s[3];
}

/* ---- a hit lands on a fighter ----------------------------------------------------------------- */

void f_0886B4D4(Cpu *c);   /* (fighter): its object */
void f_088647C4(Cpu *c); void f_08864D40(Cpu *c); void f_08864620(Cpu *c);
void f_0885C8A8(Cpu *c);   /* (fighter): the block's second step */
void f_0885C2B4(Cpu *c);   /* (fighter): the opponent's side of a hit */
void rt_call_indirect(Cpu *c, uint32_t addr);

#define B_LAYOUT       56            /* s16: the line-up; 0 with no partners */
#define B_FIRST_HIT    53            /* s8: set at the round's first hit */
#define F_GAUGE        366           /* s16 */
#define F_HIT_KIND     117           /* u8: 0xFF a block */
#define F_SIDE_BITS    337           /* bit 1: the second side */
#define F_OPPONENT     92
#define HIT_COSTS      0x08A19884u   /* s8 by +808, for the choice 1 */
#define HIT_STARTS     0x08A197C4u   /* each kind of hit's start */
#define FIGHTER_N(n)   (0x092E3EA0u + (uint32_t)(n) * 0x498u)

/* The gauge pays a cost, down to 0 at most. */
static void gauge_pay(gaddr fighter, int32_t cost) {
    int32_t v = S16(fighter + F_GAUGE) - cost;
    *H(fighter + F_GAUGE) = (uint16_t)v;
    if ((int16_t)v < 0) *H(fighter + F_GAUGE) = 0;
}
static uint32_t on_fighter(Cpu *c, GuestFunc fn, gaddr fighter) { ARG(0) = fighter; fn(c); return c->r[2]; }

/* (fighter): a hit lands on it: the next step. With +595 clear it takes +588, and a set one gives its
   object +356 = 0xC. Character 0xA drops +654 and +656; character 0x1C sets +820 and +824. Then
   0x088647C4, 0x08864D40 and 0x08864620. A pending cost (+252) clears +251, +252 and +502 and is paid
   from the gauge: 0x48, or for the choice 1 the byte from HIT_COSTS by +808; with partners both
   fighters of its side pay. A block goes to the block's second step. Any other hit: the opponent's
   side of it (with partners both of the other side), at the round's first hit its object's +356 = 8,
   and the hit's own start (HIT_STARTS). */
SFA_FUNC(08866598, hit_lands) {
    gaddr fighter = ARG(0);
    uint8_t step = *B(fighter + 7);
    int32_t had = S8(fighter + 595);
    *B(fighter + 7) = (uint8_t)(step + 1);
    if (had == 0) {
        int32_t v = S8(fighter + 588);
        *B(fighter + 595) = (uint8_t)v;
        if (v != 0) *B(on_fighter(c, f_0886B4D4, fighter) + 356) = 0xC;
    }
    int32_t who = S8(fighter + F_CHARACTER);
    if (who == 0xA && S8(fighter + 654) != 0) { *B(fighter + 654) = 0; *B(fighter + 656) = 0; }
    if (who == 0x1C) { *W(fighter + 820) = 1; *W(fighter + 824) = 1; }
    on_fighter(c, f_088647C4, fighter);
    on_fighter(c, f_08864D40, fighter);
    on_fighter(c, f_08864620, fighter);
    int second_side = (S8(fighter + F_SIDE_BITS) & 2) != 0;
    if (S16(fighter + 252) != 0) {
        *B(fighter + 251) = 0;
        *H(fighter + 252) = 0;
        *B(fighter + 502) = 0;
        int32_t n = S16(fighter + 808);
        int32_t cost = 0x48;
        if (n != 0 && S8(fighter + 386) == 1) cost = S8(HIT_COSTS + (uint32_t)n);
        if (S16(BATTLE + B_LAYOUT) == 0) gauge_pay(fighter, cost);
        else if (!second_side) { gauge_pay(FIGHTER_N(0), cost); gauge_pay(FIGHTER_N(1), cost); }
        else { gauge_pay(FIGHTER_N(2), cost); gauge_pay(FIGHTER_N(3), cost); }
    }
    if (*B(fighter + F_HIT_KIND) == 0xFF) { on_fighter(c, f_0885C8A8, fighter); return; }
    if (S16(BATTLE + B_LAYOUT) == 0) on_fighter(c, f_0885C2B4, *W(fighter + F_OPPONENT));
    else if (!second_side) { on_fighter(c, f_0885C2B4, FIGHTER_N(2)); on_fighter(c, f_0885C2B4, FIGHTER_N(3)); }
    else { on_fighter(c, f_0885C2B4, FIGHTER_N(0)); on_fighter(c, f_0885C2B4, FIGHTER_N(1)); }
    if (S8(BATTLE + B_FIRST_HIT) == 0) {
        *B(BATTLE + B_FIRST_HIT) = 0xFF;
        *B(on_fighter(c, f_0886B4D4, fighter) + 356) = 8;
    }
    ARG(0) = fighter;
    rt_call_indirect(c, *W(HIT_STARTS + ((uint32_t)*B(fighter + F_HIT_KIND) << 2)));
}

/* (fighter): its guard and hit marks: with +308 set the opponent's +127 and its +573 cleared; else by
   its strength: light 0 / 4, medium 4 / 0xA, heavy 6 / 0x12. */
SFA_FUNC(088D4094, level_marks) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    static const uint8_t mark[3] = { 0, 4, 6 }, own[3] = { 4, 0xA, 0x12 };
    if (S8(fighter + 308) != 0) { *B(other + 127) = 0; *B(fighter + 573) = 0; return; }
    int32_t strength = S8(fighter + 194);
    if (strength < 0 || strength > 2) return;
    *B(other + 127) = mark[strength]; *B(fighter + 573) = own[strength];
}

/* ---- the combo voice -------------------------------------------------------------------------- */

void f_0887C408(Cpu *c);   /* (fighter, side, n): a cue */

#define COMBO_COUNT    0x092D9EECu   /* u8: counts down, wrapping at 0x3F; the cue reads +1 */

/* (hit spark): 1 when it does not count (a level from 3, +78 set, or +139 set / pending past state 1);
   0 while its owner's +237 is set (a pending +139 cleared then); else the combo voice 0x3E from the
   owner's side with the shared counter in COMBO_COUNT + 1 for the cue, +139 = 1 and 1. */
SFA_FUNC(088801F8, hit_combo_voice) {
    gaddr spark = ARG(0), owner = *W(spark + 88);
    if (*B(spark + 3) >= 3 || S8(spark + 78) != 0) { RETURN(1); return; }
    int32_t counted = S8(spark + 139);
    if (counted < 0 && *B(spark + 4) < 2) {
        if (S8(owner + 237) != 0) *B(spark + 139) = 0;
        RETURN(0);
        return;
    }
    if (counted != 0) { RETURN(1); return; }
    if (S8(owner + 237) != 0) { RETURN(0); return; }
    *B(COMBO_COUNT) = (uint8_t)(*B(COMBO_COUNT) - 1);
    if (*B(COMBO_COUNT) & 0x80) *B(COMBO_COUNT) = 0x3F;
    uint32_t now = *B(COMBO_COUNT), before = *B(COMBO_COUNT + 1);
    *B(COMBO_COUNT + 1) = (uint8_t)now;
    ARG(0) = owner; ARG(1) = (uint32_t)(int32_t)S8(owner + 337); ARG(2) = 0x3E; f_0887C408(c);
    *B(COMBO_COUNT + 1) = (uint8_t)before;
    *B(spark + 139) = 1;
    RETURN(1);
}

/* ---- the block's first step, and the taunt's wait --------------------------------------------- */

void f_0885D3F8(Cpu *c);   /* (fighter): the block's start */
void f_08861724(Cpu *c);   /* (fighter, n): an animation */
void f_0885D5D4(Cpu *c);   /* (fighter): the wait for the store */
void f_0885CF5C(Cpu *c);   /* (fighter): the throwing taunt may start */
void f_08863F80(Cpu *c); void f_088619EC(Cpu *c); void f_0885D164(Cpu *c);
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_0886E3CC(Cpu *c);   /* (fighter, a, b): the shake */

#define TAUNT_SHAKES   0x08A17FC8u   /* s16 by the wait's count */

/* (fighter): the block's first step: the next step and its start; with something stored (+816) step 3
   instead, the cue 0x205, the animation 0x2B (0x2C crouching) and the wait for the store. */
SFA_FUNC(0885D36C, block_first) {
    gaddr fighter = ARG(0);
    uint8_t step = *B(fighter + 7);
    uint32_t store = *W(fighter + 816);
    *B(fighter + 7) = (uint8_t)(step + 1);
    if (store == 0) { ARG(0) = fighter; f_0885D3F8(c); return; }
    int8_t side = S8(fighter + 337);
    *B(fighter + 7) = 3;
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)side; ARG(2) = 0x205; f_0887C408(c);
    ARG(0) = fighter; ARG(1) = S8(fighter + 696) != 0 ? 0x2C : 0x2B; f_08861724(c);
    ARG(0) = fighter; f_0885D5D4(c);
}

/* (fighter): the taunt's wait (+127): while it runs, the throwing taunt may start, and with the
   opponent's +251 set 0x08863F80; ticked once it has (+691), else it shakes (+268 from TAUNT_SHAKES by
   the count, turned by +134) and 0x088619EC. When it runs out the next part: with +691 step 4 and a
   shake for both fighters (9, 16), else step 0 and 0x0885D164. */
SFA_FUNC(0885CE44, taunt_wait) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    int32_t t = S8(fighter + 127) - 1;
    *B(fighter + 127) = (uint8_t)t;
    if ((int8_t)t < 0) {
        uint32_t part = (uint32_t)*B(fighter + 6) + 1;
        if (S8(fighter + 691) == 0) {
            *B(fighter + 6) = (uint8_t)part; *B(fighter + 7) = 0; *B(fighter + 127) = 0;
            ARG(0) = fighter; f_0885D164(c);
        } else {
            *B(fighter + 6) = (uint8_t)part; *B(fighter + 7) = 4; *B(fighter + 691) = 0; *B(fighter + 127) = 0;
            ARG(0) = fighter; ARG(1) = 9; ARG(2) = 0x10; f_0886E3CC(c);
            ARG(0) = other; ARG(1) = 9; ARG(2) = 0x10; f_0886E3CC(c);
        }
        return;
    }
    ARG(0) = fighter; f_0885CF5C(c);
    if (S8(other + 251) != 0) { ARG(0) = fighter; f_08863F80(c); }
    if (S8(fighter + 691) != 0) { ARG(0) = fighter; f_08861848(c); return; }
    int32_t v = S16(TAUNT_SHAKES + (uint32_t)(S8(fighter + 127) * 2));
    *H(fighter + 268) = (uint16_t)(S8(fighter + 134) != 0 ? -v : v);
    ARG(0) = fighter; f_088619EC(c);
}

#define REACTIONS      0x08A21C10u   /* a hit's handler by the defender's reaction (its +296's +5, from 4) */

/* (a, defender, c): the handler for the defender's reaction. */
SFA_FUNC(08870AF8, hit_by_reaction) {
    gaddr defender = ARG(1);
    ARG(4) = 0x08A21C20u;
    uint32_t handler = *W(REACTIONS + ((uint32_t)*B(*W(defender + 296) + 5) << 2));
    ARG(3) = handler;
    rt_call_indirect(c, handler);
}

/* ---- the hit's push and damage counted into a fighter ---- */

#define GAME_H         0x08E75910u
#define G_MODE_H       114           /* s8: 2 the mode with its own settings */
#define MODE_SETTINGS  0x0950FF60u   /* +9: hits count in mode 2 */
#define B_LAYOUT_H     56
#define F_NO_COUNT     313           /* s8 */
#define F_STATUS_792   792           /* a word: 0x00820010 bits stop the count */
#define F_AIR_H        73
#define F_CROUCH_H     696
#define F_COUNT_LIMIT  556           /* s8 */
#define F_COUNTED      557           /* s8 */
#define F_COUNTED_ALL  559           /* s8 */
#define F_LAST_COUNT   650
#define F_OVER_BITS    590           /* s8: a bit by attack slot (+122) once past the limit */
#define F_ATTACK_SLOT_H 122
#define F_OVER         573
#define R_LEVEL        8             /* the hit record's own strength */
#define R_KIND         19            /* 0 a normal hit, 2 three quarters */
#define R_STRENGTH     26            /* 0x80: not counted */
#define PUSH_TABLE     0x08A1ECDCu   /* s8 rows: +0x700 the special ones, +0xB00 crouching, +0xC00 standing */

void f_08871CA4(Cpu *c);   /* (n): spread */
void f_08871D60(Cpu *c);   /* (other, fighter, hit, n): scaled */
void f_08871E40(Cpu *c);   /* (fighter, n): pushed by +647 */
void f_08871ED0(Cpu *c);   /* (fighter, n): cut by a guard */

/* (fighter, hit): the hit's push and damage into the fighter, unless hits are off (mode 2's setting,
   partners, +313, the +792 flags or a strength of 0x80): the strength (the record's own without one;
   halved when the attacker is an object) through the push table by the hit's kind and the attacker's
   stance, spread, scaled, pushed and cut by a guard; at least 1, added to the counts and kept in +650;
   past the limit the attack slot's bit in +590 and +573 set. */
SFA_FUNC(08871AC4, fighter_take_hit_amount) {
    gaddr fighter = ARG(0), hit = ARG(1);
    gaddr other = *W(HIT + 24);
    if (S8(GAME_H + G_MODE_H) == 2 && *B(MODE_SETTINGS + 9) == 0) return;
    if (S16(BATTLE + B_LAYOUT_H) != 0 || S8(fighter + F_NO_COUNT) != 0) return;
    if (*W(fighter + F_STATUS_792) & 0x00820010u) return;
    uint32_t strength = *B(hit + R_STRENGTH);
    if (strength == 0x80) return;
    uint32_t kind = *B(hit + R_KIND);
    strength = (strength != 0 ? strength : *B(hit + R_LEVEL)) & 0x7F;
    uint32_t n = *B(other + 8) != 0 ? strength >> 1 : strength;
    if (kind == 0) {
        if (S8(other + F_AIR_H) != 0) n >>= 1;
        else n = (uint32_t)(int32_t)S8(PUSH_TABLE + (n & 0x7F) + (S8(other + F_CROUCH_H) != 0 ? 0xB00u : 0xC00u));
    } else {
        if (kind == 2) n = (n >> 1) + (n >> 2);
        n = (uint32_t)(int32_t)S8(PUSH_TABLE + n + 0x700) & 0x7F;
    }
    ARG(0) = n; f_08871CA4(c);
    ARG(0) = other; ARG(1) = fighter; ARG(2) = hit; ARG(3) = c->r[2]; f_08871D60(c);
    ARG(0) = fighter; ARG(1) = c->r[2]; f_08871E40(c);
    ARG(0) = fighter; ARG(1) = c->r[2]; f_08871ED0(c);
    uint32_t amount = c->r[2] != 0 ? c->r[2] : 1;
    *B(fighter + F_COUNTED) = (uint8_t)(S8(fighter + F_COUNTED) + (int32_t)amount);
    *B(fighter + F_LAST_COUNT) = (uint8_t)amount;
    *B(fighter + F_COUNTED_ALL) = (uint8_t)(S8(fighter + F_COUNTED_ALL) + (int32_t)amount);
    if (S8(fighter + F_COUNT_LIMIT) < S8(fighter + F_COUNTED)) {
        *B(fighter + F_OVER_BITS) = (uint8_t)(S8(fighter + F_OVER_BITS) | (1 << (S8(fighter + F_ATTACK_SLOT_H) & 31)));
        *B(fighter + F_OVER) = 1;
    }
}

/* ---- a hit's damage ---- */

#define F_LEVEL_D      375           /* s8: its level, a column of the base table */
#define F_ISM_D        386
#define F_309          309
#define F_COMBO_D      126           /* s8 */
#define F_637          637
#define F_GUARD_STATE  777
#define R_ROW          29            /* the hit's combo row */
#define BASE_DAMAGE    0x08A1D0C8u   /* s8 [character][32 levels] */
#define COMBO_ROWS     0x08A21820u   /* s8 [row][32] */
#define LOW_LIFE_1     0x08A1DB48u   /* s8 [32] random terms at 48 or less */
#define LOW_LIFE_2     0x08A1DB68u   /* s8 [32] at 16 or less */
#define BY_TOTAL       0x08A1DC5Cu   /* s8 [33][128] strength by total */

void f_08873054(Cpu *c);   /* (fighter, n): less for the lead in health */
void f_08873094(Cpu *c);   /* (hit, n): scaled by the setting */
void f_08873160(Cpu *c);   /* (fighter, n): scaled by the hit count */
void f_08821368(Cpu *c);   /* (): a random number */

/* (fighter, hit, strength): a hit's damage, 1 - 127 (0 for no strength). The total: the base by
   character and level (less 4 for ISM -1 and 24 with +309, less for a lead in health), the combo's row
   (from a combo of 31 the last; with +637 row 1) and, at 48 or less health, a random term (another at
   16 or less). The strength (x 4 against an opponent guarding with +792's 0x200, 0 - 127) through the
   table by the total (to 32), or the push table's entry added for a negative total; then scaled by
   the setting and the hit count. */
SFA_FUNC(08872D20, hit_damage_total) {
    gaddr fighter = ARG(0), hit = ARG(1);
    uint32_t strength = ARG(2);
    gaddr opponent = *W(HIT + 24);
    if (strength == 0) { RETURN(0); return; }
    int32_t base = S8(BASE_DAMAGE + (uint32_t)(S8(fighter + F_CHARACTER) << 5) + (uint32_t)(int32_t)S8(fighter + F_LEVEL_D));
    if (S8(fighter + F_ISM_D) == -1) base -= 4;
    if (S8(fighter + F_309) != 0) base -= 24;
    ARG(0) = fighter; ARG(1) = (uint32_t)base; f_08873054(c);
    uint32_t total = c->r[2];
    int32_t combo = S8(fighter + F_COMBO_D);
    c->r[2] = (uint32_t)combo;
    int32_t row;
    if (combo >= 31) row = 31;
    else if (S8(fighter + F_637) != 0) row = S8(COMBO_ROWS + (uint32_t)combo + 32);
    else row = S8(COMBO_ROWS + ((uint32_t)*B(hit + R_ROW) << 5) + (uint32_t)combo);
    total += (uint32_t)row;
    if (S16(fighter + F_HEALTH) <= 0x30) {
        f_08821368(c);
        total += (uint32_t)(int32_t)S8(LOW_LIFE_1 + (c->r[2] & 0x1F));
        if (S16(fighter + F_HEALTH) <= 0x10) {
            f_08821368(c);
            total += (uint32_t)(int32_t)S8(LOW_LIFE_2 + (c->r[2] & 0x1F));
        }
    }
    if ((*W(opponent + 792) & 0x200) && *B(opponent + 5) != 1 && *B(opponent + 6) != 8 && S8(opponent + F_GUARD_STATE) != 0)
        strength <<= 2;
    if ((int32_t)strength < 0) strength = 0;
    if ((int32_t)strength >= 128) strength = 0x7F;
    int32_t by = (int32_t)total;
    uint32_t n;
    if (by >= 0) {
        if (by > 32) by = 32;
        n = (uint32_t)(int32_t)S8(BY_TOTAL + strength + (((uint32_t)by & 0xFF) << 7)) & 0xFF;
    } else {
        by = -by;
        if (by > 32) by = 32;
        n = (strength + (uint32_t)(int32_t)S8(0x08A1ECDCu + strength + (((uint32_t)by & 0x7F) << 7))) & 0xFF;
    }
    ARG(0) = hit; ARG(1) = n; f_08873094(c);
    ARG(0) = fighter; ARG(1) = c->r[2]; f_08873160(c);
    uint32_t damage = c->r[2];
    if ((int32_t)damage >= 128) damage = 0x7F;
    if (damage == 0) damage = 1;
    RETURN(damage);
}

/* ---- the push a fighter takes ---- */

#define F_PUSH_ROW     647           /* s8 */
#define F_ISM_H        386

/* (fighter, n): n pushed by the table's row 4 x +647 (16 less for character 0x1B with ISM 1), at most
   32 either way: a row from 0 takes away, a negative one adds. */
SFA_FUNC(08871E40, fighter_push_by_647) {
    gaddr fighter = ARG(0);
    uint32_t n = ARG(1);
    int32_t row = S8(fighter + F_CHARACTER) == 0x1B && S8(fighter + F_ISM_H) == 1 ? -16 : 0;
    row += S8(fighter + F_PUSH_ROW) * 4;
    if (row >= 0) {
        if (row > 32) row = 32;
        RETURN(n - (uint32_t)(int32_t)S8(((uint32_t)row << 7) + n + PUSH_TABLE));
    } else {
        row = -row;
        if (row > 32) row = 32;
        RETURN(n + (uint32_t)(int32_t)S8(((uint32_t)row << 7) + n + PUSH_TABLE));
    }
}

/* ---- the push's spread, and a hit's score ---- */

#define PUSH_ROWS      0x08A1DB88u   /* s8 by the attacker's character: the push table's row */
#define SPREAD_ROWS    0x08A1DBB2u   /* s8 by character: the spread's row */
#define SPREADS        0x08A1DBDCu   /* s8 [row][32] */
#define F_308          308
#define HIT_SCORES     0x08A21F6Eu   /* s8 by the hit's level, to 63 */
#define HIT_SCORES_308 0x08A21FAEu
#define B_NO_SCORE_H   61

void f_088211CC(Cpu *c);   /* (points, fighter): added to its score */

/* (n): n pushed by the attacker's row of the push table (a negative row adds) plus a random spread by
   its character; at least 1. */
SFA_FUNC(08871CA4, push_with_spread) {
    uint32_t n = ARG(0);
    int32_t character = S8(*W(HIT + 24) + F_CHARACTER);
    int32_t row = S8(PUSH_ROWS + (uint32_t)character);
    int negative = row < 0;
    if (negative) row = -row;
    int32_t push = S8(((uint32_t)row << 7) + n + PUSH_TABLE);
    if (negative) push = -push;
    uint32_t pushed = n + (uint32_t)push;
    uint32_t spread_row = (uint32_t)(int32_t)S8(SPREAD_ROWS + (uint32_t)character) << 5;
    ARG(0) = (uint32_t)(int32_t)S8(SPREAD_ROWS + (uint32_t)character);
    f_08821368(c);
    int32_t total = (int32_t)(pushed + (uint32_t)(int32_t)S8(spread_row + (c->r[2] & 0x1F) + SPREADS));
    RETURN((uint32_t)(total <= 0 ? 1 : total));
}

/* (object, hit): the hit's score (its level, to 63, from the attacker's table) to the attacker, unless
   scores are off, the attacker is a computer, or the object reacts specially without +135. */
SFA_FUNC(088734B4, score_for_hit) {
    gaddr o = ARG(0), hit = ARG(1), attacker = *W(HIT + 24);
    if (S8(BATTLE + B_NO_SCORE_H) != 0 || S8(attacker + 373) != 0) return;
    if (S8(o + 135) == 0 && (*B(o + 117) & 0x80)) return;
    uint32_t level = *B(hit + 8) & 0x7F;
    if ((int32_t)level >= 64) level = 0x3F;
    gaddr scores = S8(attacker + F_308) != 0 ? HIT_SCORES_308 : HIT_SCORES;
    ARG(0) = (uint32_t)(int32_t)S8(scores + level); ARG(1) = attacker;
    f_088211CC(c);
}

/* ---- damage scaled by the move and the fighter's state ---- */

#define MOVE_SCALES    0x08A21E8Cu   /* s8 by the move's +21 x 4 + the frame's +5 */
#define F_STATUS_D     792

/* (attacker, defender, move, n): n scaled by the move's row for the defender's frame (1: x 1.25, else
   x 1.5), then by the attacker's state (0x4000 x 1.375, 0x40000 x 3, 0x20000 x 2.5, 0x10000 x 2,
   0x40 x 1.375). */
SFA_FUNC(08871D60, damage_scale) {
    gaddr attacker = ARG(0), defender = ARG(1), move = ARG(2);
    uint32_t n = ARG(3);
    int32_t row = S8(MOVE_SCALES + (uint32_t)*B(move + 21) * 4 + *B(*W(defender + 296) + 5));
    uint32_t flags = *W(attacker + F_STATUS_D);
    if (row != 0) n = row == 1 ? n + (n >> 2) : n + (n >> 1);
    if (flags & 0x4000) n = (n >> 2) + (n >> 3) + n;
    else if (flags & 0x40000) n = n + (n << 1);
    else if (flags & 0x20000) n = n + (n >> 1) + n;
    else if (flags & 0x10000) n = n + n;
    else if (flags & 0x40) n = (n >> 2) + (n >> 3) + n;
    RETURN(n);
}

/* ---- a hit's reaction by kind ---- */

void f_08871508(Cpu *c); void f_08871564(Cpu *c); void f_088715C0(Cpu *c);   /* below +724 */
void f_08871678(Cpu *c); void f_088716D4(Cpu *c); void f_08871730(Cpu *c);   /* the others */

/* (fighter, hit): the reaction by the hit's kind (+13: 0, 1, the rest) and whether +722 is below +724. */
SFA_FUNC(08871420, hit_reaction) {
    gaddr f = ARG(0), x = ARG(1);
    static const GuestFunc LOWER[3] = { f_08871508, f_08871564, f_088715C0 };
    static const GuestFunc OTHER[3] = { f_08871678, f_088716D4, f_08871730 };
    uint32_t kind = *B(x + 13) < 2 ? *B(x + 13) : 2;
    int lower = (int32_t)*H(f + 722) < (int32_t)*H(f + 724);
    ARG(0) = f; ARG(1) = x; ARG(2) = x;
    (lower ? LOWER : OTHER)[kind](c);
}


static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, other, rec): v0 = 1 when its +8 is clear, the two face different ways (+11), the rec's +19
 * is not 2 and its +696 is clear; then the byte at 0x0935843D = 1 and the other's handler (+416's
 * +140 first word) called on it; else v0 = 0 (0x20 frame). */
SFA_FUNC(08870D74, check_then_other_handler) {
    c->r[29] -= 0x20;
    ARG(3) = *B(ARG(0) + 8);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) == 0) {
        ARG(3) = *B(ARG(0) + 11);
        c->r[8] = *B(ARG(1) + 11);
        if (ARG(3) != c->r[8]) {
            ARG(2) = *B(ARG(2) + 19);
            ARG(3) = 2;
            if (ARG(2) != 2) {
                ARG(0) = (uint32_t)S8(ARG(0) + 696);
                int set = ARG(0) != 0;
                ARG(2) = 0x09360000u;
                if (!set) {
                    ARG(0) = 1;
                    ARG(2) -= 0x7BF0;
                    *B(ARG(2) + 45) = 1;
                    ARG(2) = *W(ARG(1) + 416);
                    ARG(0) = ARG(1);
                    ARG(1) = *W(ARG(2) + 140);
                    ARG(1) = *W(ARG(1));
                    rt_call_indirect(c, ARG(1));
                    c->r[2] = 1;
                    frame_out(c);
                    return;
                }
            }
        }
    }
    c->r[2] = 0;
    frame_out(c);
}


static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, other, rec): v0 = 1 when its +8 is clear, the two face different ways (+11), the rec's +19
 * is not 2 and its +696 is set; then the byte at 0x0935843D = 1 and the other's handler (+416's +140
 * first word) called on it; else v0 = 0 (0x20 frame). */
SFA_FUNC(08870DF8, check_696_then_other_handler) {
    c->r[29] -= 0x20;
    ARG(3) = *B(ARG(0) + 8);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) == 0) {
        ARG(3) = *B(ARG(0) + 11);
        c->r[8] = *B(ARG(1) + 11);
        if (ARG(3) != c->r[8]) {
            ARG(2) = *B(ARG(2) + 19);
            ARG(3) = 2;
            if (ARG(2) != 2) {
                ARG(0) = (uint32_t)S8(ARG(0) + 696);
                int clear = ARG(0) == 0;
                ARG(2) = 0x09360000u;
                if (!clear) {
                    ARG(0) = 1;
                    ARG(2) -= 0x7BF0;
                    *B(ARG(2) + 45) = 1;
                    ARG(2) = *W(ARG(1) + 416);
                    ARG(0) = ARG(1);
                    ARG(1) = *W(ARG(2) + 140);
                    ARG(1) = *W(ARG(1));
                    rt_call_indirect(c, ARG(1));
                    c->r[2] = 1;
                    frame_out_tails455(c);
                    return;
                }
            }
        }
    }
    c->r[2] = 0;
    frame_out_tails455(c);
}



static void frame_out_tails458(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (other, fighter, rec): v0 = 1 when the fighter's +386 is 1, the rec's +21 has none of mask, its +14 is
 * 1, the other is in the air or its +8 is set, and the fighter's +606 is below 3; then the byte at
 * 0x0935843D = 1, the fighter's +696 = v696, steps 1, 0, 6, 5 and +607 the rec's +9; else v0 = 0. Two
 * copies. */
static void throw_check_at(Cpu *c, uint32_t mask, int v696) {
    c->r[7] = (uint32_t)S8(c->r[5] + 386);
    c->r[2] = 1;
    if (c->r[7] != 1) { c->r[2] = 0; return; }
    c->r[7] = *B(c->r[6] + 21) & mask;
    if (c->r[7] != 0) { c->r[2] = 0; return; }
    c->r[7] = *B(c->r[6] + 14);
    if (c->r[7] != 1) { c->r[2] = 0; return; }
    c->r[7] = *B(ARG(0) + 8);
    if (c->r[7] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(0) != 0) { c->r[2] = 0; return; }
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 606);
    ARG(0) = (int32_t)ARG(0) < 3;
    int low = ARG(0) != 0;
    c->r[7] = 0x09360000u;
    if (!low) { c->r[2] = 0; return; }
    ARG(0) = 1;
    c->r[7] -= 0x7BF0;
    *B(c->r[7] + 45) = 1;
    *B(c->r[5] + 696) = v696 ? (uint8_t)c->r[2] : 0;
    c->r[6] = *B(c->r[6] + 9);
    *B(c->r[5] + 4) = 1;
    *B(c->r[5] + 607) = (uint8_t)c->r[6];
    ARG(0) = 6;
    *B(c->r[5] + 5) = 0;
    c->r[6] = 5;
    *B(c->r[5] + 6) = 6;
    *B(c->r[5] + 7) = 5;
}

/* (other, fighter, rec): v0 = 1 when the fighter faces its +697, the other has +195 set and is on the
 * ground (+8 clear), bit 0 of the rec's +21 is clear (clear_bit) or set, and the other's +1146 is clear;
 * then the byte at 0x0935843D = 1 and the fighter's handler (+416, +140) called with (fighter, other);
 * else v0 = 0 (0x20 frame). Two copies. */
static void face_697_throw_check_at(Cpu *c, int want_set, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[7] = c->r[5];
    c->r[8] = *B(c->r[7] + 11);
    c->r[9] = (uint32_t)S8(c->r[7] + 697);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    int ok = 0;
    if (c->r[8] == c->r[9]) {
        c->r[7] = *B(c->r[5] + 195);
        if (c->r[7] != 0) {
            c->r[7] = *B(c->r[5] + 8);
            if (c->r[7] == 0) {
                c->r[6] = *B(c->r[6] + 21) & 1;
                if ((c->r[6] != 0) == (want_set != 0)) {
                    c->r[6] = (uint32_t)S8(c->r[5] + 1146);
                    c->r[7] = 0x09360000u;
                    ok = c->r[6] == 0;
                }
            }
        }
    }
    if (!ok) { c->r[2] = 0; frame_out_tails458(c); return; }
    c->r[6] = 1;
    c->r[7] -= 0x7BF0;
    *B(c->r[7] + 45) = 1;
    c->r[6] = *W(ARG(0) + 416);
    c->r[6] = *W(c->r[6] + 140);
    c->r[6] = *W(c->r[6]);
    c->r[31] = back; rt_call_indirect(c, c->r[6]);
    c->r[2] = 1;
    frame_out_tails458(c);
}

SFA_FUNC(08870C54, throw_check_mask_1) { throw_check_at(c, 1, 0); }

SFA_FUNC(08870CE4, throw_check_mask_3) { throw_check_at(c, 3, 1); }

/* (other, fighter, rec): v0 = 1 when the other is on the ground (+8 clear), faces away from the fighter
 * (+11), has bit 0 of +195, the rec's +19 is clear and its +21 has bit 1; then the byte at 0x0935843D =
 * 1 and the fighter's handler (+416, +140) called with it; else v0 = 0 (0x20 frame). */
SFA_FUNC(08870E7C, back_throw_check_handler) {
    c->r[29] -= 0x20;
    ARG(3) = *B(ARG(0) + 8);
    *W(c->r[29] + 16) = c->r[31];
    int ok = 0;
    if (ARG(3) == 0) {
        ARG(3) = *B(ARG(0) + 11);
        c->r[8] = *B(ARG(1) + 11);
        if (ARG(3) != c->r[8]) {
            ARG(0) = *B(ARG(0) + 195) & 1;
            if (ARG(0) != 0) {
                ARG(0) = *B(ARG(2) + 19);
                if (ARG(0) == 0) {
                    ARG(0) = *B(ARG(2) + 21) & 2;
                    ARG(2) = 0x09360000u;
                    ok = ARG(0) != 0;
                }
            }
        }
    }
    if (!ok) { c->r[2] = 0; frame_out_tails458(c); return; }
    ARG(0) = 1;
    ARG(2) -= 0x7BF0;
    *B(ARG(2) + 45) = 1;
    ARG(2) = *W(ARG(1) + 416);
    ARG(0) = ARG(1);
    ARG(1) = *W(ARG(2) + 140);
    ARG(1) = *W(ARG(1));
    rt_call_indirect(c, ARG(1));
    c->r[2] = 1;
    frame_out_tails458(c);
}

SFA_FUNC(088710C8, face_697_throw_check_bit0_clear) { face_697_throw_check_at(c, 0, 0x0887113Cu); }

SFA_FUNC(0887115C, face_697_throw_check_bit0_set) { face_697_throw_check_at(c, 1, 0x088711D0u); }



static void frame_out_tails474(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (attacker, target, pad): r2 1 when the target's +416 table (+140) handler takes the hit (with +45 of
 * 0x09358410 set): the attacker active (+8 clear), facing the other way and either on the ground with
 * +195 bit 2 and the pad's +21 bit 2, or in the air (+73) with +195 bit 1, not in phases 7 or 8, coming
 * down at least 64 above and within 80 across. */
SFA_FUNC(08870B30, air_or_ground_hit_check) {
    c->r[29] -= 0x20;
    ARG(3) = ARG(1);
    c->r[8] = *B(ARG(0) + 8);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    int hit = 0;
    if (c->r[8] == 0 && *B(ARG(1) + 11) != *B(ARG(0) + 11)) {
        c->r[8] = (uint32_t)S8(ARG(1) + 73);
        ARG(3) = *B(ARG(1) + 195);
        if (c->r[8] == 0) {
            hit = (ARG(3) & 2) && (*B(ARG(2) + 21) & 2);
        } else if (ARG(3) & 1) {
            ARG(2) = *B(ARG(1) + 6);
            if (ARG(2) != 8 && ARG(2) != 7 && (int32_t)*W(ARG(1) + 100) < 0
                && (int32_t)(((uint32_t)S16(ARG(1) + 22) - (uint32_t)S16(ARG(0) + 22)) & 0xFFFF) >= 64) {
                int32_t dx = (int16_t)((uint32_t)S16(ARG(1) + 18) - (uint32_t)S16(ARG(0) + 18));
                if (dx < 0) dx = (int16_t)(0 - (uint32_t)dx);
                hit = dx < 80;
            }
        }
    }
    if (hit) {
        ARG(2) = ARG(0);
        *B(0x09358410u + 45) = 1;
        ARG(3) = *W(*W(ARG(2) + 416) + 140);
        ARG(0) = ARG(1);
        ARG(1) = ARG(2);
        ARG(2) = *W(ARG(3));
        rt_call_indirect(c, ARG(2));
        c->r[2] = 1;
    } else {
        c->r[2] = 0;
    }
    frame_out_tails474(c);
}



void f_0886469C(Cpu *c);
void f_0886E758(Cpu *c);
void f_0886E9A0(Cpu *c);

/* (fighter): reset its guard and hit settings (+251 set, +252 0x9A, +284 3, +286 0x1CE, +573 0x12,
 * owner's +127 10; from +366 when it is not 0x90), +192..+194 cleared, 0x0886E9A0 or 0x0886E758 by
 * +792 bit 30; then grounded 0x0886469C, or airborne its y step at most -0x50. */
SFA_FUNC(0886DC78, reset_guard_state) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    *B(c->r[16] + 270) = 0;
    *B(c->r[16] + 237) = 0;
    ARG(0) = 1;
    *B(c->r[16] + 656) = 0;
    c->r[6] = 0x9A;
    *B(c->r[16] + 251) = (uint8_t)ARG(0);
    ARG(0) = 3;
    *H(c->r[16] + 252) = (uint16_t)c->r[6];
    c->r[6] = 0x1CE;
    *H(c->r[16] + 284) = (uint16_t)ARG(0);
    ARG(0) = 0x12;
    *H(c->r[16] + 286) = (uint16_t)c->r[6];
    *B(c->r[16] + 573) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *B(c->r[5] + 127) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 366);
    c->r[6] = 0x90;
    *W(c->r[29] + 20) = c->r[31];
    {
        int same = ARG(0) == c->r[6];
        c->r[6] = ARG(0) + ARG(0);
        if (!same) {
            c->r[6] = ARG(0) + c->r[6];
            *H(c->r[16] + 252) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)ARG(0) >> 4);
            *H(c->r[16] + 286) = (uint16_t)c->r[6];
            ARG(0) += 2;
            *B(c->r[5] + 127) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[5] + 127) + 6;
            *B(c->r[16] + 573) = (uint8_t)ARG(0);
        }
    }
    *B(c->r[16] + 192) = 0;
    ARG(0) = *W(c->r[16] + 792);
    *B(c->r[16] + 193) = 0;
    c->r[5] = 0x40000000;
    ARG(0) &= c->r[5];
    *B(c->r[16] + 194) = 0;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886E9A0(c); }
    else { ARG(0) = c->r[16]; f_0886E758(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    else {
        ARG(0) = *W(c->r[16] + 108);
        int down = (int32_t)ARG(0) < 0;
        ARG(0) = 0xFFFFFFB0u;
        if (!down) *W(c->r[16] + 108) = ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0887C408(Cpu *c);
void f_089B64A0(Cpu *c);

/* (x, y, z): y's throw check: a y facing its +697 direction, x's +195 bit 1 and z's +19 not 2
 * throw through 0x089B64A0 (x, y) with the 0x09358410 +45 flag set (1); else the 0x0887C408 hit
 * (y, y's side +337, 0x217) and 0. */
SFA_FUNC(08871040, throw_or_hit) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0), y = ARG(1);
    ARG(3) = y;
    c->r[8] = *B(y + 11);
    c->r[9] = (uint32_t)S8(y + 697);
    ARG(1) = x;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = y;
    int thr = 0;
    if (c->r[8] == c->r[9]) {
        ARG(3) = *B(x + 195) & 1;
        if (ARG(3) != 0) {
            ARG(2) = *B(ARG(2) + 19);
            ARG(3) = 2;
            int two = ARG(2) == 2;
            ARG(2) = y;
            thr = !two;
        }
    }
    if (thr) {
        ARG(0) = x; ARG(1) = y;
        f_089B64A0(c);
        ARG(1) = 0x09358410u;
        ARG(0) = 1;
        *B(0x09358410u + 45) = 1;
        c->r[2] = 1;
    } else {
        ARG(1) = (uint32_t)S8(y + 337);
        ARG(2) = 0x217;
        f_0887C408(c);
        c->r[2] = 0;
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_089B616C(Cpu *c);
void f_089B644C(Cpu *c);

/* (x, y, z): y's grab check: y facing its +697 direction, x's +8 clear, x's +195 holding the bit
 * of y's +194 and z's +19 not 2 grab through 0x089B644C (y) with the 0x09358410 +45 flag and y's
 * +270 set (1); else 0. */
SFA_FUNC(08870F10, grab_check_644c) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0), y = c->r[5];
    c->r[7] = *B(y + 11);
    c->r[8] = (uint32_t)S8(y + 697);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    int ok = 0;
    if (c->r[7] == c->r[8] && *B(x + 8) == 0) {
        c->r[7] = (uint32_t)S8(y + 194);
        ARG(0) = *B(x + 195);
        c->r[16] = 1;
        c->r[7] = 1u << (c->r[7] & 31);
        if (ARG(0) & c->r[7]) {
            ARG(0) = *B(c->r[6] + 19);
            c->r[6] = 0x09360000u;
            ok = ARG(0) != 2;
        }
    }
    if (ok) {
        ARG(0) = 1;
        c->r[6] = 0x09358410u;
        *B(0x09358410u + 45) = 1;
        *B(y + 270) = (uint8_t)c->r[16];
        ARG(0) = y; f_089B644C(c);
        c->r[2] = c->r[16];
    } else c->r[2] = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (x, y, z): y's other grab check: y facing +697, x's +8 and +195 set, z's +19 not 2 and x's
 * +255 0 or 1 grab through 0x089B616C (y, x) with the 0x09358410 +45 flag (1); else 0. */
SFA_FUNC(08870FA4, grab_check_616c) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0), y = c->r[5];
    c->r[7] = y;
    c->r[8] = *B(y + 11);
    c->r[9] = (uint32_t)S8(y + 697);
    c->r[5] = x;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = y;
    int ok = 0;
    if (c->r[8] == c->r[9] && *B(x + 8) != 0 && *B(x + 195) != 0) {
        c->r[6] = *B(c->r[6] + 19);
        c->r[7] = 2;
        if (c->r[6] != 2) {
            c->r[6] = (uint32_t)S8(x + 255);
            c->r[16] = 1;
            ok = c->r[6] == 0 || c->r[6] == 1;
        }
    }
    if (ok) {
        c->r[7] = 0x09358410u;
        c->r[6] = 1;
        *B(0x09358410u + 45) = 1;
        f_089B616C(c);
        c->r[2] = c->r[16];
    } else c->r[2] = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


#include "../object/step.h"

void f_0886163C(Cpu *c);
void f_0886731C(Cpu *c);
void f_0886D29C(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter, move): the move picked (list 0), standing again (step 1 / 0 / 0 / 0, +696 cleared),
   0x0886731C, 0x0886D29C, and the hit state cleared (+538, +125, +126, the combo damage +778, +244). */
SFA_FUNC(088646CC, move_start_reset) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    call2(c, o, ARG(1) & 0xFFFF, f_0886163C, 0x088646E4u);
    *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0; *B(o + 696) = 0;
    call1(c, o, f_0886731C, 0x08864704u);
    call1(c, o, f_0886D29C, 0x0886470Cu);
    *B(o + 538) = 0; *B(o + 125) = 0; *H(o + 778) = 0; *B(o + 126) = 0; *W(o + 244) = 0;
    leave(c, sv);
}


void f_08864494(Cpu *c);
void f_088646CC(Cpu *c);

static void call1_moves155(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves155(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves155(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves155(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): 0x08864494, then move 0 started with the hit state cleared (0x088646CC). */
SFA_FUNC(0886469C, move_round_start) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves155(c, o, sv);
    call1_moves155(c, o, f_08864494, 0x088646B0u);
    call2_moves155(c, o, 0, f_088646CC, 0x088646BCu);
    leave_moves155(c, sv);
}



void f_0886CA2C(Cpu *c);

static void call2_moves226(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter3(Cpu *c, gaddr o, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = o;
}

static void leave3(Cpu *c, const uint32_t sv[3]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20;
}

/* (defender, hit data): the attacker (0x09358410 +24) gains the hit's value (+17; halved when blocked,
   +117 bit 7; with no choice made scaled by its rate from 0x08A21F48 / 32), and the defender (+28) gains
   3 unless it blocked. */
SFA_FUNC(08872410, hit_meter_award) {
    gaddr o = ARG(0), hit = ARG(1);
    uint32_t sv[3];
    enter3(c, o, sv);
    gaddr pair = 0x09358410u;
    c->r[17] = pair;
    int32_t v = *B(hit + 17);
    gaddr att = *W(pair + 24);
    if (*B(o + 117) & 0x80) v >>= 1;
    if (S8(att + 386) == 0) {
        uint32_t k = (uint32_t)S16(att + 806);
        if (k != 0) {
            int64_t m = (int64_t)v * (int32_t)*B(0x08A21F48u + k);
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            int32_t lo = (int32_t)(uint32_t)m;
            v = (lo + (int32_t)(((uint32_t)(lo >> 5)) >> 27)) >> 5;
        }
    }
    call2_moves226(c, att, (uint32_t)v, f_0886CA2C, 0x08872490u);
    if (!(*B(o + 117) & 0x80)) call2_moves226(c, *W(pair + 28), 3, f_0886CA2C, 0x088724ACu);
    leave3(c, sv);
}


void f_0886469C(Cpu *c);
void f_088646CC(Cpu *c);

static void call1_round158(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_round158(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): unlocked in state 10, move 0x30 started fresh (0x088646CC); else standing. */
SFA_FUNC(08864650, move_round_or_30) {
    gaddr o = ARG(0);
    uint32_t ra;
    uint32_t cond = (uint32_t)S8(o + 373) | (uint32_t)(S8(o + 338) != 0xA);
    frame_in(c, &ra);
    if (cond != 0) call1_round158(c, o, f_0886469C, 0x0886467Cu);
    else { ARG(0) = o; ARG(1) = 0x30; c->r[31] = 0x08864690u; f_088646CC(c); }
    frame_out_round158(c, ra);
}


#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_088717E8(Cpu *c);
void f_08871808(Cpu *c);
void f_08871A84(Cpu *c);

static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

/* (fighter, x): while guarding (+696), 0x088717E8 / 0x08871808 (+117 = 9 / 10); otherwise +117 = the
   given mark and 0x08871A84 (fighter, x, x). */
static void mark_by_guard(Cpu *c, void (*guarding)(Cpu *), uint32_t back_g, uint8_t mark, uint32_t back) {
    gaddr f = ARG(0);
    uint32_t x = ARG(1);
    ARG(2) = x;
    if (S8(f + 696) != 0) { ARG(0) = f; ARG(1) = x; WRAP20(back_g, guarding); return; }
    *B(f + 117) = mark;
    ARG(0) = f; ARG(1) = x;
    WRAP20(back, f_08871A84);
}

SFA_FUNC(08871508, mark_3_or_guard_9) { mark_by_guard(c, f_088717E8, 0x08871534u, 3, 0x08871558u); }

SFA_FUNC(08871564, mark_4_or_guard_10) { mark_by_guard(c, f_08871808, 0x08871590u, 4, 0x088715B4u); }

