/* The fight's memory, cleared before a first fight.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"

void f_088BE4E0(Cpu *c);   /* (fighter, player, 0): a player's fighter reset */
void f_08823BEC(Cpu *c);   /* (game, battle) */
void f_088BE69C(Cpu *c);   /* (game, battle) */
void f_088365A0(Cpu *c);   /* (): the line-up's handicaps */

#define GAME      0x08E75910u
#define BATTLE    0x092E1228u
#define FIGHTER_1 0x092E3EA0u
#define FIGHTER_2 0x092E4338u

/* (): the battle's and the game's flags and counts are cleared (a few start at other values), the
   two players' fighters reset, and the fight's set-up functions run. */
SFA_FUNC(088BE39C, fight_memory_reset) {
    static const uint8_t BATTLE_CLEARED[] = {
        79, 59, 66, 60, 85, 104, 63, 96, 37, 58, 35, 61, 30, 29, 28, 84, 36, 44, 42,
        15, 11, 13, 7, 5, 22, 45, 4,
    };
    static const uint8_t GAME_CLEARED[] = { 125, 41, 53, 56, 71, 69, 59, 58, 57, 39, 38, 44 };
    for (unsigned i = 0; i < sizeof BATTLE_CLEARED; i++) *B(BATTLE + BATTLE_CLEARED[i]) = 0;
    for (unsigned i = 0; i < sizeof GAME_CLEARED; i++) *B(GAME + GAME_CLEARED[i]) = 0;
    *B(GAME + 72) = 0xFF;
    *B(GAME + 43) = 1;
    *B(BATTLE + 48) = 0xFF;
    *B(BATTLE + 31) = (uint8_t)S8(GAME + 44);
    *H(BATTLE + 72) = 9;
    *H(BATTLE + 20) = 8;
    CALL3(f_088BE4E0, FIGHTER_1, 0, 0);
    CALL3(f_088BE4E0, FIGHTER_2, 1, 0);
    CALL2(f_08823BEC, GAME, BATTLE);
    CALL2(f_088BE69C, GAME, BATTLE);
    CALL0(f_088365A0);
}

/* ---- the fight reset in its three sizes ---- */

void f_08822040(Cpu *c);   /* (): the fight reset */
void f_08823304(Cpu *c);   /* (): the game's objects cleared */
void f_08822C84(Cpu *c);   /* (): the layers cleared */
void f_0880A8B8(Cpu *c); void f_0880A8F4(Cpu *c);   /* (): the text queues cleared */
void f_08822C00(Cpu *c);   /* (): the fighters cleared */
void f_08822D04(Cpu *c);   /* (): the battle record cleared */
void f_08822A64(Cpu *c);   /* (): 0x092E5100 cleared */

/* (): the fight reset and the game's objects cleared. */
SFA_FUNC(08821FC8, fight_reset_objects) { f_08822040(c); f_08823304(c); }

/* (): the layers too. */
SFA_FUNC(08821F9C, fight_reset_layers) { f_08822C84(c); f_08822040(c); f_08823304(c); }

/* (): everything: the text queues, the fighters, the layers, the battle record, 0x092E5100, then the
   fight reset and the game's objects. */
SFA_FUNC(08821FEC, fight_reset_all) {
    f_0880A8B8(c); f_0880A8F4(c);
    f_08822C00(c); f_08822C84(c); f_08822D04(c); f_08822A64(c);
    f_08822040(c); f_08823304(c);
}

/* ---- screens that reset the fight as they start ---- */

void f_0880A39C(Cpu *c);   /* (): 0x092DCA40 filled */

/* A screen record's step words +2 - +22 cleared (all but +12). */
static void steps_cleared(gaddr screen) {
    for (int at = 22; at >= 14; at -= 2) *H(screen + (uint32_t)at) = 0;
    for (int at = 10; at >= 2; at -= 2) *H(screen + (uint32_t)at) = 0;
}

/* (screen): unless +38, its next step (+4) with +6 - +22 cleared (not +12 / +14), and the fight reset. */
SFA_FUNC(08896190, screen_start_reset) {
    gaddr screen = ARG(0);
    if (S8(screen + 38) != 0) return;
    ARG(1) = (uint32_t)*H(screen + 4) + 1;
    *H(screen + 4) = (uint16_t)ARG(1);
    *H(screen + 22) = 0; *H(screen + 20) = 0; *H(screen + 18) = 0; *H(screen + 16) = 0;
    *H(screen + 10) = 0; *H(screen + 8) = 0; *H(screen + 6) = 0;
    f_08821FC8(c);
}

/* (screen, record): its next screen (+0) with its steps cleared, the record's +6 = 0, and the fight
   reset with the layers. */
SFA_FUNC(089DE3F4, screen_next_reset_layers) {
    gaddr screen = ARG(0), record = ARG(1);
    ARG(2) = (uint32_t)*H(screen) + 1;
    *H(screen) = (uint16_t)ARG(2);
    steps_cleared(screen);
    *B(record + 6) = 0;
    f_08821F9C(c);
}

/* (): GAME's next screen with its steps cleared, and the whole fight reset. */
SFA_FUNC(088B2FE8, game_next_screen_reset) {
    steps_cleared(GAME);
    uint32_t screen = *H(GAME);
    *H(GAME) = (uint16_t)(screen + 1);
    ARG(0) = screen + 1; ARG(1) = 0x08E70000u; ARG(2) = GAME; ARG(3) = screen;
    f_08821FEC(c);
}

/* (screen): unless +93, its next screen with its steps cleared, the whole fight reset and 0x092DCA40
   filled. */
SFA_FUNC(088BE118, screen_next_reset_all) {
    gaddr screen = ARG(0);
    if (S8(screen + 93) != 0) return;
    ARG(1) = (uint32_t)*H(screen) + 1;
    *H(screen) = (uint16_t)ARG(1);
    steps_cleared(screen);
    f_08821FEC(c);
    f_0880A39C(c);
}

/* (screen): on its signal (+20's low byte 0xFE) it starts with the fight reset. */
SFA_FUNC(08896160, screen_reset_on_fe) {
    ARG(1) = (uint32_t)S16(ARG(0) + 20) & 0xFF;
    ARG(2) = 0xFE;
    if (ARG(1) == 0xFE) f_08896190(c);
}

/* ---- the fight reset itself ---- */

#include "../select/slot_tables.h"

#define F_IN_USE_8     8
#define CARRIED        0x095177C8u   /* eight records of 0x14: the first cleared and carried on */
#define CARRIED_SIZE   0x14u
#define MARKS          0x09517868u   /* twelve records of 0x18: +0 cleared */
#define MARKS_END      (MARKS + 0x120)

void f_08822AA8(Cpu *c);   /* (): the fighters' steps reset */
void f_08822808(Cpu *c);   /* (): the 0x168-byte pools reset */
void f_08822934(Cpu *c);   /* (): pool 4 reset */
void f_088229CC(Cpu *c);   /* (): pool 7 reset */
void f_08822144(Cpu *c);   /* (): the fight's objects reset */
void f_08822444(Cpu *c);   /* (): pool 5 reset */
void f_08822B60(Cpu *c);   /* (): the ticker cleared */

/* (): the fighters' steps, the pools and the game's objects reset. */
SFA_FUNC(08821F58, fight_reset_short) {
    f_08822AA8(c); f_08822808(c); f_08822934(c); f_088229CC(c); f_08823304(c); f_08822144(c);
}

/* (): as the short reset for a new fight: also fighters 3 and 4 out, pool 5 and the ticker, the first
   carried record cleared and carried into the seven after it, and the twelve marks cleared. */
SFA_FUNC(08822040, fight_reset) {
    f_08822AA8(c);
    *B(fighter_at(2) + F_IN_USE_8) = 0;
    ARG(0) = fighter_at(3);
    *B(fighter_at(3) + F_IN_USE_8) = 0;
    f_08822808(c); f_08822934(c); f_088229CC(c); f_08822444(c); f_08822B60(c);
    for (uint32_t i = 0; i < CARRIED_SIZE; i++) *B(CARRIED + i) = 0;
    uint32_t w[5] = { 0 };
    for (uint32_t k = 0; k < 7; k++) {
        gaddr from = CARRIED + k * CARRIED_SIZE;
        for (int i = 0; i < 5; i++) w[i] = *W(from + 4 * i);
        for (int i = 0; i < 5; i++) *W(from + CARRIED_SIZE + 4 * i) = w[i];
    }
    for (gaddr mark = MARKS; mark < MARKS_END; mark += 0x18) *B(mark) = 0;
    ARG(0) = MARKS_END; ARG(1) = MARKS_END; ARG(2) = 0;
    ARG(3) = CARRIED + CARRIED_SIZE * 8; set_reg(c, R_T0, 8); set_reg(c, R_T1, 0); set_reg(c, R_T2, w[4]); set_reg(c, R_T3, w[2]);
    f_08822144(c);
}

/* ---- the fight's objects reset ---- */

#define DRAWN_FIGHTERS_R 0x092E22E8u   /* the four fighters, in drawing order */

void f_0882222C(Cpu *c);   /* (): pool 6 reset */
void f_088222C4(Cpu *c);   /* (): pool 3 reset */
void f_0882235C(Cpu *c);   /* (): the small objects reset */
void f_088226E0(Cpu *c);   /* (0): the fight's tables cleared */
void f_088224DC(Cpu *c);   /* (0): the sprites reset */

/* (): the pools and small objects reset, the four fighters in their drawing order, the fight's tables
   cleared and the sprites reset. */
SFA_FUNC(08822144, fight_objects_reset) {
    f_0882222C(c); f_088222C4(c); f_0882235C(c);
    for (uint32_t side = 0; side < 4; side++) *W(DRAWN_FIGHTERS_R + side * 4) = fighter_at(side);
    ARG(1) = fighter_at(3);
    ARG(0) = 0; f_088226E0(c);
    ARG(0) = 0; f_088224DC(c);
}

/* ---- a fighter's first state, and the fighters and stage at random ---- */

#define F_SIDE_FR      337
#define F_KEYS         362           /* u16 */
#define F_START_LIFE_FR 420          /* s16 */

void f_088BE210(Cpu *c);   /* (fighter): its character and ISM at random */
void f_0883021C(Cpu *c);   /* (character, n): one picked at random (the stage) */

/* (fighter, side, keys): a fighter's first state: in use, its side, the keys, a start life of 0x90,
   +360 and +373 set, the rest of its choices cleared. */
SFA_FUNC(088BE4E0, fighter_first_state) {
    gaddr fighter = ARG(0);
    uint32_t side = ARG(1), keys = ARG(2);
    *B(fighter) = 1;
    *B(fighter + F_SIDE_FR) = (uint8_t)side; *B(fighter + 2) = (uint8_t)side;
    *B(fighter + 373) = 1;
    *B(fighter + 429) = 0; *H(fighter + 404) = 0; *W(fighter + 400) = 0;
    static const uint16_t CLEARED[] = { 432, 413, 431, 428, 385, 430, 450, 386, 361, 411, 407, 451 };
    for (unsigned i = 0; i < sizeof CLEARED / sizeof CLEARED[0]; i++) *B(fighter + CLEARED[i]) = 0;
    *H(fighter + 424) = 0; *H(fighter + 426) = 0;
    *B(fighter + 360) = 1;
    *H(fighter + F_START_LIFE_FR) = 0x90; *H(fighter + 422) = 0;
    *H(fighter + F_KEYS) = (uint16_t)keys;
    ARG(1) = 0; ARG(3) = 0; c->r[8] = 0; c->r[9] = 1;
}

/* (): both fighters' characters and ISMs at random (the second first), the first in its second colour
   when they match, and the stage at random by the first's character (10 and 31 become 30). */
SFA_FUNC(088BE178, random_fighters_and_stage) {
    gaddr first = fighter_at(0), second = fighter_at(1);
    ARG(0) = second; f_088BE210(c);
    ARG(0) = first; f_088BE210(c);
    int32_t a = S8(second + 338), b = S8(first + 338);
    ARG(1) = (uint32_t)a;
    if (a == b) { *B(first + 376) = 1; ARG(1) = 1; }
    ARG(0) = (uint32_t)b;
    f_0883021C(c);
    *H(BATTLE) = (uint16_t)RESULT;
    int32_t stage = S16(BATTLE);
    if (stage == 10 || stage == 0x1E || stage == 0x1F) *H(BATTLE) = 0x1E;
}

/* ---- mode 2's settings reset ---- */

#define MODE2_SETTINGS 0x0950FF60u
#define MODE2_PADS     0x09525D98u   /* three bytes */
#define PAD_SETTINGS   0x08A058A0u   /* +16 for side 0, +36 for side 1 */

/* (): mode 2's settings reset, and its pad bytes from the first side's (GAME + 53 bit 0) or the
   second's pad settings. */
SFA_FUNC(0884A0B4, record_ff60_reset) {
    gaddr r = MODE2_SETTINGS;
    *B(r + 5) = 1; *B(r + 4) = 1;
    *B(r + 7) = 0; *B(r + 6) = 0; *B(r + 8) = 0; *B(r + 9) = 0;
    *B(r + 48) = 1;
    *B(r + 16) = 0; *B(r + 15) = 0; *B(r + 14) = 0; *B(r + 10) = 0; *B(r + 20) = 0;
    gaddr from = PAD_SETTINGS + ((S8(GAME + 53) & 1) ? 16 : 36);
    for (int i = 0; i < 3; i++) *B(MODE2_PADS + (uint32_t)i) = (uint8_t)S8(from + (uint32_t)i);
}


void f_0882222C(Cpu *c);
void f_088222C4(Cpu *c);
void f_0882235C(Cpu *c);
void f_088224DC(Cpu *c);
void f_088226E0(Cpu *c);

/* The fighters' set-up: 0x0882222C, 0x088222C4, 0x0882235C, the list at 0x092E22E8 = the four fighter
 * records (0x092E3EA0, 0x092E4338, 0x092E47D0, 0x092E4C68), then 0x088226E0 (1) and 0x088224DC (1)
 * (0x20 frame). */
SFA_FUNC(088221B8, set_up_fighter_list) {
    frame_ra_in(c);
    call(c, f_0882222C, 0x088221C8u);
    call(c, f_088222C4, 0x088221D0u);
    call(c, f_0882235C, 0x088221D8u);
    ARG(0) = 0x092E3EA0u;
    ARG(1) = 0x092E0000u;
    *W(0x092E22E8u) = ARG(0);
    ARG(0) = 0x092E22E8u;
    ARG(1) = 0x092E4338u; *W(ARG(0) + 4) = ARG(1);
    ARG(1) = 0x092E47D0u; *W(ARG(0) + 8) = ARG(1);
    ARG(1) = 0x092E4C68u; *W(ARG(0) + 12) = ARG(1);
    ARG(0) = 1; call(c, f_088226E0, 0x08822218u);
    ARG(0) = 1; call(c, f_088224DC, 0x08822220u);
    frame_out(c);
}



/* (side): the two players' +386 + 1 written to the bytes at 0x08B0264C and 0x08B0264D (swapped by bit 0
 * of the byte at 0x08E75945), then the byte at 0x08A13864 for the side's one stored at 0x0950FF6C (side
 * 0) or 0x0950FF6D (leaf). */
SFA_FUNC(0884A158, set_sides_by_386_3864) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    t2 = set_reg(c, R_T2, ARG(0) & 0xFF);
    ARG(0) = 0x08E75910u;
    ARG(0) = (uint32_t)S8(ARG(0) + 53);
    ARG(1) = 0x092E3EA0u;
    t3 = set_reg(c, R_T3, ARG(0) & 1);
    ARG(0) = 0x092E4338u;
    t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(1) + 386));
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    t1 = set_reg(c, R_T1, 0x0950FF60u);
    ARG(0) = 0x08A13864u;
    t0 = set_reg(c, R_T0, t0 + 1);
    ARG(2) += 1;
    ARG(3) = 0x08B00000u;
    ARG(1) = 0x08B00000u;
    if (t3 != 0) {
        *B(ARG(3) + 9804) = (uint8_t)t0;
        *B(ARG(1) + 9805) = (uint8_t)ARG(2);
    } else {
        *B(ARG(3) + 9804) = (uint8_t)ARG(2);
        *B(ARG(1) + 9805) = (uint8_t)t0;
    }
    if (t2 != 0) {
        ARG(1) = *B(ARG(1) + 9805);
        ARG(0) = ARG(1) + ARG(0);
        ARG(0) = *B(ARG(0));
        *B(t1 + 13) = (uint8_t)ARG(0);
    } else {
        ARG(1) = *B(ARG(3) + 9804);
        ARG(0) = ARG(1) + ARG(0);
        ARG(0) = *B(ARG(0));
        *B(t1 + 12) = (uint8_t)ARG(0);
    }
}



void f_0884A158(Cpu *c);

/* (): both sides set (0x0884A158 for side 0 then side 1). */
SFA_FUNC(0884A1EC, set_both_sides) {
    frame_ra_in(c);
    ARG(0) = 0; call(c, f_0884A158, 0x0884A1FCu);
    ARG(0) = 1; call(c, f_0884A158, 0x0884A204u);
    frame_out(c);
}



void f_08821368(Cpu *c);
void f_088BE334(Cpu *c);
void f_088BE36C(Cpu *c);

/* (fighter): a random character (0x088BE334, not the one last picked for its side at 0x09525DEC) and
   its ISM (+386: at random for 4 / 6, -1 for 0x12 / 0x14, else one of eight not the side's last at
   0x09525DEE); +376 / +449 = 2 * (ISM + 1). */
SFA_FUNC(088BE210, random_character_and_ism) {
    gaddr f = ARG(0);
    gaddr s[4] = { get_s(c, 0), get_s(c, 1), get_s(c, 2), get_s(c, 3) };
    int32_t side = S8(f + 337);
    *B(f + 376) = 2;
    c->r[29] -= 0x20;
    set_s(c, 0, f); set_s(c, 3, 0x09525DECu);
    f_088BE334(c);
    gaddr last_ch = 0x09525DECu + (uint32_t)side, last_ism = 0x09525DEEu + (uint32_t)side;
    set_s(c, 2, last_ch); set_s(c, 1, last_ism);
    uint32_t ch = RESULT;
    if ((uint32_t)(int32_t)S8(last_ch) == ch) { f_088BE334(c); ch = RESULT; }
    *B(f + 338) = (uint8_t)ch;
    *B(last_ch) = (uint8_t)ch;
    int32_t k = S8(f + 338);
    if (k == 4 || k == 6) {
        f_08821368(c);
        uint32_t v = RESULT & 1;
        *B(last_ism) = (uint8_t)v;
        *B(f + 386) = (uint8_t)v;
    } else if (k == 0x12 || k == 0x14) {
        *B(last_ism) = 0xFF;
        *B(f + 386) = 0xFF;
    } else {
        f_088BE36C(c);
        uint32_t v = RESULT;
        if ((uint32_t)(int32_t)S8(last_ism) == v) { f_088BE36C(c); v = RESULT; }
        *B(f + 386) = (uint8_t)v;
        *B(last_ism) = (uint8_t)v;
    }
    uint32_t mark = ((uint32_t)(S8(f + 386) + 1)) << 1;
    *B(f + 376) = (uint8_t)mark;
    *B(f + 449) = (uint8_t)mark;
    c->r[29] += 0x20;
    set_s(c, 0, s[0]); set_s(c, 1, s[1]); set_s(c, 2, s[2]); set_s(c, 3, s[3]);
}



/* (): the timed list at 0x08B0284C: once GAME +14 reaches the time of entry +6 in its table, +0 takes
   the entry's value, +2 - +5 are cleared and +6 moves on. */
static void timed_list(gaddr table) {
    gaddr l = 0x08B0284Cu;
    uint16_t n = *H(l + 6);
    gaddr e = table + (uint32_t)(int16_t)n * 8;
    if (S16(GAME + 14) < S16(e)) return;
    *H(l) = (uint16_t)S16(e + 4);
    *B(l + 2) = 0; *B(l + 3) = 0; *B(l + 4) = 0; *B(l + 5) = 0;
    *H(l + 6) = (uint16_t)(n + 1);
}

SFA_FUNC(088B3040, timed_list_6EFC) { (void)c; timed_list(0x08A36EFCu); }

SFA_FUNC(088B30A8, timed_list_6F0C) { (void)c; timed_list(0x08A36F0Cu); }



/* (?): the CPU's search for BATTLE + 22 in 0x08A13867 (it is always there), then 0x0950FF7C and
   GAME + 48 = 2. */
SFA_FUNC(0884A210, mark_2_after_search) {
    uint32_t want = (uint32_t)(int32_t)S8(BATTLE + 22);
    for (uint32_t i = 0; want != *B(0x08A13867u + i); i++) { }
    *B(0x0950FF60u + 28) = 2;
    *B(GAME + 48) = 2;
}

