/* Clearing things before a screen or a fight starts. */
#include "decomp.h"
#include "frames.h"

#define GAME      0x08E75910u
#define BATTLE    0x092E1228u
#define FIGHTER_3 0x092E47D0u
#define FIGHTER_4 0x092E4C68u

#include "guest_mem.h"

static void clear(gaddr a, uint32_t n) { for (uint32_t i = 0; i < n; i++) *B(a + i) = 0; }

void f_089F3470(Cpu *c);   /* memset */
void f_088E3FE0(Cpu *c);   /* net_step_clear_25 (network/state.c) */

SFA_FUNC(08822D04, battle_clear) { clear(BATTLE, 0xB0); }
SFA_FUNC(08822C4C, fighters_3_4_clear) { for (uint32_t i = 0; i < 0x498u; i++) { *B(FIGHTER_3 + i) = 0; *B(FIGHTER_4 + i) = 0; } }
SFA_FUNC(08822B60, ticker_clear) { clear(0x092E51C0u, 0xDB4); }      /* the object runners.c runs, and what follows it */
SFA_FUNC(08822BB0, clear_0950FFA0) { clear(0x0950FFA0u, 4); }

/* The 0xC0-byte object at 0x092E5100 cleared (+8 = 8), with GAME + 38, + 39 and + 40. */
SFA_FUNC(08822A64, clear_092E5100) {
    clear(0x092E5100u, 0xC0);
    *B(0x092E5100u + 8) = 8;
    *B(GAME + 40) = 0; *B(GAME + 38) = 0; *B(GAME + 39) = 0;
}

SFA_FUNC(088081B0, clear_08E76068) {
    gaddr p = 0x08E76068u;
    *H(p + 8) = 0; *H(p + 10) = 0;
    *W(p + 12) = 0; *W(p + 20) = 0; *W(p + 16) = 0; *W(p + 24) = 0;
}

/* Sixteen 0x24-byte entries at 0x08E86E20 marked unused, with two flags. */
SFA_FUNC(0880829C, clear_08E86E20) {
    for (int i = 0; i < 16; i++) *W(0x08E86E20u + (uint32_t)i * 0x24u) = 0;
    *B(0x08E76084u) = 0;
    *B(0x08E87060u) = 0;
}

/* 0x2800 bytes at 0x092DCA40 set to 0xFF. */
SFA_FUNC(0880A39C, fill_092DCA40) {
    CALL3(f_089F3470, 0x092DCA40u, 0xFF, 0x2800);
}

/* Three queues emptied (every entry marked unused), each ending with the network step's flag cleared:
   the text queue (96 of 16 bytes at 0x092DF240), 4 of 0x14 at 0x092DF930, 10 of 0x18 at 0x092DF840. */
static void queue_clear(Cpu *c, gaddr first, int count, uint32_t size) {
    for (int i = 0; i < count; i++) *B(first + (uint32_t)i * size) = 0;
    c->r[29] -= 0x10;
    f_088E3FE0(c);
    c->r[29] += 0x10;
}
SFA_FUNC(0880A87C, text_queue_clear) { queue_clear(c, 0x092DF240u, 96, 0x10); }
SFA_FUNC(0880A8B8, queue_4_clear)    { queue_clear(c, 0x092DF930u, 4, 0x14); }
SFA_FUNC(0880A8F4, queue_10_clear)   { queue_clear(c, 0x092DF840u, 10, 0x18); }

/* A record's counter (+6) on by one and its work fields cleared, with byte 15 of a second record. */
SFA_FUNC(08824AA0, record_next_08824AA0) {
    gaddr r = ARG(0);
    *H(r + 10) = 0;
    *H(r + 6) = (uint16_t)(*H(r + 6) + 1);
    *H(r + 8) = 0;
    *B(r + 72) = 0; *B(r + 43) = 0; *B(r + 125) = 0;
    *B(ARG(1) + 15) = 0;
}

/* The pair of words the table 0x08A0E244 holds for the first argument's +56, into the two outs. */
SFA_FUNC(08826148, pair_by_layout) {
    gaddr entry = 0x08A0E244u + (uint32_t)(int16_t)*H(ARG(0) + 56) * 8u;
    *W(ARG(1)) = W(entry)[0];
    *W(ARG(2)) = W(entry)[1];
}

/* The stage's three bytes from 0x08A09310 into +122 of the three layers at 0x092E8800, 0x092E88A0 and
   0x092E8940. */
SFA_FUNC(0881D488, stage_set_layers_122) {
    gaddr t = 0x08A09310u + (uint32_t)(int16_t)*H(BATTLE) * 3u;
    *B(0x092E8800u + 122) = *B(t);
    *B(0x092E88A0u + 122) = *B(t + 1);
    *B(0x092E8940u + 122) = *B(t + 2);
}

#define FIGHTER_1 0x092E3EA0u
#define FIGHTER_2 0x092E4338u
void f_08822C4C(Cpu *c);   /* fighters_3_4_clear, above */

SFA_FUNC(08822C00, fighters_clear) {
    for (uint32_t i = 0; i < 0x498u; i++) { *B(FIGHTER_1 + i) = 0; *B(FIGHTER_2 + i) = 0; }
    f_08822C4C(c);
}

/* The fade back to full: every slot's level (0x80 bytes at 0x092E11A0), the level for everything else,
   and 0x08E75C44. */
SFA_FUNC(0882E0D0, fade_reset) {
    for (uint32_t i = 0; i < 0x80u; i++) *B(0x092E11A0u + i) = 0xFF;
    *B(0x092E1220u) = 0xFF;
    *H(0x08E75C44u) = 0xFF;
}

/* The stage's colour number (BATTLE + 102) from the byte table 0x08A0F1C4. */
SFA_FUNC(0882E110, stage_set_colour_number) {
    *H(BATTLE + 102) = (uint16_t)(int8_t)*B(0x08A0F1C4u + ARG(0));
}

/* The s16 at 0x09524A68 held to 0 - 255. */
SFA_FUNC(08836E90, clamp_09524A68) {
    int16_t v = (int16_t)*H(0x09524A68u);
    if (v < 0) *H(0x09524A68u) = 0;
    else if (v >= 256) *H(0x09524A68u) = 0xFF;
}

/* The same s16 changed by the amount given, and held to 0 - 255. */
void f_08836E90(Cpu *c);
SFA_FUNC(08836E60, add_to_09524A68) {
    *H(0x09524A68u) = (uint16_t)((int16_t)*H(0x09524A68u) + (int16_t)ARG(0));
    f_08836E90(c);
}

/* Eight 12-byte entries at 0x08AD8FE8 cleared. */
SFA_FUNC(08805318, clear_08AD8FE8) {
    gaddr s16 = c->r[16], s17 = c->r[17];
    for (int i = 0; i < 8; i++) {
        gaddr e = 0x08AD8FE8u + (uint32_t)i * 0xCu;
        c->r[16] = e; c->r[17] = (uint32_t)i;
        CALL3(f_089F3470, e, 0, 0xC);
        *H(e) = 0;
    }
    c->r[16] = s16; c->r[17] = s17;
}

/* The same s16 up by one for a fighter with +373 clear, unless GAME + 57 is 3. */
void f_08836E60(Cpu *c);
SFA_FUNC(08837098, add_one_for_fighter) {
    if ((int8_t)*B(GAME + 57) == 3 || (int8_t)*B(ARG(0) + 373) != 0) return;
    ARG(0) = 1;
    f_08836E60(c);
}

/* The three background layers (0x9C bytes each) cleared and numbered 0, 1, 2 at +2, with the 0x88
   bytes at 0x092E5F78. */
SFA_FUNC(08822C84, layers_clear) {
    for (uint32_t i = 0; i < 0x9Cu; i++) { *B(0x092E8800u + i) = 0; *B(0x092E88A0u + i) = 0; *B(0x092E8940u + i) = 0; }
    *B(0x092E88A0u + 2) = 1;
    *B(0x092E8940u + 2) = 2;
    clear(0x092E5F78u, 0x88);
}

/* A fighter's steps and work fields cleared for a new round. */
SFA_FUNC(08822AEC, fighter_reset_steps) {
    gaddr f = ARG(0);
    *B(f + 125) = 0; *B(f + 356) = 0; *B(f + 126) = 0; *B(f + 135) = 0; *B(f + 73) = 0;
    *B(f + 7) = 0; *B(f + 6) = 0; *B(f + 5) = 0; *B(f + 4) = 0; *B(f + 1) = 0;
    for (int i = 0; i < 5; i++) W(f + 40)[i] = 0;
    *B(f + 170) = 0; *W(f + 164) = 0;
    *B(f + 163) = 0xFF; *B(f + 162) = 0xFF; *B(f + 161) = 0xFF; *B(f + 160) = 0xFF;
    *B(f + 168) = 0; *B(f + 169) = 0;
    *W(f + 108) = 0; *W(f + 104) = 0; *W(f + 100) = 0; *W(f + 96) = 0;
}

/* The s16 at 0x09524A68 grows on a timer (the u16 after it): by 8 every 1920 frames, or by 2 every 640
   while GAME + 137. */
SFA_FUNC(08836A3C, grow_09524A68_on_timer) {
    uint16_t left = (uint16_t)(*H(0x09524A6Au) - 1);
    *H(0x09524A6Au) = left;
    if (left != 0) return;
    int fast = (int8_t)*B(GAME + 137) != 0;
    *H(0x09524A6Au) = fast ? 0x280 : 0x780;
    ARG(0) = fast ? 2 : 8;
    f_08836E60(c);
}

/* ---- 0.76.0 ---- */

/* The three queues emptied at once (as above, the network step's flag cleared once after them), then
   the first bytes of 0x092E2690 (4), 0x092E23C0 (2), 0x092E2AC0 (3) and the 8 bytes at 0x092E29D0. */
SFA_FUNC(08822600, queues_and_flags_clear) {
    gaddr saved = get_s(c, 0);
    for (int i = 0; i < 96; i++) *B(0x092DF240u + (uint32_t)i * 0x10) = 0;
    for (int i = 0; i < 4; i++)  *B(0x092DF930u + (uint32_t)i * 0x14) = 0;
    for (int i = 0; i < 10; i++) *B(0x092DF840u + (uint32_t)i * 0x18) = 0;
    set_s(c, 0, 0x092E29D0u);
    f_088E3FE0(c);
    set_s(c, 0, saved);
    for (int i = 3; i >= 0; i--) *B(0x092E2690u + (uint32_t)i) = 0;
    for (int i = 1; i >= 0; i--) *B(0x092E23C0u + (uint32_t)i) = 0;
    for (int i = 2; i >= 0; i--) *B(0x092E2AC0u + (uint32_t)i) = 0;
    for (int i = 7; i >= 0; i--) *B(0x092E29D0u + (uint32_t)i) = 0;
}

/* (keep): the words of several fight tables cleared: 12 at 0x09517700 and at 0x09517760, 48 from
   0x092E2300, 8 from 0x092E29B0, 128 from 0x092E2490, 32 from 0x092E28A0, and (keep = 0) 48 from
   0x092E2A00. */
static void clear_words(gaddr a, int n) { for (int i = 0; i < n; i++) *W(a + (uint32_t)i * 4u) = 0; }
SFA_FUNC(088226E0, fight_tables_clear) {
    uint8_t keep = (uint8_t)ARG(0);
    clear_words(0x09517700u, 12);
    clear_words(0x09517760u, 12);
    clear_words(0x092E2300u, 48);
    clear_words(0x092E29B0u, 8);
    clear_words(0x092E2490u, 128);
    clear_words(0x092E28A0u, 32);
    if (keep == 0) clear_words(0x092E2A00u, 48);
}

/* ---- 0.83.0 ---- */

/* (record): 0x354 bytes cleared. */
SFA_FUNC(088392E4, record_354_clear) { gaddr p = ARG(0); for (uint32_t i = 0; i < 0x354; i++) *B(p + i) = 0; }
/* GAME's 0xD8 bytes cleared. */
SFA_FUNC(08822BD8, game_clear) { for (uint32_t i = 0; i < 0xD8; i++) *B(0x08E75910u + i) = 0; }
/* World Tour's 0x3B8-byte record (0x09517A78) cleared. */
SFA_FUNC(08838688, world_tour_clear) { for (uint32_t i = 0; i < 0x3B8; i++) *B(0x09517A78u + i) = 0; }
/* The 16 bytes at 0x08B0284C and the fighters' layer + 123 cleared. */
SFA_FUNC(088B2EFC, scroll_flags_clear) {
    for (uint32_t i = 0; i < 0x10; i++) *B(0x08B0284Cu + i) = 0;
    *B(0x092E88A0u + 123) = 0;
}


/* (rec): v0 = -1 unless the byte at 0x09517DFC is set and the current entry (the word at 0x09517DD4)
 * has a kind (+6) other than 0x80 whose bit is not yet in the rec's (+784) mask at +24; then that bit
 * goes into its +24 and +28 and v0 = the kind. */
SFA_FUNC(088397B0, mark_entry_kind) {
    ARG(1) = 0x09510000u;
    ARG(2) = 0x09517A78u;
    ARG(1) = *W(ARG(2) + 860);
    ARG(0) = *W(ARG(0) + 784);
    ARG(2) = (uint32_t)S8(ARG(2) + 900);
    RETURN(0xFFFFFFFFu);
    if (ARG(2) == 0) return;
    ARG(2) = (uint32_t)S8(ARG(1) + 6);
    ARG(3) = 0x80;
    c->r[8] = ARG(2) & 0xFF;
    int none = c->r[8] == 0x80;
    ARG(3) = 1;
    if (none) return;
    RETURN(*W(ARG(0) + 24));
    ARG(2) = ARG(3) << (ARG(2) & 31);
    ARG(3) = RESULT & ARG(2);
    ARG(2) = RESULT | ARG(2);
    if (ARG(3) != 0) { RETURN(0xFFFFFFFFu); return; }
    *W(ARG(0) + 24) = ARG(2);
    *W(ARG(0) + 28) = ARG(2);
    RETURN((uint32_t)S8(ARG(1) + 6));
}


void f_08821368(Cpu *c);
void f_08836E60(Cpu *c);
void f_08836E90(Cpu *c);

/* (fighter): the half-word at 0x09524A68 loses the byte for its +361 at 0x08A0FB58 (0x48 from 16 on);
 * then 0x08836E60 (the byte at 0x08A0FB68 for 0x08821368's answer & 0x1F) and 0x08836E90 (0x20 frame). */
SFA_FUNC(08836EBC, take_by_361_random_6e60) {
    frame_ra_in(c);
    ARG(0) = (uint32_t)S8(ARG(0) + 361);
    ARG(2) = (int32_t)ARG(0) < 16;
    ARG(1) = 0x48;
    if (ARG(2) != 0) {
        ARG(1) = 0x08A0FB58u;
        ARG(0) += ARG(1);
        ARG(1) = (uint32_t)S8(ARG(0));
    }
    ARG(0) = 0x09520000u;
    ARG(2) = (uint32_t)S16(0x09524A68u);
    ARG(1) = ARG(2) - ARG(1);
    *H(0x09524A68u) = (uint16_t)ARG(1);
    call(c, f_08821368, 0x08836EF8u);
    ARG(1) = 0x08A0FB68u;
    ARG(0) = (RESULT & 0x1F) + ARG(1);
    ARG(0) = (uint32_t)S8(ARG(0));
    call(c, f_08836E60, 0x08836F10u);
    call(c, f_08836E90, 0x08836F18u);
    frame_out(c);
}



/* (_, list): r2 = how many steps the list's level (+5 + its row +2 + 1) moves on while the value of
 * row's word (+12) is at least the threshold for the level (the table 0x08A11E0C, 0x08A11E88 or
 * 0x08A11F04 for row 0, 1 or else), stopping at level 0x1F or when the count +4 would reach 0x1F;
 * 0 when that count is already 0x1F. */
SFA_FUNC(088394E8, level_up_by_threshold) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    t1 = set_reg(c, R_T1, (uint32_t)S8(ARG(1) + 2));
    ARG(3) = *B(ARG(1) + 4);
    RETURN(0);
    t0 = set_reg(c, R_T0, 0x1F);
    t1 = set_reg(c, R_T1, t1 + 1);
    if (ARG(3) == t0) { RETURN(0); return; }
    ARG(0) = ARG(1);
    ARG(2) = t1 + ARG(0);
    ARG(1) = *B(ARG(2) + 5);
    t2 = set_reg(c, R_T2, t1 << 2);
    ARG(0) = *W(ARG(0) + t2 + 12);
    ARG(1) <<= 2;
    if (t1 == 0) t1 = set_reg(c, R_T1, 0x08A11E0Cu);
    else {
        int one = t1 == 1;
        t2 = set_reg(c, R_T2, 1);
        t1 = set_reg(c, R_T1, one ? 0x08A11E88u : 0x08A11F04u);
    }
    t1 = set_reg(c, R_T1, t1 + (ARG(1)));
    ARG(1) = ARG(0) < *W(t1);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(2) + 5);
    for (;;) {
        c->r[2] += 1;
        ARG(1) += 1;
        *B(ARG(2) + 5) = (uint8_t)ARG(1);
        ARG(1) &= 0xFF;
        t1 = set_reg(c, R_T1, t1 + 4);
        if (ARG(1) == t0) return;
        ARG(3) += 1;
        if (ARG(3) == t0) return;
        ARG(1) = ARG(0) < *W(t1);
        if (ARG(1) != 0) return;
        ARG(1) = *B(ARG(2) + 5);
    }
}



/* (fighter, panel): the panel's five halves +38..+46 from the fighter's +386 row of five bytes at
 * 0x08A12179 and five halves +48..+56 from its row of five halves at 0x08A1218E. */
SFA_FUNC(08839308, panel_rows_by_386) {
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    c->r[8] = ARG(2) << 2;
    ARG(2) = ARG(2) + c->r[8] + 0x08A12179u;
    for (int k = 0; k < 5; k++) {
        ARG(3) = (uint32_t)S8(ARG(2) + k);
        *H(ARG(1) + 38 + 2 * k) = (uint16_t)ARG(3);
    }
    ARG(2) = ARG(3);
    ARG(0) = (uint32_t)S8(ARG(0) + 386);
    ARG(3) = ARG(0) << 3;
    ARG(3) = ARG(0) + ARG(3);
    ARG(0) = ARG(0) + ARG(3) + 0x08A1218Eu;
    for (int k = 0; k < 4; k++) {
        ARG(2) = (uint32_t)S16(ARG(0) + 2 * k);
        *H(ARG(1) + 48 + 2 * k) = (uint16_t)ARG(2);
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 8);
    *H(ARG(1) + 56) = (uint16_t)ARG(0);
}



void f_08821368(Cpu *c);

/* One rolled stat of 0x088395BC: the half at off, over max cut to max, under 1 raised to 1. */
static uint32_t stat_clamp(Cpu *c, gaddr obj, uint32_t off, uint32_t max, uint32_t v) {
    if ((int32_t)max < (int32_t)v) {
        *H(obj + off) = (uint16_t)max;
        v = (uint32_t)S16(obj + off);
    }
    if ((int32_t)v < 1) *H(obj + off) = 1;
    return v;
}

/* (fighter, slot): the five stats (+38..+46) each moved by a rolled row (0, 0xF or 0x1E by the roll's
 * low 5 bits: under 28, 28..29, 30..31) of the slot's 5 bytes in the level's table (0x08A121A2 under
 * level 9 by +5 of the slot, 0x08A121CF under 19, else 0x08A121FC), each kept within 1 .. its
 * maximum (+48..+56) (s0, s1 and ra kept at the 0x10 frame). */
SFA_FUNC(088395BC, roll_stats) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t v1 = get_reg(c, R_V1);
    frame_alloc(c, 0x10);
    frame_keep_s(c, 4, 1);
    s1 = set_s(c, 1, ARG(1));
    *W(frame_at(c, 0)) = s0;
    frame_keep_ra(c, 8);
    s0 = set_s(c, 0, ARG(0));
    call(c, f_08821368, 0x088395D8u);
    v1 = get_reg(c, R_V1);
    ARG(2) = *B(s1 + s0 + 5);
    ARG(0) = RESULT & 0x1F;
    ARG(1) = 0;
    if (!((int32_t)ARG(0) < 28)) ARG(1) = (int32_t)ARG(0) < 30 ? 0xF : 0x1E;
    ARG(1) += s1 * 5;
    if ((int32_t)ARG(2) < 9) ARG(1) += 0x08A121A2u;
    else if ((int32_t)ARG(2) < 19) ARG(1) += 0x08A121CFu;
    else ARG(1) += 0x08A121FCu;
    uint32_t v[5];
    for (int k = 0; k < 5; k++) {
        v[k] = (uint32_t)S16(s0 + 38 + 2 * k);
        *H(s0 + 38 + 2 * k) = (uint16_t)(v[k] + (uint32_t)S8(ARG(1) + (uint32_t)k));
    }
    v1 = set_reg(c, R_V1, (uint32_t)S16(s0 + 48));
    for (int k = 0; k < 5; k++) v[k] = (uint32_t)S16(s0 + 38 + 2 * k);
    for (int k = 0; k < 5; k++) {
        uint32_t max = (uint32_t)S16(s0 + 48 + 2 * k);
        if (k == 0) max = v1;
        v[k] = stat_clamp(c, s0, 38 + 2 * k, max, v[k]);
        v1 = get_reg(c, R_V1);
    }
    set_reg(c, R_T0, v[0]); set_reg(c, R_T1, v[1]); set_reg(c, R_T2, v[2]); set_reg(c, R_T3, v[3]); RETURN(v[4]);
    ARG(0) = 1;
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_s(c, 4, 1);
    frame_take_ra(c, 8);
    frame_free(c, 0x10);
}



void f_0880B6CC(Cpu *c);
void f_0882AE20(Cpu *c);
void f_08887AFC(Cpu *c);

/* (tail, a0 the side, s0 the game, s3 the other, s4 the value): the side's +70 and the other's +58
 * set, +150 cleared, then 0x0882AE20, 0x08887AFC and the end of frame; s0..s5 and ra restored from
 * the 0x60 frame. */
SFA_FUNC(08839B98, side_set_tail) {
    ARG(1) = ARG(0);
    *B(ARG(1) + 70) = (uint8_t)c->r[20];
    *B(ARG(1) + 150) = 0;
    *B(c->r[19] + 58) = (uint8_t)c->r[20];
    ARG(0) = c->r[16]; call(c, f_0882AE20, 0x08839BB0u);
    call(c, f_08887AFC, 0x08839BB8u);
    call(c, f_0880B6CC, 0x08839BC0u);
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[19] = *W(c->r[29] + 72);
    c->r[20] = *W(c->r[29] + 76);
    c->r[21] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}



void f_0880B6CC(Cpu *c);
void f_08823338(Cpu *c);
void f_088389A0(Cpu *c);
void f_08887AFC(Cpu *c);

/* (tail, s0 the game, s1 the menu, s2 the state, s3 the base, s5 the arg): page (+8) set to the
 * state's +1 + base, the state's +2 3, the cursor (0x08823338 (0x11, 2)), 0x088389A0 (menu, arg, 1),
 * the state's +4 / +6 32, then 0x08887AFC and the end of frame; s0..s5 and ra restored from the 0x60
 * frame. */
SFA_FUNC(0883997C, menu_cursor_tail) {
    ARG(0) = *B(c->r[18] + 1);
    ARG(1) = 3;
    ARG(0) += c->r[19];
    *H(c->r[16] + 8) = (uint16_t)ARG(0);
    *B(c->r[18] + 2) = (uint8_t)ARG(1);
    ARG(0) = 0x11;
    ARG(1) = 2; call(c, f_08823338, 0x0883999Cu);
    ARG(0) = c->r[17]; ARG(1) = c->r[21];
    ARG(2) = 1; call(c, f_088389A0, 0x088399ACu);
    ARG(0) = 0x20;
    *H(c->r[18] + 4) = (uint16_t)ARG(0);
    *H(c->r[18] + 6) = (uint16_t)ARG(0);
    call(c, f_08887AFC, 0x08839BB8u);
    call(c, f_0880B6CC, 0x08839BC0u);
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[19] = *W(c->r[29] + 72);
    c->r[20] = *W(c->r[29] + 76);
    c->r[21] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}



void f_0880B6CC(Cpu *c);
void f_08823338(Cpu *c);
void f_088389A0(Cpu *c);
void f_08887AFC(Cpu *c);

/* (tail, s0 the menu, s1 the side, s2 the cursor, s3 / s4 / s5 values): at side +856 5 the timer (+20)
 * from s4, cursor step 4 and 0x08823338 (0x11, 4); else the page (+8) from the cursor's +1 + s3,
 * step 3 and 0x08823338 (0x11, 2); then 0x088389A0 (side, s5, 1), the cursor's +4 / +6 0x20,
 * 0x08887AFC and the end of frame; s0..s5 and ra restored from the 0x60 frame. */
SFA_FUNC(0883994C, cursor_pick_tail) {
    ARG(0) = (uint32_t)S8(c->r[17] + 856);
    ARG(1) = 5;
    if (ARG(0) == ARG(1)) {
        *H(c->r[16] + 20) = (uint16_t)c->r[20];
        ARG(0) = 4;
        *B(c->r[18] + 2) = (uint8_t)ARG(0);
        ARG(0) = 0x11;
        ARG(1) = 4; call(c, f_08823338, 0x08839974u);
    } else {
        ARG(0) = *B(c->r[18] + 1);
        ARG(1) = 3;
        ARG(0) += c->r[19];
        *H(c->r[16] + 8) = (uint16_t)ARG(0);
        *B(c->r[18] + 2) = (uint8_t)ARG(1);
        ARG(0) = 0x11;
        ARG(1) = 2; call(c, f_08823338, 0x0883999Cu);
    }
    ARG(0) = c->r[17];
    ARG(1) = c->r[21];
    ARG(2) = 1; call(c, f_088389A0, 0x088399ACu);
    ARG(0) = 0x20;
    *H(c->r[18] + 4) = (uint16_t)ARG(0);
    *H(c->r[18] + 6) = (uint16_t)ARG(0);
    call(c, f_08887AFC, 0x08839BB8u);
    call(c, f_0880B6CC, 0x08839BC0u);
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[19] = *W(c->r[29] + 72);
    c->r[20] = *W(c->r[29] + 76);
    c->r[21] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}



void f_088394E8(Cpu *c);
void f_088395BC(Cpu *c);

/* (side): its score entry (+784): +8 from +352, the +2 + 1 slot's points raised by 0x09517E10
 * (capped at 9999999); 0x088394E8 gives a count of 0x088395BC (entry, slot) steps, each raising
 * +4 (at most 31); returns whether there were any. */
SFA_FUNC(088393E0, score_add_steps) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 24, 2);
    gaddr s2 = set_s(c, 2, ARG(0));
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, *W(s2 + 784));
    ARG(0) = *W(s2 + 352);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, (uint32_t)S8(s1 + 2) + 1);
    *W(s1 + 8) = ARG(0);
    ARG(1) = s1 + (s0 << 2);
    ARG(2) = *W(ARG(1) + 12);
    ARG(0) = *W(0x09517A78u + 920);
    ARG(3) = 0x00990000;
    ARG(2) += ARG(0);
    *W(ARG(1) + 12) = ARG(2);
    ARG(0) = 0x0098967F;
    ARG(2) = ARG(0) < ARG(2);
    frame_keep_s(c, 28, 3);
    frame_keep_ra(c, 32);
    if (ARG(2) != 0) *W(ARG(1) + 12) = ARG(0);
    ARG(0) = s2;
    ARG(1) = s1; call(c, f_088394E8, 0x08839450u);
    s2 = set_s(c, 2, RESULT);
    gaddr s3 = set_s(c, 3, 0);
    if (s2 == 0) { RETURN(0); goto done; }
    ARG(0) = (int32_t)s3 < (int32_t)s2;
    if (ARG(0) != 0) {
        ARG(0) = *B(s1 + 4);
        for (;;) {
            ARG(0) += 1;
            *B(s1 + 4) = (uint8_t)ARG(0);
            ARG(0) = *B(s1 + 4);
            ARG(0) = (int32_t)ARG(0) < 32;
            int room = ARG(0) != 0;
            ARG(0) = s1;
            if (!room) {
                ARG(0) = 0x1F;
                *B(s1 + 4) = (uint8_t)ARG(0);
                break;
            }
            ARG(1) = s0; call(c, f_088395BC, 0x08839498u);
            s3 = set_s(c, 3, s3 + (1));
            ARG(0) = (int32_t)s3 < (int32_t)s2;
            if (ARG(0) == 0) break;
            ARG(0) = *B(s1 + 4);
        }
    }
    RETURN(1);
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}



void f_08826184(Cpu *c);
void f_088261A0(Cpu *c);
void f_08839098(Cpu *c);

/* The 08839BE4 round end: +5 -1, +32 cleared, with the round the last (+8 - 1 = +2) +32 -1 and
 * +55 on. */
static void round_end_mark(Cpu *c, uint32_t rounds) {
    *B(c->r[16] + 5) = 0xFF;
    *B(c->r[16] + 32) = 0;
    c->r[8] = rounds - 1;
    c->r[9] = (uint32_t)S16(c->r[16] + 2);
    if (c->r[8] == c->r[9]) {
        c->r[8] = (uint32_t)S8(c->r[16] + 55);
        *B(c->r[16] + 32) = 0xFF;
        ARG(3) = c->r[8] + 1;
        *B(c->r[16] + 55) = (uint8_t)ARG(3);
    }
}

/* (a, b, x, y): the round's winner. x/y by b's +12 bit 0 into +112/+116 with 0x08826184's third z,
 * +50/+51 their +338. Single (+56 0): +83 -1 when x's +112 is 0x90, y's +407 -1 on the ground,
 * x's +374 wins on; at +8 the match end (+5, +32, the last-round mark) and with x on the ground
 * 0x08839098 (0x09517A78). Team (+56 1..3): +83 0, on +56 3 with +64 bit 0 z's +338 to +50;
 * 0x088261A0 decides: bit 0 clear y and z +407 -1, else also z's +374 on; at +8 the end and
 * 0x08839098 unless the 0x088261A0 bit 1 or by +56 3. */
SFA_FUNC(08839BE4, round_win_count) {
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    ARG(0) = (uint32_t)S8(ARG(1) + 12);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 32, 4);
    s4 = set_s(c, 4, 0x90);
    ARG(0) &= 0x1;
    s0 = set_s(c, 0, ARG(1));
    s1 = set_s(c, 1, ARG(2));
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 36, 5);
    frame_keep_ra(c, 40);
    s2 = set_s(c, 2, ARG(3));
    if (ARG(0) == 0) {
        ARG(0) = s1;
        s1 = set_s(c, 1, s2);
        s2 = set_s(c, 2, ARG(0));
    }
    ARG(0) = s0; call(c, f_08826184, 0x08839C34u);
    *W(s0 + 112) = s1;
    *W(s0 + 116) = s2;
    ARG(0) = (uint32_t)S8(s1 + 338);
    s3 = set_s(c, 3, RESULT);
    *B(s0 + 50) = (uint8_t)ARG(0);
    ARG(1) = (uint32_t)S8(s2 + 338);
    ARG(0) = (uint32_t)S16(s0 + 56);
    *B(s0 + 51) = (uint8_t)ARG(1);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(s1 + 112);
        int full = ARG(0) == s4;
        ARG(0) = 0xFFFFFFFFu;
        *B(s0 + 83) = full ? 0xFF : 0;
        ARG(0) = (uint32_t)S8(s2 + 373);
        {
            int air = ARG(0) != 0;
            ARG(0) = 0xFFFFFFFFu;
            if (!air) *B(s2 + 407) = 0xFF;
        }
        ARG(1) = (uint32_t)S8(s1 + 374) + 1;
        ARG(0) = (uint32_t)S8(s0 + 8);
        ARG(2) = ARG(1) << 24;
        *B(s1 + 374) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24);
        {
            int more = ARG(1) != ARG(0);
            ARG(1) = 0xFFFFFFFFu;
            if (more) goto out;
        }
        *B(s0 + 5) = 0xFF;
        ARG(2) = (uint32_t)S8(s0 + 79);
        *B(s0 + 32) = 0;
        if (ARG(2) == 0) {
            ARG(2) = (uint32_t)S16(s0 + 2);
            ARG(0) -= 1;
            if (ARG(0) == ARG(2)) {
                ARG(0) = (uint32_t)S8(s0 + 55);
                *B(s0 + 32) = (uint8_t)ARG(1);
                ARG(0) += 1;
                *B(s0 + 55) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = (uint32_t)S8(s1 + 373);
        {
            int air = ARG(0) != 0;
            ARG(0) = 0x09510000u;
            if (air) goto out;
        }
        ARG(0) = 0x09517A78u; call(c, f_08839098, 0x08839CE8u);
        goto out;
    }
    ARG(1) = ARG(0);
    *B(s0 + 83) = 0;
    s5 = set_s(c, 5, 3);
    ARG(0) = (uint32_t)S8(s0 + 64);
    if (ARG(1) == s5) {
        ARG(0) &= 0x1;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(s3 + 338);
            *B(s0 + 50) = (uint8_t)ARG(0);
        }
    } else if (ARG(0) == s5) {
        ARG(0) = (uint32_t)S8(s3 + 338);
        *B(s0 + 50) = (uint8_t)ARG(0);
    }
    ARG(0) = s0; call(c, f_088261A0, 0x08839D34u);
    ARG(0) = RESULT;
    ARG(1) = ARG(0) & 0x1;
    ARG(2) = 0xFFFFFFFFu;
    if (ARG(1) == 0) {
        *B(s2 + 407) = 0xFF;
        *B(s3 + 407) = 0xFF;
        ARG(3) = (uint32_t)S16(s1 + 112);
        if (ARG(3) == s4) *B(s0 + 83) = 0xFF;
        ARG(2) = (uint32_t)S8(s1 + 374) + 1;
        *B(s1 + 374) = (uint8_t)ARG(2);
    } else {
        ARG(2) = (uint32_t)S16(s1 + 112);
        if (ARG(2) == s4) {
            ARG(2) = (uint32_t)S16(s3 + 112);
            int full = ARG(2) == s4;
            ARG(2) = 0xFFFFFFFFu;
            if (full) *B(s0 + 83) = 0xFF;
        }
        ARG(2) = (uint32_t)S8(s1 + 374) + 1;
        *B(s1 + 374) = (uint8_t)ARG(2);
        ARG(2) = (uint32_t)S8(s3 + 374) + 1;
        *B(s3 + 374) = (uint8_t)ARG(2);
    }
    s1 = set_s(c, 1, (uint32_t)S8(s1 + 374));
    ARG(2) = (uint32_t)S8(s0 + 8);
    {
        int more = ARG(2) != s1;
        ARG(3) = 0xFFFFFFFFu;
        if (more) goto out;
    }
    round_end_mark(c, ARG(2));
    ARG(2) = (uint32_t)S16(s0 + 56);
    {
        int skip = ARG(1) == 0 ? ARG(2) == s5 : ARG(2) != s5;
        ARG(0) &= 0x2;
        if (skip) goto out;
    }
    {
        int set = ARG(0) != 0;
        ARG(0) = 0x09510000u;
        if (set) goto out;
    }
    ARG(0) = 0x09517A78u; call(c, f_08839098, ARG(1) == 0 ? 0x08839DFCu : 0x08839E1Cu);
out:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_s(c, 36, 5);
    frame_take_ra(c, 40);
    frame_free(c, 0x30);
}



void f_08824164(Cpu *c);
void f_08824200(Cpu *c);
void f_08838D74(Cpu *c);
void f_08838E98(Cpu *c);

/* 08839E40: a fighter's start (0x08838D74 with the row's +15..+17 bytes). */
static void row_fighter_start(Cpu *c, uint32_t who, uint32_t a1, uint32_t ra) {
    ARG(1) = a1;
    ARG(2) = (uint32_t)S8(c->r[20] + 16);
    ARG(3) = (uint32_t)S8(c->r[20] + 17);
    ARG(0) = who; c->r[31] = ra; f_08838D74(c);
}

/* 08839E40: the 0x08824200 pairing (a, b, c, 0). */
static void row_pair(Cpu *c, uint32_t a, uint32_t b, uint32_t d, uint32_t ra) {
    ARG(0) = a;
    ARG(1) = b;
    ARG(2) = d;
    ARG(3) = 0; c->r[31] = ra; f_08824200(c);
}

/* 08839E40: one of the three 2-on-1 partner slots (row +15/+18/+21 and the two bytes after),
 * 0x08838E98 (x, the side's 0x09517A28/50 record, slot) unless the slot's byte is negative. */
static void row_partner(Cpu *c, uint32_t off, uint32_t slot, uint32_t ra) {
    ARG(0) = (uint32_t)S8(c->r[20] + off);
    int none = (int32_t)ARG(0) < 0;
    if (slot != 0 || !none) ARG(3) = ARG(0);
    if (none) return;
    c->r[8] = (uint32_t)S8(c->r[20] + off + 1);
    c->r[9] = (uint32_t)S8(c->r[20] + off + 2);
    c->r[18] += 1;
    ARG(0) = c->r[17];
    ARG(1) = c->r[19];
    ARG(2) = slot; c->r[31] = ra; f_08838E98(c);
}

/* (round a, data d, record r, x, y): the round's set-up from the record's +860 mode table: d's
 * +48 x's side, +908 the table's +7, +907 the first stage not yet cleared (+898 bits, of +908 +
 * 1), the 24-byte row, +896 the stage (by +856's 0x08A11DF4 table on mode +114 3), d's +901..
 * +919 from the row, a's +8/+20/+72/+100/+56, a's +76 the row's rounds - 1, the third/fourth
 * fighters' sides 2/3; then by the row's kind (+904): 2 a 2-on-1 against x (partners through
 * 0x08838E98, the record's +0..+9), 1 and 3 both extra fighters (0x08838D74, 0x08824200), 5 and
 * 4 one extra with the player's pair (by +53), else y alone (0x08838D74, 0x08824164, +430 1
 * on stance 0xA). */
SFA_FUNC(08839E40, round_row_setup) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    frame_alloc(c, 0x40);
    t2 = set_reg(c, R_T2, ARG(2));
    frame_keep_s(c, 36, 1);
    gaddr s1 = set_s(c, 1, ARG(3));
    ARG(2) = *W(t2 + 860);
    ARG(3) = (uint32_t)S8(s1 + 337);
    *B(ARG(1) + 48) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)S8(ARG(2) + 7);
    *B(t2 + 908) = (uint8_t)ARG(3);
    t1 = set_reg(c, R_T1, (uint32_t)S8(t2 + 908));
    frame_keep_s(c, 40, 2);
    gaddr s2 = set_s(c, 2, t0);
    frame_keep_s(c, 32, 0);
    frame_keep_s(c, 52, 5);
    frame_keep_s(c, 56, 6);
    gaddr s0 = set_s(c, 0, ARG(0));
    t0 = set_reg(c, R_T0, 0);
    t1 = set_reg(c, R_T1, t1 + 1);
    frame_keep_s(c, 44, 3);
    frame_keep_s(c, 48, 4);
    ARG(0) = ARG(1);
    t3 = set_reg(c, R_T3, (int32_t)t0 < (int32_t)t1);
    gaddr s3 = set_s(c, 3, 1);
    gaddr s4 = set_s(c, 4, *W(ARG(2)));
    ARG(3) = 3;
    gaddr s5 = set_s(c, 5, 0x092E47D0u);
    gaddr s6 = set_s(c, 6, 0x092E4C68u);
    frame_keep_ra(c, 60);
    ARG(1) = t2;
    if (t3 != 0) {
        t2 = set_reg(c, R_T2, (uint32_t)S8(ARG(1) + 898));
        t3 = set_reg(c, R_T3, s3 << (t0 & 31));
        for (;;) {
            t3 = set_reg(c, R_T3, t2 & t3);
            if (t3 == 0) break;
            t0 = set_reg(c, R_T0, t0 + 1);
            t3 = set_reg(c, R_T3, (int32_t)t0 < (int32_t)t1);
            int more = t3 != 0;
            t3 = set_reg(c, R_T3, s3 << (t0 & 31));
            if (!more) break;
        }
    }
    t1 = set_reg(c, R_T1, t0 << 3);
    t2 = set_reg(c, R_T2, t1 + t1);
    *B(ARG(1) + 907) = (uint8_t)t0;
    t1 = set_reg(c, R_T1, t1 + (t2));
    t0 = set_reg(c, R_T0, (uint32_t)S8(s0 + 114));
    s4 = set_s(c, 4, s4 + (t1));
    {
        int other = t0 != ARG(3);
        ARG(2) = (uint32_t)S8(ARG(2) + 4);
        if (!other) {
            t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(1) + 856));
            t1 = set_reg(c, R_T1, 0x08A11DF4u);
            t0 = set_reg(c, R_T0, *W((t0 << 2) + t1));
            ARG(2) = (uint32_t)S8(t0 + ARG(2));
        }
        ARG(2) = (uint32_t)(int32_t)(int8_t)ARG(2);
        *H(ARG(1) + 896) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)S8(s4 + 3);
    }
    {
        static const struct { uint8_t from; uint16_t to; uint8_t sign; } copy[13] = {
            { 3, 906, 1 }, { 0, 904, 1 }, { 2, 905, 1 }, { 4, 909, 1 }, { 1, 913, 1 }, { 14, 902, 1 },
            { 13, 901, 1 }, { 5, 912, 0 }, { 6, 914, 1 }, { 7, 915, 1 }, { 8, 916, 1 }, { 9, 917, 1 },
            { 10, 918, 1 },
        };
        for (int i = 0; i < 13; i++) {
            if (i) ARG(2) = copy[i].sign ? (uint32_t)S8(s4 + copy[i].from) : *B(s4 + copy[i].from);
            if (i == 11) t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(1) + 907));
            *B(ARG(1) + copy[i].to) = (uint8_t)ARG(2);
        }
    }
    ARG(2) = (uint32_t)S8(s4 + 11);
    t0 = set_reg(c, R_T0, (uint32_t)((int32_t)(t0 << 24) >> 24));
    *B(ARG(1) + 919) = (uint8_t)ARG(2);
    *H(ARG(0) + 20) = (uint16_t)t0;
    ARG(2) = (uint32_t)S8(ARG(1) + 905);
    *B(ARG(0) + 8) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1) + 908);
    *H(ARG(0) + 72) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 896);
    t0 = set_reg(c, R_T0, 2);
    *H(ARG(0) + 100) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1) + 905) - 1;
    *B(s0 + 76) = (uint8_t)ARG(2);
    *H(ARG(0) + 56) = 0;
    *B(s5 + 337) = 2;
    *B(s6 + 337) = (uint8_t)ARG(3);
    ARG(2) = (uint32_t)S8(ARG(1) + 904);
    if (ARG(2) == t0) {
        ARG(1) = (uint32_t)S8(s2 + 337);
        ARG(1) = s3 << (ARG(1) & 31);
        *B(ARG(0) + 156) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S8(s0 + 53) & 0x1;
        s3 = set_s(c, 3, ARG(1) != 0 ? 0x09517A50u : 0x09517A28u);
        s2 = set_s(c, 2, 0);
        row_partner(c, 15, 0, 0x0883A064u);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        row_partner(c, 18, 1, 0x0883A08Cu);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        row_partner(c, 21, 2, 0x0883A0B4u);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = s2 - 1;
        *B(s3) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(s0 + 53) & 0x1;
        s0 = set_s(c, 0, (uint32_t)S8(s1 + 338));
        ARG(0) = ARG(0) != 0 ? 0x09517A28u : 0x09517A50u;
        *B(ARG(0) + 3) = (uint8_t)s0;
        ARG(1) = (uint32_t)S8(s1 + 386);
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S8(s1 + 376);
        *B(ARG(0)) = 0;
        *B(ARG(0) + 9) = (uint8_t)ARG(1);
        goto out;
    }
    {
        int other = ARG(2) != s3;
        t0 = set_reg(c, R_T0, 5);
        if (!other) {
            ARG(2) = s3 << ((uint32_t)S8(s5 + 337) & 31);
            ARG(3) = s3 << ((uint32_t)S8(s6 + 337) & 31);
            ARG(2) |= ARG(3);
            *B(ARG(0) + 156) = (uint8_t)ARG(2);
            ARG(2) = (uint32_t)S8(s4 + 12);
            *B(ARG(1) + 910) = (uint8_t)ARG(2);
            row_fighter_start(c, s5, (uint32_t)S8(s4 + 15), 0x0883A138u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            row_fighter_start(c, s6, (uint32_t)S8(s4 + 18), 0x0883A14Cu);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            row_pair(c, s1, s5, s6, 0x0883A160u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            goto out;
        }
    }
    if (ARG(2) == t0) {
        ARG(2) = s3 << ((uint32_t)S8(s5 + 337) & 31);
        *B(ARG(0) + 156) = (uint8_t)ARG(2);
        ARG(2) = (uint32_t)S8(s4 + 12);
        *B(ARG(1) + 910) = (uint8_t)ARG(2);
        row_fighter_start(c, s5, (uint32_t)S8(s4 + 15), 0x0883A198u);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(1) = (uint32_t)S8(s0 + 53) & 0x1;
        ARG(0) = (uint32_t)S8(s4 + 18);
        s1 = set_s(c, 1, 0x092E4338u);
        s0 = set_s(c, 0, 0x092E3EA0u);
        if (ARG(1) != 0) {
            ARG(1) = ARG(0);
            ARG(2) = (uint32_t)S8(s0 + 386);
            ARG(3) = (uint32_t)S8(s0 + 376);
            ARG(0) = s1; call(c, f_08838D74, 0x0883A1CCu);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            row_pair(c, s0, s1, s5, 0x0883A1E0u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        } else {
            ARG(1) = ARG(0);
            ARG(2) = (uint32_t)S8(s1 + 386);
            ARG(3) = (uint32_t)S8(s1 + 376);
            ARG(0) = s0; call(c, f_08838D74, 0x0883A1FCu);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            row_pair(c, s1, s0, s5, 0x0883A210u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        }
        goto out;
    }
    {
        int other = ARG(2) != ARG(3);
        ARG(1) = 4;
        if (!other) {
            ARG(1) = s3 << ((uint32_t)S8(s5 + 337) & 31);
            ARG(2) = s3 << ((uint32_t)S8(s6 + 337) & 31);
            ARG(1) |= ARG(2);
            *B(ARG(0) + 156) = (uint8_t)ARG(1);
            row_fighter_start(c, s5, (uint32_t)S8(s4 + 15), 0x0883A24Cu);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            row_fighter_start(c, s6, (uint32_t)S8(s4 + 18), 0x0883A260u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            row_pair(c, s1, s5, s6, 0x0883A274u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            goto out;
        }
    }
    if (ARG(2) == ARG(1)) {
        ARG(1) = s3 << ((uint32_t)S8(s5 + 337) & 31);
        *B(ARG(0) + 156) = (uint8_t)ARG(1);
        row_fighter_start(c, s5, (uint32_t)S8(s4 + 15), 0x0883A2A4u);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(1) = (uint32_t)S8(s0 + 53) & 0x1;
        ARG(0) = (uint32_t)S8(s4 + 18);
        s0 = set_s(c, 0, 0x092E4338u);
        s1 = set_s(c, 1, 0x092E3EA0u);
        if (ARG(1) != 0) {
            ARG(1) = ARG(0);
            ARG(2) = (uint32_t)S8(s1 + 386);
            ARG(3) = (uint32_t)S8(s1 + 376);
            ARG(0) = s0; call(c, f_08838D74, 0x0883A2D8u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            row_pair(c, s1, s0, s5, 0x0883A2ECu);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        } else {
            ARG(1) = ARG(0);
            ARG(2) = (uint32_t)S8(s0 + 386);
            ARG(3) = (uint32_t)S8(s0 + 376);
            ARG(0) = s1; call(c, f_08838D74, 0x0883A308u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            row_pair(c, s0, s1, s5, 0x0883A31Cu);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        }
        goto out;
    }
    ARG(1) = s3 << ((uint32_t)S8(s2 + 337) & 31);
    *B(ARG(0) + 156) = (uint8_t)ARG(1);
    row_fighter_start(c, s2, (uint32_t)S8(s4 + 15), 0x0883A340u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    ARG(0) = s1;
    ARG(1) = s2; call(c, f_08824164, 0x0883A34Cu);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    ARG(0) = (uint32_t)S8(s2 + 338);
    ARG(1) = 0xA;
    if (ARG(0) == ARG(1)) *B(s2 + 430) = (uint8_t)s3;
out:
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_s(c, 44, 3);
    frame_take_s(c, 48, 4);
    frame_take_s(c, 52, 5);
    frame_take_s(c, 56, 6);
    frame_take_ra(c, 60);
    frame_free(c, 0x40);
}



void f_0880A39C(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08814670(Cpu *c);
void f_08821B6C(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08823338(Cpu *c);
void f_0882AE20(Cpu *c);
void f_0882E0D0(Cpu *c);
void f_08837CC4(Cpu *c);
void f_088389A0(Cpu *c);
void f_0883DF50(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);

/* (round, fighter): the team order screen by +4 (0x08B01F50 the menu, s3 the deciding side's
 * team block in 0x09358410: +0x118 for the 2P side, else +0x46C, its +58 the members chosen).
 * 0 sets it up: the round's halfwords cleared, 0x08821F9C, 0x0882E0D0, two 0x11 panels, the
 * cursor (+0 0xFF, +1 / +3 0), and the next pick (+8 the count + chosen; the third panel and
 * mode 2, or in the 0x09517A78 +856 mode 5 the fixed mode 4 (+20 1); else mode 3 with
 * 0x088389A0 (1)); 1 runs the menu (0x08821B6C with the pad copy) until 0x80 confirms (sound
 * 0x39); 2 waits for +93 to clear, then 0x0880A39C and 0x08821F9C; later by +20 / +8 the
 * picks go on (0x08837CC4), the order is taken (0x0882AE20 with +70 1 / +150 0 / +58 1), the
 * screen ends (0x0883DF50 (1), with a first-time 0x08814670 / 0x0882E0D0), or the scene moves
 * to 6. Then 0x08887AFC and 0x0880B6CC. A 0x60 frame keeping s0..s5. */
SFA_FUNC(08839810, team_order_screen) {
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    gaddr sp = frame_alloc(c, 0x60);
    uint32_t round = ARG(0), f = ARG(1);
    c->r[8] = f;
    ARG(1) = (uint32_t)S8(round + 53);
    *W(sp + 64) = s1;
    *W(sp + 68) = s2;
    const uint32_t T = 0x09517A78u, menu = 0x08B01F50u, teams = 0x09358410u;
    s1 = set_s(c, 1, T);
    s2 = set_s(c, 2, menu);
    *W(sp + 60) = s0;
    *W(sp + 76) = s4;
    uint32_t state = *H(round + 4);
    ARG(2) = state;
    s0 = set_s(c, 0, round);
    ARG(1) &= 1;
    s4 = set_s(c, 4, 1);
    ARG(3) = teams;
    *W(sp + 72) = s3;
    *W(sp + 80) = s5;
    *W(sp + 84) = return_address(c);
    ARG(0) = f;
    uint32_t team = teams + (ARG(1) != 0 ? 0x118 : 0x46C);
    s3 = set_s(c, 3, team);
    if (state == 0) {
        ARG(1) = 1;
        *H(round + 4) = 1;
        ARG(2) = 0xFFFFFFFFu;
        *B(round + 72) = 0xFF;
        *B(round + 43) = 1;
        *B(f + 37) = 1;
        ARG(1) = 0;
        *B(f + 81) = 0;
        *H(round + 22) = 0; *H(round + 20) = 0; *H(round + 18) = 0; *H(round + 16) = 0;
        *H(round + 10) = 0; *H(round + 8) = 0; *H(round + 6) = 0;
        *B(f + 15) = 0;
        ARG(0) = (uint32_t)S8(round + 53) & 1;
        s5 = set_s(c, 5, ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u);
        call(c, f_08821F9C, 0x088398E8u);
        call(c, f_0882E0D0, 0x088398F0u);
        ARG(0) = 0x11; ARG(1) = 0; call(c, f_08823338, 0x088398FCu);
        ARG(0) = 0x11; ARG(1) = 1; call(c, f_08823338, 0x08839908u);
        *B(menu) = 0xFF;
        *B(menu + 3) = 0;
        *B(menu + 1) = 0;
        uint32_t chosen = (uint32_t)S8(team + 58);
        s3 = set_s(c, 3, chosen);
        if (chosen != 0) {
            ARG(0) = *B(menu + 1) + chosen;
            ARG(1) = 2;
            *H(round + 8) = (uint16_t)ARG(0);
            *B(menu + 2) = 2;
            ARG(0) = 0x11; ARG(1) = 2; call(c, f_08823338, 0x08839944u);
        } else {
            ARG(0) = (uint32_t)S8(T + 856);
            ARG(1) = 5;
            if (ARG(0) == 5) {
                *H(round + 20) = 1;
                *B(menu + 2) = 4;
                ARG(0) = 0x11; ARG(1) = 4; call(c, f_08823338, 0x08839974u);
            } else {
                ARG(0) = *B(menu + 1) + chosen;
                ARG(1) = 3;
                *H(round + 8) = (uint16_t)ARG(0);
                *B(menu + 2) = 3;
                ARG(0) = 0x11; ARG(1) = 2; call(c, f_08823338, 0x0883999Cu);
            }
            ARG(0) = T; ARG(1) = s5; ARG(2) = 1;
            call(c, f_088389A0, 0x088399ACu);
        }
        ARG(0) = 0x20;
        *H(menu + 4) = 0x20;
        *H(menu + 6) = 0x20;
        goto draw;
    }
    if (state == 1) {
        uint32_t pad = ARG(1) != 0 ? 0x08E75BA0u : 0x08E75BCCu;
        for (int k = 0; k < 11; k++) *W(sp + 16 + 4 * k) = *W(pad + 4 * k);
        ARG(2) = *W(pad + 28); ARG(3) = *W(pad + 32);
        ARG(0) = menu; ARG(1) = sp + 0x10;
        call(c, f_08821B6C, 0x08839A3Cu);
        ARG(0) = (uint32_t)S16(round + 20);
        s2 = set_s(c, 2, *B(menu + 1));
        if (ARG(0) != 0) ARG(0) = s2 & 0xFF;
        else ARG(0) = s2 + (uint32_t)S8(team + 58);
        *H(round + 8) = (uint16_t)ARG(0);
        ARG(0) = *W(sp + 28) & 0x80;
        if (ARG(0) != 0) {
            ARG(1) = (uint32_t)*H(round + 4) + 1;
            ARG(0) = 0;
            *H(round + 4) = (uint16_t)ARG(1);
            ARG(1) = 0x39; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x08839A8Cu);
        }
        goto draw;
    }
    if (state == 2) {
        ARG(1) = 2;
        ARG(0) = 3;
        if (S8(round + 93) != 0) goto draw;
        *H(round + 4) = 3;
        *H(round + 6) = 0;
        call(c, f_0880A39C, 0x08839AB4u);
        call(c, f_08821F9C, 0x08839ABCu);
        goto draw;
    }
    ARG(1) = 2;
    ARG(2) = (uint32_t)S16(round + 20);
    uint32_t pick = *H(round + 8);
    ARG(1) = pick;
    int fixed = ARG(2) != 0;
    if (fixed) ARG(2) = (int32_t)pick < 2;
    else if ((int32_t)pick > 0) ARG(0) = (int32_t)pick < 2;
    if (pick == 0) {
        ARG(1) = f;
        ARG(0) = round;
        call(c, f_08837CC4, 0x08839B6Cu);
        call(c, f_0882E0D0, 0x08839B74u);
        goto draw;
    }
    if (fixed && pick == 1) {
        ARG(1) = f;
        *B(f + 70) = 1;
        *B(f + 150) = 0;
        *B(team + 58) = 1;
        ARG(0) = round;
        call(c, f_0882AE20, 0x08839BB0u);
        goto draw;
    }
    if (fixed) ARG(0) = (int32_t)pick < 3;
    if ((fixed && pick < 3) || (!fixed && pick == 1)) {
        ARG(0) = *H(round + 6);
        if (ARG(0) == 0) {
            ARG(0) = 1;
            *H(round + 6) = 1;
            *H(round + 10) = 0;
            call(c, f_08814670, 0x08839B1Cu);
            call(c, f_0882E0D0, 0x08839B24u);
        } else ARG(0) += 1;
        ARG(0) = 1; call(c, f_0883DF50, 0x08839B2Cu);
        goto out;
    }
    ARG(0) = 6;
    *H(round + 2) = 6;
    *H(round + 18) = 0;
    *H(round + 16) = 0;
    *H(round + 14) = 0;
    *H(round + 6) = 0;
    *H(round + 4) = 0;
draw:
    call(c, f_08887AFC, 0x08839BB8u);
    call(c, f_0880B6CC, 0x08839BC0u);
out:
    s0 = set_s(c, 0, *W(sp + 60));
    s1 = set_s(c, 1, *W(sp + 64));
    s2 = set_s(c, 2, *W(sp + 68));
    s3 = set_s(c, 3, *W(sp + 72));
    s4 = set_s(c, 4, *W(sp + 76));
    s5 = set_s(c, 5, *W(sp + 80));
    set_return_address(c, *W(sp + 84));
    frame_free(c, 0x60);
}


/* (owner, type, sub): an object made from the twelve 0x168-byte slots by the owner's +121 (0x09510F28
   down, free count 0x095176F0; or 0x09512008 down, 0x095176F1, and +345 = 1): in use, its type, +86 from
   the owner, white, still. The answer is it, or 0 when all twelve are taken. */
SFA_FUNC(08822D2C, object_make_12) {
    gaddr o = ARG(0);
    uint32_t type = ARG(1) & 0xFF, sub = ARG(2) & 0xFF;
    int second = S8(o + 121) != 0;
    gaddr at = second ? 0x09512008u : 0x09510F28u;
    int n;
    for (n = 12; n > 0; n--, at -= 0x168) if (*B(at) == 0) break;
    if (n == 0) { RETURN(0); return; }
    gaddr cnt = second ? 0x095176F1u : 0x095176F0u;
    *B(cnt) = (uint8_t)(S8(cnt) - 1);
    *B(at) = 1;
    *B(at + 2) = (uint8_t)type;
    *B(at + 3) = (uint8_t)sub;
    *B(at + 345) = (uint8_t)second;
    *W(at + 148) = 0;
    *H(at + 86) = *H(o + 86);
    *W(at + 164) = 0;
    *B(at + 163) = 0xFF; *B(at + 162) = 0xFF; *B(at + 161) = 0xFF; *B(at + 160) = 0xFF;
    *B(at + 168) = 0; *B(at + 169) = 0;
    *W(at + 108) = 0; *W(at + 104) = 0; *W(at + 100) = 0; *W(at + 96) = 0;
    *W(at + 20) = 0; *W(at + 16) = 0;
    RETURN(at);
}



/* (record): the word at 0x08A0E264 by its +56. */
SFA_FUNC(08826184, word_by_56) { RETURN(*W(0x08A0E264u + (uint32_t)(int32_t)S16(ARG(0) + 56) * 4)); }

