/* Questions about what a fighter's player is pressing.
 *
 * 0x08864DFC turns each fighter's pad into game bits once a frame (docs/PSP_PROGRAM_MAP.md), all of
 * them in fighter + 752; 0x08859650 (state.c) then works out which came on this frame (+ 760) and which
 * went off (+ 762). The fight's routines read them through these.
 */
#include "../decomp.h"

#define F_HELD       752     /* u16: 1 right, 2 left, 4 down, 8 up; 0x3F0 the six attack buttons */
#define F_PRESSED    760     /* u16: the bits of + 752 that came on this frame; 0x4000 SELECT */

#define DIR_SIDEWAYS 0x3
#define DIR_DOWN     0x4
#define DIR_VERTICAL 0xC
#define BTN_ATTACKS  0x3F0
#define BTN_SELECT   0x4000

#include "../guest_mem.h"

/* Left or right, but only while neither up nor down is held. */
SFA_FUNC(08861D5C, fighter_sideways_only) {
    uint16_t d = *H(ARG(0) + F_HELD);
    RETURN((d & DIR_VERTICAL) == 0 ? d & DIR_SIDEWAYS : 0);
}

SFA_FUNC(088622C0, fighter_holds_sideways) { RETURN(*H(ARG(0) + F_HELD) & DIR_SIDEWAYS); }

SFA_FUNC(088623BC, fighter_holds_down) { RETURN(*H(ARG(0) + F_HELD) & DIR_DOWN); }

/* The attack buttons pressed this frame. */
SFA_FUNC(088639C0, fighter_pressed_attacks) { RETURN(*H(ARG(0) + F_PRESSED) & BTN_ATTACKS); }

SFA_FUNC(0886A2D8, fighter_pressed_select) { RETURN((*H(ARG(0) + F_PRESSED) & BTN_SELECT) != 0); }

/* ---- whether an input counts for a fighter ---- */

#define GAME_B         0x08E75910u
#define G_SIDES_B      53
#define G_MODE_B       114
#define MODE2_SIDES    0x0950FF65u   /* 5: the setting applies to the sides in GAME + 53, else the others */
#define MODE2_GUARDS   0x0950FF71u   /* three bits a side */
#define F_SIDE_B       337
#define F_CPU_B        373
#define F_AIR_B        73
#define F_CROUCH_B     696
#define F_STATUS_B     792           /* 0x00800020: guards by itself */

/* (fighter, kind, buttons): whether an input counts: never for kinds 4 and 7 - 14. In mode 2, a person
   on a side the setting names guards by the side's three bits against the buttons not held (standing
   or crouching by them; in the air only without button 4). Otherwise with no buttons it counts; a
   fighter that guards by itself crouches by button 1 (on the ground) or is held off by button 4 (in
   the air); then the kind's button (5: 1, 6: 2, others 1 << (kind - 1)) held gives that, else one more. */
SFA_FUNC(088758E8, input_counts) {
    gaddr fighter = ARG(0);
    uint32_t kind = ARG(1) & 0xFF, buttons = ARG(2) & 0xFF;
    ARG(2) = kind; ARG(1) = buttons;
    if (kind == 4 || (kind >= 7 && kind <= 14)) { RETURN(0); return; }
    if (S8(GAME_B + G_MODE_B) == 2) {
        int side = S8(fighter + F_SIDE_B);
        int marked = (S8(GAME_B + G_SIDES_B) & (1 << (side & 31))) != 0;
        int named = *B(MODE2_SIDES) == 5 ? marked : !marked;
        if (named && S8(fighter + F_CPU_B) == 0) {
            uint32_t guards = ((uint32_t)*B(MODE2_GUARDS) >> ((uint32_t)(side << 2) & 31)) & 7;
            if (((~buttons) & 7 & guards) == 0) { RETURN(0); return; }
            if (S8(fighter + F_AIR_B) != 0) { RETURN((buttons & 4) ? 0 : 1); return; }
            if (guards != 7) *B(fighter + F_CROUCH_B) = (guards & 1) ? 0 : 1;
            else if (S8(fighter + F_CROUCH_B) != 1) *B(fighter + F_CROUCH_B) = (buttons & 1) ? 1 : 0;
            else *B(fighter + F_CROUCH_B) = (buttons & 2) ? 0 : 1;
            RETURN(1);
            return;
        }
    }
    if (buttons == 0) { RETURN(1); return; }
    uint32_t counts = 0;
    if (*W(fighter + F_STATUS_B) & 0x00800020u) {
        if (S8(fighter + F_AIR_B) == 0) { counts = 1; *B(fighter + F_CROUCH_B) = (buttons & 1) ? 1 : 0; }
        else if ((buttons & 4) == 0) counts = 1;
    }
    uint32_t bit = kind == 5 ? 1 : kind == 6 ? 2 : 1u << ((kind - 1) & 31);
    RETURN((buttons & bit) ? counts : counts + 1);
}

/* ---- three presses reset ---- */

void f_08869AC8(Cpu *c);   /* (fighter, record, a2): the three presses */

/* (fighter, record): the record counted, its three presses (+2 / +4 / +6) set with their counts (+3 /
   +5 / +7) cleared, then the presses (a2 as the caller left it). */
SFA_FUNC(08869A88, press_three_reset) {
    gaddr record = ARG(1);
    uint32_t n = (uint32_t)*B(record) + 1;
    *B(record) = (uint8_t)n;
    for (int i = 2; i <= 6; i += 2) { *B(record + i) = 1; *B(record + i + 1) = 0; }
    ARG(3) = n; c->r[8] = 1;
    f_08869AC8(c);
}

/* ---- a team's input, and three press counters ---- */

#include "../select/slot_tables.h"

#define BATTLE_B       0x092E1228u
#define B_LAYOUT_B     56            /* s16 */
#define F_INPUT        248

void f_08869B70(Cpu *c);   /* (fighter, counter, mask, wait, need): one press counter */

/* (fighter, input): the input set for the line-up: one against one itself; layouts 1 - 2 itself and,
   on the second side, fighters 3 and 2; layout 3, unless it has one already, itself and (on the first
   side) fighters 1 and 0. */
SFA_FUNC(088728B0, fighter_team_input) {
    gaddr fighter = ARG(0);
    uint8_t input = (uint8_t)ARG(1);
    int32_t layout = S16(BATTLE_B + B_LAYOUT_B);
    if (layout == 0) { *B(fighter + F_INPUT) = input; return; }
    if (layout == 1 || layout == 2) {
        int32_t side = S8(fighter + F_SIDE_B);
        *B(fighter + F_INPUT) = input;
        if (side & 2) { *B(fighter_at(3) + F_INPUT) = input; *B(fighter_at(2) + F_INPUT) = input; }
    } else if (layout == 3) {
        if (S8(fighter + F_INPUT) != 0) return;
        int32_t side = S8(fighter + F_SIDE_B);
        *B(fighter + F_INPUT) = input;
        if ((side & 2) == 0) { *B(fighter_at(1) + F_INPUT) = input; *B(fighter_at(0) + F_INPUT) = input; }
    }
}

/* One press counter by the table's mask and the (wait, need) pair at `at`. */
static uint32_t press_counter(Cpu *c, gaddr fighter, gaddr counter, gaddr table, uint32_t at) {
    ARG(0) = fighter; ARG(1) = counter; ARG(2) = *H(table); ARG(3) = *H(table + at); c->r[8] = *H(table + at + 2);
    f_08869B70(c);
    return c->r[2];
}

/* (fighter, counters, table): three press counters: 1 when any reaches its need, the last first. */
SFA_FUNC(08869AC8, fighter_press_three) {
    gaddr fighter = ARG(0), counters = ARG(1), table = ARG(2);
    uint32_t any = press_counter(c, fighter, counters + 6, table, 10) != 0
                   || press_counter(c, fighter, counters + 4, table, 6) != 0
                   || press_counter(c, fighter, counters + 2, table, 2) != 0;
    RETURN(any);
}

/* ---- a fighter's pad byte for its team ---- */

#define HIT_RECORD_B   0x09358410u   /* +72: the pad byte's 0x20 */
#define B_68_B         68
#define PAD_BYTE_68    0x08A21F4Eu   /* by the pad byte's low four bits */
#define F_LIFE_B       112           /* s16: 0x90 standing full */
#define FULL_LIFE      0x90

/* Whether `fighter` (or its team, with partners) still has full life. */
static int team_full(gaddr fighter, int32_t layout) {
    int second = (S8(fighter + F_SIDE_B) & 2) != 0;
    if (layout == 0 || (layout == 1 || layout == 2 ? !second : second)) return S16(fighter + F_LIFE_B) == FULL_LIFE;
    if (layout == 1 || layout == 2) return S16(fighter_at(2) + F_LIFE_B) == FULL_LIFE && S16(fighter_at(3) + F_LIFE_B) == FULL_LIFE;
    if (layout == 3) return S16(fighter_at(0) + F_LIFE_B) == FULL_LIFE && S16(fighter_at(1) + F_LIFE_B) == FULL_LIFE;
    return 0;
}

/* (object, fighter, record): the fighter's pad byte for its team: the record's +22 (8 with the object's
   +80; 7 becomes its strength + 10, or 9 for an ISM with bit 7, which also caps it at 9), 0x20 with
   the hit record's +72, 0x40 while its team has full life; BATTLE + 68 by its low four bits. */
SFA_FUNC(088726EC, fighter_pad_byte) {
    gaddr o = ARG(0), fighter = ARG(1), record = ARG(2);
    uint32_t pad;
    if (S8(o + 80) != 0) pad = 8;
    else {
        pad = *B(record + 22);
        if (S8(fighter + 386) & 0x80) { if (pad == 7 || (int32_t)pad >= 9) pad = 9; }
        else if (pad == 7) pad = (uint32_t)(S8(o + 194) + 10) & 0xFF;
    }
    if (*B(HIT_RECORD_B + 72) != 0) pad = (pad | 0x20) & 0xFF;
    int32_t layout = S16(BATTLE_B + B_LAYOUT_B);
    if (layout >= 0 && layout <= 3 && team_full(fighter, layout)) pad = (pad | 0x40) & 0xFF;
    ARG(0) = fighter; ARG(1) = pad; f_088728B0(c);
    *B(BATTLE_B + B_68_B) = (uint8_t)(*B(PAD_BYTE_68 + (pad & 0xF)) >> 1);
}

/* ---- a fighter's input recorded for its team ---- */

void f_088636D8(Cpu *c);   /* (fighter): its input recorded */

static void record_input(Cpu *c, gaddr fighter) { ARG(0) = fighter; f_088636D8(c); }

/* (fighter): its input recorded for itself, or with partners for its team: layouts 1 - 2 fighters 2
   and 3 on the second side, layout 3 fighters 0 and 1 on the first. */
SFA_FUNC(08863600, fighter_record_team_input) {
    gaddr fighter = ARG(0);
    int32_t layout = S16(BATTLE_B + B_LAYOUT_B);
    int second = (S8(fighter + F_SIDE_B) & 2) != 0;
    if (layout == 0) record_input(c, fighter);
    else if (layout == 1 || layout == 2) {
        if (second) { record_input(c, fighter_at(2)); record_input(c, fighter_at(3)); }
        else record_input(c, fighter);
    } else if (layout == 3) {
        if (second) record_input(c, fighter);
        else { record_input(c, fighter_at(0)); record_input(c, fighter_at(1)); }
    }
}

/* (object): outside a network battle, 1 when a pad its +53 names (bits 0 - 2) pressed one of the buttons
   0x83F0; else 0. */
void f_088D5E44(Cpu *c);   /* (): a network battle */
SFA_FUNC(0882B9BC, named_pad_pressed) {
    gaddr o = ARG(0);
    f_088D5E44(c);
    if (c->r[2] != 0) { RETURN(0); return; }
    uint32_t pads = (uint32_t)(int32_t)S8(o + 53), pressed = 0;
    for (uint32_t i = 0; i < 3; i++)
        if ((pads & (1u << i)) && (*W(pad_at(i) + 12) & 0x83F0)) pressed = 1;
    RETURN(pressed);
}

/* (fighter): 1 with bit 14 pressed (+760), or with bit 4 held (+752) and bit 15 pressed or released
   (+760 / +762); else 0. */
SFA_FUNC(088688EC, fighter_pressed_4000_or_8000) {
    gaddr f = ARG(0);
    uint32_t pressed = *H(f + 760);
    if (pressed & 0x4000) { RETURN(1); return; }
    RETURN(0);
    if ((*H(f + 752) & 0x10) == 0) return;
    if ((pressed | *H(f + 762)) & 0x8000) RETURN(1);
}


void f_088728B0(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): v0 = whether two or more of the three buttons a, b, d are held (or pressed) in +760 | +762. */
static void two_of_three(Cpu *c, uint32_t a, uint32_t b, uint32_t d) {
    c->r[6] = *H(ARG(0) + 760);
    ARG(0) = *H(ARG(0) + 762);
    c->r[5] = 0;
    ARG(0) = (c->r[6] | ARG(0)) & 0xFFFF;
    c->r[6] = ARG(0) & a;
    if (c->r[6] != 0) c->r[5] = 1;
    c->r[6] = ARG(0) & b;
    if (c->r[6] != 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    ARG(0) &= d;
    if (ARG(0) != 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    c->r[2] = ((int32_t)c->r[5] < 2) ^ 1;
}

SFA_FUNC(08869BE0, two_of_punches) { two_of_three(c, 0x10, 0x20, 0x40); }

SFA_FUNC(08869C34, two_of_kicks) { two_of_three(c, 0x80, 0x100, 0x200); }

/* The end of a routine with the fighter in s0 and its buttons in s1 (s0, s1 kept, 0x20 frame): the
 * buttons get 0x40 when the rec (a1) is at 0x90 (+112); 0x088728B0 (rec, buttons); then the fighter's
 * +68 = half the byte for the low four buttons in the table at 0x08A21F4E. */
SFA_FUNC(088727B0, tail_buttons_28b0_68) {
    ARG(0) = (uint32_t)S16(c->r[5] + 112);
    c->r[6] = 0x90;
    int at90 = ARG(0) == 0x90;
    ARG(0) = c->r[5];
    if (at90) { c->r[17] = (c->r[17] | 0x40) & 0xFF; ARG(0) = c->r[5]; }
    c->r[5] = c->r[17];
    f_088728B0(c);
    c->r[5] = 0x08A21F4Eu;
    ARG(0) = *B((c->r[17] & 0xF) + c->r[5]);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
    *B(c->r[16] + 68) = (uint8_t)ARG(0);
    tail_s0_s1(c);
}



void f_0882B8EC(Cpu *c);
void f_0882BB68(Cpu *c);
void f_088D5E44(Cpu *c);

static void tail_s0_s1_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (rec, x): v0 = 0x0882BB68 (rec, x) when 0x088D5E44 says so or the rec's +57 is 3, else 0x0882B8EC
 * (rec, x) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0882BA8C, by_5e44_or_57_bb68_or_b8ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0); f_088D5E44(c);
    int yes = c->r[2] != 0;
    c->r[6] = 0x83F0;
    if (yes) {
        ARG(0) = c->r[17]; c->r[5] = c->r[16]; f_0882BB68(c);
        tail_s0_s1_tails456(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 57);
    c->r[5] = 3;
    int three = ARG(0) == 3;
    c->r[6] = 0x83F0;
    if (three) { ARG(0) = c->r[17]; c->r[5] = c->r[16]; f_0882BB68(c); }
    else { ARG(0) = c->r[17]; c->r[5] = c->r[16]; f_0882B8EC(c); }
    c->r[17] = c->r[2];
    c->r[2] = c->r[17];
    tail_s0_s1_tails456(c);
}



void f_088728B0(Cpu *c);

/* (tail, s0 the panel, s1 the flags, a0 the count, a1 the fighter): with fewer than 4 the flags get bit
 * 6 when the fighter (by bit 1 of its +337: itself, or both other-side slots 0x092E47D0 / 0x092E4C68 for
 * 3 or fewer, both own-side slots 0x092E3EA0 / 0x092E4338 at 3) is at +112 = 0x90; then 0x088728B0
 * (fighter, flags), the panel's +68 half the flags' byte at 0x08A21F4E, and the caller's s0, s1 and ra
 * back and its 0x20 frame gone. */
SFA_FUNC(08872794, flags_by_slots_90_tail) {
    uint32_t n = ARG(0), p = c->r[5];
    c->r[6] = (int32_t)n < 3;
    ARG(0) = (int32_t)n < 4;
    int mark = 0;
    if (c->r[6] != 0 || ARG(0) != 0) {
        int three = c->r[6] == 0;
        c->r[6] = (uint32_t)S8(p + 337) & 2;
        ARG(0) = 0x90;
        int bit = c->r[6] != 0;
        if (bit != three) {
            uint32_t a = three ? 0x092E3EA0u : 0x092E47D0u, b = three ? 0x092E4338u : 0x092E4C68u;
            c->r[6] = (uint32_t)S16(a + 112);
            int ok = c->r[6] == ARG(0);
            c->r[6] = 0x092E0000u;
            if (ok) {
                c->r[6] = (uint32_t)S16(b + 112);
                mark = c->r[6] == ARG(0);
            }
        } else {
            c->r[6] = (uint32_t)S16(p + 112);
            mark = c->r[6] == ARG(0);
        }
    }
    if (mark) c->r[17] = (c->r[17] | 0x40) & 0xFF;
    ARG(0) = p;
    c->r[5] = c->r[17]; f_088728B0(c);
    c->r[5] = 0x08A21F4Eu;
    ARG(0) = *B((c->r[17] & 0xF) + c->r[5]);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
    *B(c->r[16] + 68) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);

/* (-, object, player, out): a 5-byte score record: +1 a roll & 31 of the object's (+20) 32-byte row of
 * 0x08A0EF60, +0 that plus the 0x08A0F020 bonus for its 0x08A0F124 row + +9, +5 3 (or the player's
 * +248 without +13), +1 then from 0x08A0F13F by +5 & 15, +2 from 0x08A0F14F by the player's +357 (up to
 * 15), and the sum of +0..+2 into +3 (high) and +4 (low) (s0..s3 and ra kept at +0, 0x20 frame). */
SFA_FUNC(0882BD74, score_record) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 8) = c->r[18];
    c->r[18] = c->r[5];
    ARG(0) = (uint32_t)S16(c->r[18] + 20) + 0x08A0EF44u;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[17];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[16] = c->r[7];
    c->r[17] = c->r[6];
    *W(c->r[29] + 12) = c->r[19];
    *W(c->r[29] + 16) = c->r[31];
    c->r[19] = ARG(0) << 5;
    f_08821368(c);
    *B(c->r[16] + 1) = (uint8_t)S8(c->r[19] + (c->r[2] & 0x1F) + 0x08A0EF60u);
    ARG(0) = *B((uint32_t)S16(c->r[18] + 20) + 0x08A0F124u) + (uint32_t)S8(c->r[18] + 9);
    c->r[6] = *B(c->r[16] + 1);
    c->r[5] = c->r[6] + (uint32_t)S8(ARG(0) + 0x08A0F020u);
    *B(c->r[16]) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[18] + 13);
    ARG(0) = c->r[5] != 0 ? 3 : ((uint32_t)S8(c->r[17] + 248) & 0xFF);
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = (uint8_t)S8((*B(c->r[16] + 5) & 0xF) + 0x08A0F13Fu);
    c->r[17] = (uint32_t)S8(c->r[17] + 357);
    if (!((int32_t)c->r[17] < 15)) c->r[17] = 0xF;
    *B(c->r[16] + 2) = (uint8_t)S8(c->r[17] + 0x08A0F14Fu);
    ARG(0) = *B(c->r[16]) + *B(c->r[16] + 1) + *B(c->r[16] + 2);
    c->r[6] = *B(c->r[16] + 2);
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 8);
    ARG(0) &= 0xFF;
    *B(c->r[16] + 3) = (uint8_t)c->r[5];
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0886A2F4(Cpu *c);
void f_0886A9FC(Cpu *c);

/* (fighter, throw n): a throw whatever the opponent's state: the opponent picked (mode 0), unless its
   +296 entry's +5 is set or it is held (+573), thrown by 0x0886A9FC; else 0. */
SFA_FUNC(0886A66C, throw_any_state) {
    gaddr o = ARG(0); uint32_t n = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = s1;
    c->r[16] = n; c->r[17] = o;
    *W(c->r[29] + 24) = ra;
    ARG(0) = o; ARG(1) = 0; f_0886A2F4(c);
    gaddr p = *W(o + 92);
    if (*B(*W(p + 296) + 5) != 0 || S8(p + 573) != 0) c->r[2] = 0;
    else { ARG(0) = o; ARG(1) = p; ARG(2) = n; f_0886A9FC(c); }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}



void f_0882BB68(Cpu *c);
void f_088D5E44(Cpu *c);
void f_0882BB68(Cpu *c);

/* (game, a1): 0 while 0x088D5E44 says so, else whether a pad pressed one of mask. */
static void pressed_mask(Cpu *c, uint32_t mask, uint32_t b1, uint32_t b2) {
    gaddr g = ARG(0); uint32_t a1 = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 16) = s0; *W(sp + 20) = s1;
    c->r[16] = a1; c->r[17] = g;
    *W(sp + 24) = s2; *W(sp + 28) = ra;
    c->r[18] = 0;
    c->r[31] = b1; f_088D5E44(c);
    ARG(2) = mask;
    if (c->r[2] == 0) {
        ARG(0) = g; ARG(1) = a1; c->r[31] = b2; f_0882BB68(c);
        c->r[18] = c->r[2];
    }
    c->r[2] = c->r[18];
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; c->r[29] += 0x20;
}

/* (game, a1, fighter): 1 when the fighter's player (+337) is in the game's set (+57) and its pad (by +775
   from 0x08A0EF10) has pressed one of 0x83F0. */
SFA_FUNC(0882BCB0, slot_pressed) {
    gaddr g = ARG(0), f = ARG(2);
    int32_t k = S8(f + 337);
    c->r[2] = 0;
    if ((S8(g + 57) & (1 << (k & 31))) == 0) return;
    int32_t i = S8(f + 775);
    if (i < 0) return;
    gaddr pad = *W(0x08A0EF10u + ((uint32_t)i << 2));
    if (*W(pad + 12) & 0x83F0) c->r[2] = 1;
}

/* (game, a1, mask): 1 when a pad pressed one of `mask`: both pads (0x08E75BA0 +12 / +56) when 0x088D5E44
   says so and +146 is set, else the pads the game's +57 bits 0 / 1 name. (Mode 0xD has a branch for mode
   0x13 that can never be taken: it would ask 0x0882BCB0 for the four slots at 0x092E3EA0.) A 0x30 frame
   keeping s0..s3. */
SFA_FUNC(0882BB68, pads_pressed) {
    gaddr g = ARG(0); uint32_t a1 = ARG(1), mask = ARG(2) & 0xFFFF;
    uint32_t sv[4] = { c->r[16], c->r[17], c->r[18], c->r[19] };
    uint32_t ra = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 24) = sv[2]; *W(sp + 20) = sv[1]; *W(sp + 16) = sv[0]; *W(sp + 28) = sv[3]; *W(sp + 32) = ra;
    c->r[18] = g; c->r[17] = mask; c->r[16] = 0; c->r[19] = a1;
    int32_t m = S8(g + 114);
    ARG(0) = (uint32_t)m;
    if (m == 0xD) { ARG(1) = 0x13; ARG(2) = 0x092E0000u; } else ARG(2) = 0xD;
    f_088D5E44(c);
    const gaddr pads = 0x08E75BA0u;
    uint32_t hit = 0;
    if (c->r[2] != 0 && S8(g + 146) != 0) {
        if (*W(pads + 12) & mask) hit = 1;
        if (*W(pads + 56) & mask) hit = 1;
    } else {
        int32_t fl = S8(g + 57);
        c->r[18] = (uint32_t)fl;
        if ((fl & 1) && (*W(pads + 12) & mask)) hit = 1;
        if ((fl & 2) && (*W(pads + 56) & mask)) hit = 1;
    }
    c->r[2] = hit;
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[18] = sv[2]; c->r[19] = sv[3];
    c->r[31] = ra; c->r[29] += 0x30;
}

SFA_FUNC(0882BB10, menu_pressed_b) { pressed_mask(c, 0x83F0, 0x0882BB34u, 0x0882BB48u); }



void f_0886A2F4(Cpu *c);
void f_0886A3FC(Cpu *c);
void f_0886A540(Cpu *c);
void f_0886A9FC(Cpu *c);
void f_0886AAE8(Cpu *c);
void f_08873BF0(Cpu *c);
void f_0886A2F4(Cpu *c); void f_0886A3FC(Cpu *c); void f_0886A540(Cpu *c);

/* (fighter, a, b, mode): +92 = a or b: one with no vitality left (+112 below zero) loses; mode 0 takes the
   one on the ground (+73 clear) when the other is in the air, mode 1 the one in the air; otherwise the
   nearer of the two in front (by +18 against the facing +697), else the other. */
SFA_FUNC(0886A3FC, pick_opponent) {
    gaddr o = ARG(0), a = ARG(1), b = ARG(2); uint32_t mode = ARG(3);
    int32_t ha = S16(a + 112);
    if (ha < 0) { *W(o + 92) = b; return; }
    if (S16(b + 112) < 0) { *W(o + 92) = a; return; }
    if (mode == 0) {
        if (S8(a + 73) != 0) { *W(o + 92) = b; return; }
        if (S8(b + 73) != 0) { *W(o + 92) = a; return; }
    } else if (mode == 1) {
        if (S8(a + 73) == 0) { *W(o + 92) = b; return; }
        if (S8(b + 73) == 0) { *W(o + 92) = a; return; }
    }
    int32_t x = S16(o + 18);
    int32_t da = (int16_t)(x - S16(a + 18)), db = (int16_t)(x - S16(b + 18));
    if (S8(o + 697) == 0) {
        if (da < 0) *W(o + 92) = b;
        else if (db < 0) *W(o + 92) = a;
        else *W(o + 92) = da < db ? a : b;
    } else {
        if (da > 0) *W(o + 92) = b;
        else if (db > 0) *W(o + 92) = a;
        else *W(o + 92) = db < da ? a : b;
    }
}

/* (fighter, mode): outside round modes 0xF, 0x13, 7 with 0x092E1277 at 5 and 0x10 with 0x092E12C7 at 3,
   by the team size (0x092E1260): with 1 or 2 the fighters without +337 bit 1 pick from 0x092E47D0 /
   0x092E4C68, with 3 those with it from 0x092E3EA0 / 0x092E4338. */
SFA_FUNC(0886A2F4, pick_opponent_team) {
    gaddr o = ARG(0); uint32_t mode = ARG(1);
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = ra;
    int32_t m = S8(0x08E75910u + 114);
    const gaddr g = 0x092E1228u;
    int skip = m == 0xF || (m == 7 && S8(g + 79) == 5) || m == 0x13 || (m == 0x10 && S8(g + 159) == 3);
    if (!skip) {
        int32_t n = S16(g + 56);
        int bit = (S8(o + 337) & 2) != 0;
        if (n > 0 && n < 3 && !bit) {
            ARG(0) = o; ARG(1) = 0x092E47D0u; ARG(2) = 0x092E4C68u; ARG(3) = mode;
            f_0886A3FC(c);
        } else if (n == 3 && bit) {
            ARG(0) = o; ARG(1) = 0x092E3EA0u; ARG(2) = 0x092E4338u; ARG(3) = mode;
            f_0886A3FC(c);
        }
    }
    c->r[31] = ra; c->r[29] += 0x20;
}

/* (fighter, throw n): an air throw: in the air (+80), with +251 or the game not paused (0x092E1236), the
   opponent picked (mode 2) still standing and not held (+573), its box (+256) open and it in the air but
   neither held (+135) nor with box +3 clear; then 0x08873BF0 on the throw's entry (+224 + 32 n) and the
   box's (+220 + 8 x box +3) decides and 0x0886AAE8 throws. 1 when it does. */
SFA_FUNC(0886A540, air_throw) {
    gaddr o = ARG(0); uint32_t n = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 20) = s1; c->r[17] = o;
    *W(sp + 16) = s0; *W(sp + 24) = s2; *W(sp + 28) = ra;
    c->r[16] = n;
    uint32_t ok = 0;
    if (S8(o + 80) == 0) goto out;
    if (S8(o + 251) == 0 && S8(0x092E1228u + 14) != 0) goto out;
    ARG(0) = o; ARG(1) = 2; f_0886A2F4(c);
    {
        gaddr p = *W(o + 92);
        c->r[18] = p;
        if (S16(p + 112) < 0 || S8(p + 573) != 0) goto out;
        gaddr q = *W(p + 256);
        if (*B(q) == 0 && *B(q + 1) == 0 && *B(q + 2) == 0) goto out;
        uint32_t k = *B(q + 3);
        if ((S8(p + 73) | S8(p + 135)) != 0 || k == 0) goto out;
        gaddr e = *W(o + 224) + (n << 5);
        c->r[16] = e;
        ARG(0) = o; ARG(1) = p; ARG(2) = e; ARG(3) = *W(p + 220) + (k << 3);
        f_08873BF0(c);
        if (c->r[2] == 0) goto out;
        ARG(0) = o; ARG(1) = p; ARG(2) = e; f_0886AAE8(c);
        ok = 1;
    }
out:
    c->r[2] = ok;
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; c->r[29] += 0x20;
}

/* (fighter, throw n): a throw: in the air only from a special state (1 / 0 / 7) as an air throw; on the
   ground the opponent picked (mode 0), not thrown (+543) or held (+573), in state 1 with +5 0 or 2, or held
   by +816, or state 1 / 1 in step 6, is thrown by 0x0886A9FC (its result); else 0. */
SFA_FUNC(0886A6D4, throw_check) {
    gaddr o = ARG(0); uint32_t n = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 20) = s1; c->r[17] = o;
    *W(sp + 16) = s0; *W(sp + 24) = ra;
    c->r[16] = n;
    if (S8(o + 80) != 0) {
        if (*B(o + 4) == 1 && *B(o + 5) == 0 && *B(o + 6) == 7) { ARG(0) = o; ARG(1) = n; f_0886A540(c); }
        else c->r[2] = 0;
        goto out;
    }
    ARG(0) = o; ARG(1) = 0; f_0886A2F4(c);
    {
        gaddr p = *W(o + 92);
        if ((S8(p + 543) | S8(p + 573)) != 0) { c->r[2] = 0; goto out; }
        uint32_t a4 = *B(p + 4), a5 = *B(p + 5);
        uint32_t back;
        if (a4 == 1 && a5 == 2) back = 0x0886A840u;
        else if (a4 == 1 && a5 == 0) back = 0x0886A81Cu;
        else if (*W(p + 816) != 0) back = 0x0886A7FCu;
        else if (a4 != 1 || a5 != 1) { c->r[2] = 0; goto out; }
        else if (*B(p + 116) == 6) back = 0x0886A87Cu;
        else { c->r[2] = 0; goto out; }
        ARG(0) = o; ARG(1) = p; ARG(2) = n; c->r[31] = back; f_0886A9FC(c);
    }
out:
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}


/* (fighter, other): a level 1 - 2: 1 for +47 = 3; with +137, 2 from the other's +9 = 70; without,
   from 0x08A0EF1C by the other's +9 over 60. */
SFA_FUNC(0882BD04, fighter_level_by_9) {
    gaddr f = ARG(0), g = ARG(1);
    int32_t a = S8(f + 137), b = S8(f + 47);
    if (b == 3) { RETURN(1); return; }
    int32_t v = S8(g + 9);
    if (a != 0) { RETURN(v < 70 ? 1 : 2); return; }
    v -= 60;
    RETURN(v <= 0 ? 1 : (uint32_t)(int32_t)S8(0x08A0EF1Cu + (uint32_t)v));
}

/* (fighter): the input (+248) recorded at +378 + (+374) - 1; 0x40 counts +436 and the direction kind
   (0x08A195B0) counts its own +433 slot, both up to 99. */
SFA_FUNC(088636D8, fighter_record_input) {
    gaddr f = ARG(0);
    int32_t i = S8(f + 374), v = S8(f + 248);
    *B(f + 0x17A + (uint32_t)(i - 1)) = (uint8_t)v;
    if (v & 0x40) {
        int32_t n = S8(f + 436);
        if (n < 99) *B(f + 436) = (uint8_t)(n + 1);
    }
    int32_t t = S8(0x08A195B0u + (uint32_t)(v & 0xF));
    if (t < 0) return;
    gaddr q = f + (uint32_t)t;
    int32_t n = S8(q + 433);
    if (n < 99) *B(q + 433) = (uint8_t)(n + 1);
}

/* (fighter, counter, mask, wait, need): a press in the mask (+760 bits 0x3F0) counts the counter's +1
   and reloads its wait; reaching `need` gives 1. Without a press the wait runs down and clears the count. */
SFA_FUNC(08869B70, fighter_press_count) {
    gaddr f = ARG(0), p = ARG(1);
    uint32_t mask = ARG(2) & 0xFFFF, wait = ARG(3) & 0xFFFF, need = c->r[8] & 0xFFFF;
    c->r[4] = need; c->r[6] = wait;
    if ((*H(f + 760) & 0x3F0 & mask) != 0) {
        *B(p) = (uint8_t)wait;
        *B(p + 1) = (uint8_t)(*B(p + 1) + 1);
        if ((int32_t)*B(p + 1) >= (int32_t)need) { *B(p + 1) = (uint8_t)need; RETURN(1); return; }
    } else {
        uint8_t n = (uint8_t)(*B(p) - 1);
        *B(p) = n;
        if (n == 0) { *B(p) = (uint8_t)wait; *B(p + 1) = 0; }
    }
    RETURN(0);
}



/* (fighter): its opponent's (+92) +543 = 5. */
SFA_FUNC(0886A530, opponent_543_5) { *B(*W(ARG(0) + 92) + 543) = 5; }

