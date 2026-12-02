/* Some characters' own set-ups: their routine table copied in, their lists unpacked, and the shadow or
 * companion objects they bring with them.
 *
 * A fighter here: +12 / +13 / +14 how it is drawn, +40 / +44 its companions, +86 its draw setting (the
 * side), +164 drawn, +337 its side, +338 its character, +416 its routine table (39 words: +176 a
 * character's own, +192 / +196 the lists' offsets and data), +600 a partner of character 0x1E, +828
 * the character's own record.
 */
#include "../decomp.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

#define GAME           0x08E75910u
#define G_MODE         114
#define BATTLE         0x092E1228u
#define B_LAYOUT       56            /* s16 */
#define B_KIND         79
#define B_159          159

#define F_DRAW         12
#define F_FACING       11
#define F_COMPANION    40
#define F_COMPANION_2  44
#define F_SIDE_SETTING 86            /* s16 */
#define F_DRAWN        164
#define F_171          171
#define F_SIDE         337
#define F_CHARACTER    338
#define F_IS_CPU       373
#define F_ISM          386
#define F_ROUTINES     416
#define F_PARTNER_1E   600
#define F_OWN_RECORD   828
#define ROUTINE_WORDS  0x27
#define R_OWN          176

#define NET_OPPONENT_CH (0x09517A78u + 946)   /* s16 */

void f_08822F54(Cpu *c);   /* (kind, type): an object made (list 0x2A) */
void f_0886EB48(Cpu *c);   /* fighter_unpack_lists */
void f_08988FAC(Cpu *c);   /* fighter_unpack_lists_fixed */
void f_088D5E44(Cpu *c);   /* (): a network battle */
void f_0886E638(Cpu *c);   /* unpack_offsets */

/* +171 cleared, drawn plainly, and the routine table copied from `from`. */
static void routines_from(gaddr fighter, gaddr from) {
    *B(fighter + F_171) = 0;
    gaddr to = *W(fighter + F_ROUTINES);
    *B(fighter + F_DRAW) = 0xFF;
    for (uint32_t i = 0; i < ROUTINE_WORDS; i++) *W(to + i * 4) = *W(from + i * 4);
}
static void lists_by(Cpu *c, gaddr fighter, uint32_t kind, gaddr numbers) {
    ARG(3) = 0; ARG(0) = fighter; ARG(1) = kind; ARG(2) = numbers;
    f_0886EB48(c);
}
static gaddr companion_made(Cpu *c, uint32_t kind) { ARG(0) = kind; ARG(1) = 0; f_08822F54(c); return c->r[2]; }
static void side_setting(gaddr fighter) {
    *H(fighter + F_SIDE_SETTING) = (uint16_t)(int32_t)S8(fighter + F_SIDE);
    *W(fighter + F_DRAWN) = 1;
}

/* (fighter): its routines and lists, +828 = 0, its shadow (kind 0), its side setting. */
SFA_FUNC(088ED71C, character_setup_ed71c) {
    gaddr fighter = ARG(0);
    routines_from(fighter, 0x08A438FCu);
    lists_by(c, fighter, 0, 0x08A43998u);
    *W(fighter + F_OWN_RECORD) = 0;
    gaddr shadow = companion_made(c, 0);
    if (shadow != 0) { *W(shadow + 88) = fighter; *W(fighter + F_COMPANION) = shadow; }
    side_setting(fighter);
}

/* (fighter): character kind 0xC's: routines, lists, its companion, its side setting, its own routine. */
SFA_FUNC(08929B8C, character_setup_29b8c) {
    gaddr fighter = ARG(0);
    routines_from(fighter, 0x08A6BC60u);
    lists_by(c, fighter, 0xC, 0x08A6BCFCu);
    gaddr companion = companion_made(c, 0xC);
    if (companion != 0) { *W(companion + 88) = fighter; *W(fighter + F_COMPANION) = companion; }
    side_setting(fighter);
    *W(*W(fighter + F_ROUTINES) + R_OWN) = *W(0x08A6A780u + 28);
}

/* (fighter): kind 6's: routines, lists, its side setting and its companion (the fighter facing as it,
   the companion drawn as the fighter). */
SFA_FUNC(08908F68, character_setup_08f68) {
    gaddr fighter = ARG(0);
    routines_from(fighter, 0x08A581B0u);
    lists_by(c, fighter, 6, 0x08A5824Cu);
    side_setting(fighter);
    gaddr companion = companion_made(c, 6);
    if (companion == 0) return;
    *W(fighter + F_COMPANION) = companion;
    *B(fighter + F_FACING) = *B(companion + F_FACING);
    *W(companion + 88) = fighter;
    *H(companion + F_SIDE_SETTING) = *H(fighter + F_SIDE_SETTING);
    *W(companion + F_DRAWN) = *W(fighter + F_DRAWN);
}

/* (fighter): kind 7's: routines, lists, drawn, its companion in use (type the fighter's character, its
   side setting, drawn as the fighter). */
SFA_FUNC(0890DEC4, character_setup_0dec4) {
    gaddr fighter = ARG(0);
    routines_from(fighter, 0x08A5ABA0u);
    lists_by(c, fighter, 7, 0x08A5AC3Cu);
    *W(fighter + F_DRAWN) = 1;
    gaddr companion = companion_made(c, 7);
    if (companion == 0) return;
    *B(companion) = 1; *B(companion + 1) = 0; *B(companion + 2) = 7;
    *W(companion + 88) = fighter;
    *W(fighter + F_COMPANION) = companion;
    *B(companion + 3) = (uint8_t)S8(fighter + F_CHARACTER);
    *H(companion + F_SIDE_SETTING) = (uint16_t)(int32_t)S8(fighter + F_SIDE);
    *W(companion + F_DRAWN) = *W(fighter + F_DRAWN);
}

/* The fighter of character 0x1E on the same side in a team layout (1: fighters 2 / 3 by side bit 0
   unless side 0; 2: the same unless side 1; 3: fighters 0 / 1 unless side 2), or 0. */
static gaddr partner_1e(gaddr fighter, int16_t layout) {
    int side = S8(fighter + F_SIDE);
    gaddr partner = 0;
    if (layout == 1 && side != 0) partner = fighter_at((side & 1) ? 2 : 3);
    else if (layout == 2 && side != 1) partner = fighter_at((side & 1) ? 2 : 3);
    else if (layout == 3 && side != 2) partner = fighter_at((side & 1) ? 0 : 1);
    return partner != 0 && S8(partner + F_CHARACTER) == 0x1E ? partner : 0;
}

/* (fighter): kind 0x1F's: routines, lists, drawn; its partner of character 0x1E (none in Variable
   Battle, Survival kind 5, Free Battle kind 3 and mode 0x13); its own routine. */
SFA_FUNC(0899A430, character_setup_9a430) {
    gaddr fighter = ARG(0);
    routines_from(fighter, 0x08A98C7Cu);
    lists_by(c, fighter, 0x1F, 0x08A98D18u);
    *W(fighter + F_DRAWN) = 1;
    int8_t mode = S8(GAME + G_MODE);
    if (mode == 15 || (mode == 7 && S8(BATTLE + B_KIND) == 5) || (mode == 0x10 && S8(BATTLE + B_159) == 3) || mode == 0x13)
        *W(fighter + F_PARTNER_1E) = 0;
    else {
        int16_t layout = S16(BATTLE + B_LAYOUT);
        if (layout >= 0 && layout < 4) *W(fighter + F_PARTNER_1E) = partner_1e(fighter, layout);
    }
    *W(*W(fighter + F_ROUTINES) + R_OWN) = *W(0x08A96F98u + 72);
}

/* (fighter): kind 0x1C's: routines, the fixed lists, its side setting; its record: +1 = 1, +7 set for
   the computer in a network battle against character 0x12, +0 = 1 unless +7; companions 0x13 (at +40)
   and, unless +7, 0x14 (at +44), each drawn as the fighter. */
SFA_FUNC(08982ECC, character_setup_82ecc) {
    gaddr fighter = ARG(0), record = fighter + 0x33C;
    routines_from(fighter, 0x08A943D4u);
    ARG(3) = 0; ARG(0) = fighter; ARG(1) = 0x1C; f_08988FAC(c);
    side_setting(fighter);
    *B(record + 1) = 1;
    *B(record + 7) = 0;
    f_088D5E44(c);
    if (c->r[2] != 0 && S16(NET_OPPONENT_CH) == 0x12 && S8(fighter + F_IS_CPU) != 0) *B(record + 7) = 1;
    *B(record) = S8(record + 7) == 0 ? 1 : 0;
    static const uint32_t KINDS[2] = { 0x13, 0x14 };
    for (int i = 0; i < 2; i++) {
        gaddr companion = companion_made(c, KINDS[i]);
        if (companion == 0) return;
        *W(companion + 88) = fighter;
        *B(companion + 12) = (uint8_t)S8(fighter + 12);
        *B(companion + 13) = *B(fighter + 13);
        *B(companion + 14) = *B(fighter + 14);
        *H(companion + F_SIDE_SETTING) = *H(fighter + F_SIDE_SETTING);
        *W(companion + F_DRAWN) = *W(fighter + F_DRAWN);
        *W(fighter + (i == 0 ? F_COMPANION : F_COMPANION_2)) = companion;
        if (S8(record + 7) != 0) return;
    }
}

/* (fighter): a character's lists unpacked as fighter_unpack_lists does, with the numbers 1 - 3, 4 (5
   for ISM -1), 7 - 0xD, 0xF, 0x16, 6, 0xE, 0x12 - 0x15 and 0x15 twice into +0x84. */
SFA_FUNC(0896A6C4, fighter_unpack_lists_6a6c4) {
    gaddr fighter = ARG(0), routines = *W(fighter + F_ROUTINES);
    static const uint16_t PLACES[] = { 0xC8, 0x308, 0x548, 0x788, 0x9D4, 0x9D8, 0x9DC, 0x9E0, 0x9E4, 0x9E8,
        0x9EC, 0x9F0, 0x9FC, 0x10, 0x18, 0x20, 0x28, 0x2C, 0x80, 0x84, 0x84 };
    uint8_t numbers[] = { 1, 2, 3, 4, 7, 8, 9, 0xA, 0xB, 0xC, 0xD, 0xF, 0x16, 6, 0xE, 0x12, 0x13, 0x14, 0x15,
        0x15, 0x15 };
    if (S8(fighter + F_ISM) == -1) numbers[3] = 5;
    for (unsigned i = 0; i < sizeof PLACES / sizeof PLACES[0]; i++) {
        ARG(0) = routines + PLACES[i]; ARG(1) = *W(routines + 196); ARG(2) = *W(routines + 192); ARG(3) = numbers[i];
        f_0886E638(c);
    }
    for (int k = 0; k < 3; k++) *W(routines + 2504 + 4 * k) = routines + 0x9D4;
    *W(routines + 20) = routines + 0x9C8;
    *W(routines) = routines + 0xC8; *W(routines + 4) = routines + 0x308;
    *W(routines + 8) = routines + 0x548; *W(routines + 12) = routines + 0x788;
    *W(routines + 28) = routines + 0x9F0; *W(routines + 36) = routines + 0x9FC;
}

/* ---- companion objects made in sets ---- */

void f_08822EAC(Cpu *c);   /* (kind, type): an object made */

static gaddr companion_of(Cpu *c, gaddr owner, uint8_t kind, uint32_t type) {
    ARG(0) = kind; ARG(1) = type; f_08822EAC(c);
    gaddr made = c->r[2];
    if (made == 0) return 0;
    *B(made) = 1; *B(made + 1) = 0; *B(made + 2) = kind;
    return made;
}

/* (owner): four companions (kind 0x15, type 3) with the owner's side and drawing, and the waits 16,
   12, 8 and 4. */
SFA_FUNC(0890E558, four_timed_objects) {
    gaddr owner = ARG(0);
    for (uint32_t i = 0; i < 4; i++) {
        gaddr made = companion_of(c, owner, 0x15, 3);
        if (made == 0) continue;
        *B(made + 3) = 3;
        *W(made + 88) = owner;
        *H(made + 82) = (uint16_t)(0x10 - 4 * i);
        *H(made + F_SIDE_SETTING) = (uint16_t)S8(owner + F_SIDE);
        *W(made + F_DRAWN) = *W(owner + F_DRAWN);
    }
}

/* (owner): seven companions (kind 0x15) with the owner's side and drawing, +78 = -1 and their own +9,
   +10 and facing. */
SFA_FUNC(089140AC, seven_objects_15) {
    static const struct { uint8_t type, b9, b10, facing; } SET[7] = {
        { 8, 1, 3, 1 }, { 9, 1, 4, 0 }, { 4, 1, 2, 1 }, { 5, 1, 1, 1 }, { 6, 2, 2, 0 }, { 7, 2, 3, 0 }, { 10, 2, 5, 0 },
    };
    gaddr owner = ARG(0);
    for (uint32_t i = 0; i < 7; i++) {
        gaddr made = companion_of(c, owner, 0x15, SET[i].type);
        if (made == 0) continue;
        *B(made + 9) = SET[i].b9; *B(made + 10) = SET[i].b10;
        *B(made + 78) = 0xFF;
        *B(made + F_FACING) = SET[i].facing;
        *W(made + 88) = owner;
        *H(made + F_SIDE_SETTING) = (uint16_t)S8(owner + F_SIDE);
        *W(made + F_DRAWN) = *W(owner + F_DRAWN);
    }
}

/* (owner): five companions (kind 0x72) facing right, drawn, with the side of the owner's opponent and
   their own +9, +10 and +78. */
SFA_FUNC(08982B1C, five_objects_72) {
    static const struct { uint8_t type, b9, b10, b78; } SET[5] = {
        { 0x12, 2, 2, 3 }, { 0xE, 2, 3, 4 }, { 0xF, 2, 6, 8 }, { 0x10, 3, 1, 1 }, { 0x11, 3, 4, 5 },
    };
    gaddr owner = ARG(0), opponent = *W(owner + 92);
    for (uint32_t i = 0; i < 5; i++) {
        gaddr made = companion_of(c, owner, 0x72, SET[i].type);
        if (made == 0) continue;
        *B(made + 9) = SET[i].b9; *B(made + 10) = SET[i].b10; *B(made + 78) = SET[i].b78;
        *B(made + F_FACING) = 1;
        *W(made + 88) = owner;
        int32_t side = S8(opponent + F_SIDE);
        *W(made + F_DRAWN) = 1;
        *H(made + F_SIDE_SETTING) = (uint16_t)side;
    }
}

/* (owner): 1 when a companion (kind 0x22, type 0) is made, drawn as the owner; else 0. */
SFA_FUNC(0898DAAC, spawn_22_like_owner) {
    gaddr owner = ARG(0);
    ARG(0) = 0x22; ARG(1) = 0; f_08822EAC(c);
    gaddr made = c->r[2];
    if (made == 0) { RETURN(0); return; }
    *W(made + 88) = owner;
    *H(made + F_SIDE_SETTING) = *H(owner + F_SIDE_SETTING);
    *W(made + F_DRAWN) = *W(owner + F_DRAWN);
    *W(made + 148) = *W(owner + 148);
    RETURN(1);
}

/* (owner): two hidden companions (kind 0x1F): the first (+10 = 0) kept at +48, the second (+10 = 1)
   at +44; none after one that found no room. */
static void two_pieces(Cpu *c) {
    gaddr owner = ARG(0);
    for (uint32_t i = 0; i < 2; i++) {
        ARG(0) = 0x1F; ARG(1) = 0; f_08822F54(c);
        gaddr made = c->r[2];
        if (made == 0) return;
        *B(made + 1) = 0; *B(made + 10) = (uint8_t)i; *W(made + 88) = owner;
        *W(owner + (i == 0 ? 48 : F_COMPANION_2)) = made;
    }
}
SFA_FUNC(088F1AD4, two_pieces_f1ad4) { two_pieces(c); }
SFA_FUNC(08966370, two_pieces_66370) { two_pieces(c); }

/* (owner): a companion (kind 0x29, type 11) at its place, facing and drawn as it. */
SFA_FUNC(0891F038, spawn_29_like_owner) {
    gaddr owner = ARG(0);
    ARG(0) = 0x29; ARG(1) = 0xB; f_08822EAC(c);
    gaddr made = c->r[2];
    if (made == 0) return;
    *B(made + 14) = *B(owner + 14); *B(made + 12) = (uint8_t)S8(owner + 12); *B(made + 13) = *B(owner + 13);
    *H(made + 38) = (uint16_t)S16(owner + 38);
    uint16_t size = *H(owner + 24);
    *W(made + 88) = owner;
    *H(made + 24) = size;
    *H(made + 18) = (uint16_t)S16(owner + 18); *H(made + 22) = (uint16_t)S16(owner + 22);
    *B(made + F_FACING) = *B(owner + F_FACING);
    *H(made + F_SIDE_SETTING) = *H(owner + F_SIDE_SETTING);
    *W(made + F_DRAWN) = *W(owner + F_DRAWN);
}

/* (fighter): character kind 5's routines and lists, drawn, and its companion (kind 5) following it at
   its place, facing and drawn as it, with its character. */
SFA_FUNC(08905614, fighter_start_table_5) {
    gaddr fighter = ARG(0);
    routines_from(fighter, 0x08A53774u);
    lists_by(c, fighter, 5, 0x08A53810u);
    *W(fighter + F_DRAWN) = 1;
    gaddr companion = companion_made(c, 5);
    if (companion == 0) return;
    *W(companion + 88) = fighter;
    *W(fighter + F_COMPANION) = companion;
    *W(companion + 16) = *W(fighter + 16); *W(companion + 20) = *W(fighter + 20);
    *B(companion + F_FACING) = *B(fighter + F_FACING);
    *B(companion + 14) = *B(fighter + 14);
    *B(companion + F_DRAW) = (uint8_t)S8(fighter + F_DRAW);
    *B(companion + 13) = *B(fighter + 13);
    *B(companion + 3) = (uint8_t)S8(fighter + F_CHARACTER);
}

/* A character's routines and lists, its side setting, drawn, and its companion of the same kind
   following it with its side, drawing and +12 - +14 (+549 cleared for kind 2). */
static void start_with_companion(Cpu *c, gaddr routines, uint32_t kind, gaddr numbers, int clear_549) {
    gaddr fighter = ARG(0);
    uint32_t s0 = c->r[16];   /* a callee leaves s0 changed; the PSP code puts it back */
    routines_from(fighter, routines);
    ARG(0) = fighter; ARG(1) = kind; ARG(2) = numbers; f_0886EB48(c);
    if (clear_549) *B(fighter + 549) = 0;
    side_setting(fighter);
    gaddr companion = companion_made(c, kind);
    c->r[16] = s0;
    if (companion == 0) return;
    *W(companion + 88) = fighter;
    *H(companion + F_SIDE_SETTING) = (uint16_t)(int16_t)S8(fighter + F_SIDE);
    *W(companion + F_DRAWN) = *W(fighter + F_DRAWN);
    *W(fighter + F_COMPANION) = companion;
    *B(companion + F_DRAW) = (uint8_t)S8(fighter + F_DRAW);
    *B(companion + 13) = *B(fighter + 13);
    *B(companion + 14) = *B(fighter + 14);
}
SFA_FUNC(088F2138, fighter_start_table_1) { start_with_companion(c, 0x08A45328u, 1, 0x08A453C4u, 0); }
SFA_FUNC(088F601C, fighter_start_table_2) { start_with_companion(c, 0x08A49504u, 2, 0x08A495A0u, 1); }
SFA_FUNC(0892F4A8, fighter_start_table_d) { start_with_companion(c, 0x08A6D9A0u, 0xD, 0x08A6DA3Cu, 0); }


void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_0887DF88(Cpu *c);

/* (fighter): its +7 one up, +82 = 60, +11 takes +697, then 0x0886163C on (fighter, 0) (0x20 frame). */
SFA_FUNC(0890E03C, step_up_60_turn_then_6163c) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 0x3C;
    ARG(1) = (uint32_t)S8(ARG(0) + 697);
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): when its owner's (+88) +73 is set, its +5 one up and 0x0887DF88 (obj, 15) (0x20 frame). */
SFA_FUNC(089664AC, up_5_then_df88_if_owner_73) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(*W(ARG(0) + 88) + 73);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(2) = *B(ARG(0) + 5) + 1u;
        ARG(1) = 15;
        *B(ARG(0) + 5) = (uint8_t)ARG(2);
        f_0887DF88(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +692 becomes the byte the low four bits of 0x08821368's answer pick at 0x08A5AC70
   (0x10 frame, s0 at +0). */
SFA_FUNC(0890DFCC, fighter_692_from_ac70) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_08821368(c);
    c->r[5] = 0x08A5AC70u;
    ARG(0) = *B((c->r[2] & 0xF) + 0x08A5AC70u);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}



/* (obj): moved on both axes, each speed growing by its acceleration (as 0x08900408). */
static void move_xy_accel_each(Cpu *c) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 96); c->r[7] = *W(o + 104);
    c->r[5] = *W(o + 16) + c->r[6];
    c->r[8] = *W(o + 20);
    *W(o + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = *W(o + 100);
    *W(o + 96) = c->r[5];
    c->r[5] = *W(o + 108);
    c->r[7] = c->r[8] + c->r[6];
    *W(o + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(o + 100) = c->r[5];
}

/* (obj): its step one up, +9, +72 and +15 = 1, +24 from its owner's (+88) +24, +86 = 5. */
SFA_FUNC(08966414, obj_next_step_from_owner) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 88);
    ARG(1) = *B(o + 4) + 1u;
    *B(o + 4) = (uint8_t)ARG(1);
    *B(o + 9) = 1; *B(o + 72) = 1; *B(o + 15) = 1;
    ARG(1) = *H(ARG(2) + 24);
    *H(o + 24) = (uint16_t)ARG(1);
    *H(o + 86) = 5;
}

/* (obj): moved by +96; its +82 count one down, and below zero its step becomes 2. */
SFA_FUNC(0898E250, move_x_count_82_then_step_2) {
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = (uint32_t)S16(ARG(0) + 82);
    ARG(1) = *W(ARG(0) + 16) + ARG(2);
    ARG(2) = ARG(3) - 1u;
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(2);
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) return;
    *B(ARG(0) + 4) = 2;
}

/* (obj): its +82 count one down; below zero its +5 goes one up and the count restarts at 31. */
SFA_FUNC(0898E2BC, count_82_then_up_5_31) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 0x1F;
}

SFA_FUNC(0898DBB8, obj_move_xy_accel_e) { move_xy_accel_each(c); }



void f_08821044(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): its count at +82 one down; while not below zero, f; else step 2 (0x20 frame). */
static void count_82_or_step_2_with(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = back; f(c); frame_out(c); return; }
    c->r[5] = 2;
    *B(ARG(0) + 4) = 2;
    frame_out(c);
}

/* (fighter): its count at +82, if running, one down; when it runs out, its bit (1 << +337) set in the
 * round's byte at 0x092E1233. Two more copies of 0x08932ED4. */
static void count_82_mark(Cpu *c) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (idle) return;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) return;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    c->r[5] = 1;
    ARG(0) = 1u << (ARG(0) & 31);
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(0x092E1228u + 11);
    ARG(0) |= c->r[6];
    *B(0x092E1228u + 11) = (uint8_t)ARG(0);
}

/* (obj): takes its owner's (+88) facing (+11), +24, +12..+14 and +38; +72 = 1. */
SFA_FUNC(0898DBF4, obj_from_owner) {
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = 1;
    ARG(3) = *B(ARG(1) + 11);
    *B(ARG(0) + 72) = 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(3);
    ARG(2) = *H(ARG(1) + 24);
    *H(ARG(0) + 24) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1) + 12);
    *B(ARG(0) + 12) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 13);
    *B(ARG(0) + 13) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 14);
    *B(ARG(0) + 14) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 38);
    *H(ARG(0) + 38) = (uint16_t)ARG(1);
}

SFA_FUNC(0898E36C, count_82_or_step_2_b) { count_82_or_step_2_with(c, f_08821044, 0x0898E3A8u); }

SFA_FUNC(0898333C, count_82_mark_b) { count_82_mark(c); }



static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): the handler for its +5 from the table at 0x08A8AB04 (0x08A8AB0C when its +3 is set), called
 * (0x20 frame). */
SFA_FUNC(0896644C, step_5_by_3_ab04) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) <<= 2;
    if (ARG(2) != 0) { ARG(2) = 0x08A8AB0Cu; }
    else { ARG(2) = 0x08A8AB04u; }
    ARG(1) = *W(ARG(1) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails446(c);
}



void f_0882196C(Cpu *c);

static void frame_out_tails448(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* The end of a routine with ra kept at 16 (0x20 frame) (obj, step, other): x (+16) by +96; once its x
 * (+18) is within 0x50 of the other's, +5 = step + 1, +82 = 8 and 0x0882196C (obj, the word at
 * 0x08A94BB0 + o). Two copies. */
static void tail_near_other_picture_at(Cpu *c, int o, uint32_t back) {
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 96);
    c->r[7] += c->r[8];
    *W(ARG(0) + 16) = c->r[7];
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = (uint32_t)S16(c->r[6] + 18);
    c->r[6] = ((c->r[7] - c->r[6]) + 0x50) & 0xFFFF;
    c->r[6] = (int32_t)c->r[6] < 161;
    c->r[5] += 1;
    if (c->r[6] != 0) {
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[6] = 8;
        *H(ARG(0) + 82) = 8;
        c->r[5] = *W(0x08A94BB0u + o);
        c->r[31] = back; f_0882196C(c);
    }
    frame_out_tails448(c);
}

SFA_FUNC(0898E3EC, tail_near_other_picture_4bb4) { tail_near_other_picture_at(c, 4, 0x0898E438u); }

SFA_FUNC(0898E4B8, tail_near_other_picture_4bc0) { tail_near_other_picture_at(c, 16, 0x0898E504u); }



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out_tails449(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): while the round's +36 and +28 are clear, +7 one up and 0x0886163C (fighter, the half-word
 * for its +692 in the table given); else 0x08861848 (0x20 frame). Two copies. */
static void quiet_round_163c_by_692_at(Cpu *c, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 7);
            c->r[6] = (uint32_t)S8(ARG(0) + 692);
            c->r[5] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = c->r[6] + c->r[6];
            c->r[6] = table;
            c->r[5] += c->r[6];
            c->r[5] = *H(c->r[5]);
            c->r[31] = b1; f_0886163C(c);
            frame_out_tails449(c);
            return;
        }
    }
    c->r[31] = b2; f_08861848(c);
    frame_out_tails449(c);
}

SFA_FUNC(0890E074, quiet_round_163c_by_692_ac90) { quiet_round_163c_by_692_at(c, 0x08A5AC90u, 0x0890E0C4u, 0x0890E0D8u); }



void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): while the byte at 0x092E124D is set, 0x08821424; else, while its owner's (+88) +539 and +73
 * are clear, 0x088219B0 and 0x08821424; otherwise +5 cleared and its step (+4) one up (0x20 frame).
 * Two copies. */
static void by_owner_539_73_show_or_next_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 37);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 539);
        int next = c->r[5] != 0;
        if (!next) { ARG(0) = (uint32_t)S8(ARG(0) + 73); next = ARG(0) != 0; }
        if (next) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 5) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            frame_s0_out(c);
            return;
        }
        ARG(0) = c->r[16]; c->r[31] = b1; f_088219B0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08821424(c);
    frame_s0_out(c);
}

SFA_FUNC(089665C4, by_owner_539_73_show_or_next_b) { by_owner_539_73_show_or_next_at(c, 0x08966608u, 0x08966610u); }

/* (obj): +9 = 2, +82 = 0x60, it moves 0x100 back (x +18) and +96 = 0xA0000 its way (+11), then
 * 0x0882196C (obj, the word at 0x08A94BCC) (0x20 frame). */
SFA_FUNC(0898DFA4, back_100_speed_196c) {
    c->r[29] -= 0x20;
    ARG(1) = 2;
    *B(ARG(0) + 9) = 2;
    ARG(2) = 0x60;
    ARG(3) = *B(ARG(0) + 11);
    *H(ARG(0) + 82) = 0x60;
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x08A94BB0u;
    if (ARG(3) != 0) {
        ARG(3) = 0xA0000;
        ARG(2) -= 0x100;
    } else {
        ARG(3) = 0xFFF60000u;
        ARG(2) += 0x100;
    }
    *W(ARG(0) + 96) = ARG(3);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(2) = *W(ARG(1) + 28);
    ARG(1) = ARG(2); f_0882196C(c);
    frame_out_tails452(c);
}



void f_08822EAC(Cpu *c);
void f_08861848(Cpu *c);

static void frame_s0_out_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +196 one up, a new object 0x08822EAC (0x20, its +338) that it owns, shown, with its
 * picture (+12..+14) and kept at its +88; then 0x08861848 (0x20 frame). */
SFA_FUNC(089831DC, up_196_spawn_20_by_338) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    c->r[5] = (uint32_t)S8(c->r[16] + 338);
    ARG(0) += 1;
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    c->r[5] &= 0xFF;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x20; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) != 0) {
        *B(ARG(0) + 1) = 1;
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = (uint32_t)S8(c->r[16] + 12);
        *B(ARG(0) + 12) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 13);
        *B(ARG(0) + 13) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 14);
        *B(ARG(0) + 14) = (uint8_t)c->r[5];
        *W(c->r[16] + 88) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails454(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame: s0's +600 the player record (0x092E47D0 for
 * side bit 0 of its +337, else 0x092E4C68) when that record's +338 is 0x1E, else cleared (cleared too
 * when +337 is zero); then s1's +176 the word at 0x08A96FE0. */
SFA_FUNC(0899A550, tail_600_by_side_record) {
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = ARG(0) & 1;
    if (ARG(0) == 0) *W(c->r[16] + 600) = 0;
    else {
        int odd = c->r[5] != 0;
        ARG(0) = 0x1E;
        c->r[6] = odd ? 0x092E47D0u : 0x092E4C68u;
        c->r[5] = (uint32_t)S8(c->r[6] + 338);
        *W(c->r[16] + 600) = c->r[5] == 0x1E ? c->r[6] : 0;
    }
    ARG(0) = 0x08A96F98u;
    ARG(0) = *W(ARG(0) + 72);
    *W(c->r[17] + 176) = ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_08821330(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);

static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its step (+4) = 2 while the byte at 0x092E1252 is set or its owner's (+88) +127 is not the
 * owner's +338; else the handler the table at 0x08A958F8 holds for its +3, called, then 0x088219B0
 * and 0x088215C4 (0x20 frame). */
SFA_FUNC(0898E0A4, by_1252_owner_reset_or_step_3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    int go = 0;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 127);
        ARG(0) = (uint32_t)S8(ARG(0) + 338);
        go = c->r[5] == ARG(0);
    }
    if (!go) { ARG(0) = 2; *B(c->r[16] + 4) = 2; frame_s0_out_tails455(c); return; }
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x08A958F8u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails455(c);
}

/* (obj): its count at +82 one down; once below zero, +5 one up, +82 = 0x30, +96 = 0x40000 against its
 * way (+11) and 0x0882196C (obj, the word at 0x08A94BD8) (0x20 frame). */
SFA_FUNC(0898E1DC, count_82_back_196c) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 0x30;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(3) = *B(ARG(0) + 11);
        *H(ARG(0) + 82) = 0x30;
        ARG(1) = 0x08A94BB0u;
        ARG(2) = ARG(3) != 0 ? 0xFFFC0000u : 0x40000u;
        *W(ARG(0) + 96) = ARG(2);
        ARG(1) = *W(ARG(1) + 40);
        f_0882196C(c);
    }
    frame_out_tails455(c);
}

/* (obj): its count at +82 one down; once below zero, +5 one up, +82 = 0x30 and its speeds set (+100
 * 0x60000, +108 -0x4000, +104 0, +96 0x10000 its way); then 0x08821044 (0x20 frame). */
SFA_FUNC(0898E2F4, count_82_hop_1044) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 0x30;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *H(ARG(0) + 82) = 0x30;
        ARG(1) = 0x60000;
        ARG(2) = 0xFFFFC000u;
        *W(ARG(0) + 100) = 0x60000;
        *W(ARG(0) + 108) = 0xFFFFC000u;
        ARG(1) = *B(ARG(0) + 11);
        *W(ARG(0) + 104) = 0;
        ARG(1) = ARG(1) != 0 ? 0x10000u : 0xFFFF0000u;
        *W(ARG(0) + 96) = ARG(1);
    }
    f_08821044(c);
    frame_out_tails455(c);
}

/* (obj): its count at +82 one down; once below zero, x (+16) by +96 and its step (+4) = 2 once it is
 * more than 0x50 to the left or 0x1D0 to the right of what 0x08821330 answers (x +18) (0x20 frame). */
SFA_FUNC(0898E548, count_82_slide_until_far) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        ARG(0) = c->r[16];
        c->r[5] += c->r[6];
        *W(c->r[16] + 16) = c->r[5]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) = (ARG(0) - c->r[5] + 0x50) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 545;
        int near = ARG(0) != 0;
        ARG(0) = 2;
        if (!near) *B(c->r[16] + 4) = 2;
    }
    frame_s0_out_tails455(c);
}


void f_0882196C(Cpu *c);
void f_08822EAC(Cpu *c);

static void frame_s0_out_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its count at +82 one down; once it runs below zero +5 one up, +82 = 0x30, a new object
 * 0x08822EAC (0x3E, 6) owned by it (+88) with its owner as +92, and 0x0882196C (obj, the script word at
 * 0x08A94BD4) (s0 kept, 0x20 frame). */
SFA_FUNC(0898E154, count_82_spawn_3e_196c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = 0x30;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x30;
        ARG(0) = 0x3E;
        c->r[5] = 6; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *W(ARG(0) + 88) = c->r[16];
            c->r[5] = *W(c->r[16] + 88);
            *W(ARG(0) + 92) = c->r[5];
        }
        ARG(0) = 0x08A94BB0u;
        c->r[5] = *W(ARG(0) + 36);
        ARG(0) = c->r[16]; f_0882196C(c);
    }
    frame_s0_out_tails460(c);
}



void f_0882196C(Cpu *c);

static void frame_out_tails461(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): +9 = 1, +82 = 0x40, +100 = 0x30000, +108 = -0x2000, +96 = 0x80000 its way (+11) with +104
 * cleared, x (+18) 0x160 back from the way it faces, y (+22) up by 0x38 and 0x0882196C (obj, the script
 * word at 0x08A94BDC) (0x20 frame). */
SFA_FUNC(0898DD98, start_back_160_196c_4bdc) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    ARG(2) = 0x40;
    *B(ARG(0) + 9) = 1;
    *H(ARG(0) + 82) = 0x40;
    ARG(1) = 0x30000;
    *W(ARG(0) + 100) = 0x30000;
    ARG(2) = 0xFFFFE000u;
    ARG(3) = *B(ARG(0) + 11);
    *W(ARG(0) + 108) = 0xFFFFE000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    if (ARG(3) != 0) {
        ARG(2) = 0x80000;
        ARG(1) -= 0x160;
    } else {
        ARG(2) = 0xFFF80000u;
        ARG(1) += 0x160;
    }
    *W(ARG(0) + 96) = ARG(2);
    *W(ARG(0) + 104) = 0;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 22) + 0x38;
    ARG(2) = 0x08A90000u;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 0x4BB0;
    ARG(1) = *W(ARG(1) + 44); f_0882196C(c);
    frame_out_tails461(c);
}



void f_0887C408(Cpu *c);
void f_0887DF88(Cpu *c);

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +9 cleared, +13 = 2 * +121 and +12 = -1 (0 when that is clear), placed at its owner's (+88) x
 * (+18) with y (+22) up by 0x60, +121 flipped, 0x0887C408 (owner, owner's +337, 1), +86 = 5, +148
 * cleared and 0x0887DF88 (obj, 1) (s0 kept, 0x20 frame). */
SFA_FUNC(0898E010, toggle_121_c408_df88_1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) = (uint32_t)S8(c->r[16] + 121);
    *B(c->r[16] + 9) = 0;
    c->r[6] = ARG(0) << 1;
    *B(c->r[16] + 13) = (uint8_t)c->r[6];
    c->r[6] &= 0xFF;
    *W(c->r[29] + 20) = c->r[31];
    int zero = c->r[6] == 0;
    c->r[6] = 0xFFFFFFFFu;
    *B(c->r[16] + 12) = zero ? 0 : 0xFF;
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    c->r[7] = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[16] + 18) = (uint16_t)c->r[6];
    c->r[6] = c->r[7] + 0x60;
    ARG(0) ^= 1;
    *H(c->r[16] + 22) = (uint16_t)c->r[6];
    *B(c->r[16] + 121) = (uint8_t)ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[5] + 337);
    c->r[6] = 1; f_0887C408(c);
    ARG(0) = 5;
    *H(c->r[16] + 86) = 5;
    *W(c->r[16] + 148) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 1; f_0887DF88(c);
    frame_s0_out_tails463(c);
}



void f_08822EAC(Cpu *c);

static void frame_s0_out_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): new objects 0x08822EAC (0x22, 1) and (0x22, 2) owned by it (+88) with its +86, +164 and +148,
 * kept at +0x70 (on its floor) and +0x74 (s0 kept, 0x20 frame). */
SFA_FUNC(0898DB18, spawn_22_pair_70_74) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x22;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = *H(c->r[16] + 86);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
        c->r[5] = *W(c->r[16] + 148);
        *W(ARG(0) + 88) = c->r[16];
        *W(ARG(0) + 148) = c->r[5];
        c->r[5] = c->r[16] + 0x70;
        c->r[6] = (uint32_t)S16(c->r[16] + 132);
        *W(c->r[5]) = ARG(0);
        *H(ARG(0) + 22) = (uint16_t)c->r[6];
        ARG(0) = 0x22;
        c->r[5] = 2; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            c->r[5] = *H(c->r[16] + 86);
            c->r[6] = c->r[16] + 0x74;
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            *W(ARG(0) + 164) = c->r[5];
            c->r[5] = *W(c->r[16] + 148);
            *W(ARG(0) + 88) = c->r[16];
            *W(ARG(0) + 148) = c->r[5];
            *W(c->r[6]) = ARG(0);
        }
    }
    frame_s0_out_tails464(c);
}



void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);

static void frame_s0_out_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +6 one up, +82 = 0x3C, +196 and +692 = +692 less one (or, when that is below zero, the byte
 * for 0x08821368 & 0xF at 0x08A94480), and 0x0886163C (fighter, the byte for that at 0x08A94496, or at
 * 0x08A94490 with its +828 set) (s0 kept, 0x20 frame). */
SFA_FUNC(089830F4, step_by_692_4480_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6) + 1u;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 692) - 1;
    c->r[5] = 0x3C;
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 82) = 0x3C;
    if ((int32_t)ARG(0) < 0) {
        f_08821368(c);
        c->r[5] = 0x08A94480u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
    }
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 0x33C);
    int set = c->r[5] != 0;
    c->r[5] = 0x08A90000u;
    c->r[5] += set ? 0x4490 : 0x4496;
    ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886163C(c);
    frame_s0_out_tails465(c);
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with the round's byte at 0x092E124D clear, while its owner (+88) is at step 1, 0, 8 (+4..+6)
 * 0x088219B0 and it sits 0x20 ahead of the owner's x (+18, behind with its +78 set); once the owner
 * leaves that step +5 cleared and +4 one up (returning at once); then 0x08821424 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089664E4, follow_owner_at_108_1424) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E0000u;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(0x092E124Du);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        int at = 0;
        ARG(0) = *B(c->r[17] + 4);
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *B(c->r[17] + 5);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[17] + 6);
                c->r[5] = 8;
                at = ARG(0) == c->r[5];
            }
        }
        if (!at) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 5) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            tail_s0_s1(c);
            return;
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        c->r[17] = (uint32_t)S16(c->r[17] + 18);
        ARG(0) = c->r[17] + (ARG(0) != 0 ? 0xFFFFFFE0u : 0x20u);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    tail_s0_s1(c);
}



void f_0882196C(Cpu *c);
void f_08822EAC(Cpu *c);

static void frame_out_tails467(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): two new objects 0x08822EAC (8, 0) owned by it (+88) with its +12 and +14 at its y (+22), one
 * 0x20 right facing 0 (+11, +78 = 0) and one 0x20 left facing 1 (+78 = 1) (s0 kept, 0x20 frame). */
SFA_FUNC(08966658, spawn_8_pair_sides) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 8;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) { frame_s0_out_tails467(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[16] + 14);
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 18) + 0x20;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *B(ARG(0) + 78) = 0;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(ARG(0) + 88) = c->r[16];
    ARG(0) = 8;
    c->r[5] = 0; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) { frame_s0_out_tails467(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 12);
    c->r[6] = 1;
    *B(ARG(0) + 12) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[16] + 14);
    *B(ARG(0) + 11) = 1;
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 18) - 0x20;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *B(ARG(0) + 78) = 1;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(ARG(0) + 88) = c->r[16];
    frame_s0_out_tails467(c);
}

/* (obj): at sub-step 0 (+5) x (+16) by +96 and once within 0x50 either side of its owner's (+88) x
 * (as an unsigned half) +5 = 1, +82 = 8 and 0x0882196C (obj, the script at 0x08A94BB4); at sub-step 1
 * +82 counts down and below zero +5 = 2 and 0x0882196C (obj, the script at 0x08A94BB8) (0x20 frame). */
SFA_FUNC(0898E3B4, approach_owner_scripts_4bb4) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = *W(ARG(0) + 88);
    if ((int32_t)ARG(1) > 0) {
        ARG(2) = (int32_t)ARG(1) < 2;
        if (ARG(2) == 0) { frame_out_tails467(c); return; }
        ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
        ARG(3) = ARG(2) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)((int32_t)ARG(3) >> 16);
        int keep = (int32_t)ARG(2) >= 0;
        ARG(1) += 1;
        if (keep) { frame_out_tails467(c); return; }
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(1) = *W(0x08A94BB8u); f_0882196C(c);
        frame_out_tails467(c);
        return;
    }
    ARG(3) = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 96);
    ARG(3) += c->r[8];
    *W(ARG(0) + 16) = ARG(3);
    ARG(3) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = (uint32_t)S16(ARG(2) + 18);
    ARG(2) = ((ARG(3) - ARG(2)) + 0x50) & 0xFFFF;
    ARG(2) = (int32_t)ARG(2) < 161;
    int near = ARG(2) != 0;
    ARG(1) += 1;
    if (!near) { frame_out_tails467(c); return; }
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(2) = 8;
    *H(ARG(0) + 82) = 8;
    ARG(1) = *W(0x08A94BB4u); f_0882196C(c);
    frame_out_tails467(c);
}



void f_0882196C(Cpu *c);

static void frame_out_tails468(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* The same as 0x0898E3B4 with the owner's opponent (+88, +92) and the scripts at 0x08A94BC0 and
 * 0x08A94BC4 (0x20 frame). */
SFA_FUNC(0898E47C, approach_owner_opp_scripts_4bc0) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = *W(ARG(2) + 92);
    if ((int32_t)ARG(1) > 0) {
        ARG(2) = (int32_t)ARG(1) < 2;
        if (ARG(2) == 0) { frame_out_tails468(c); return; }
        ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
        ARG(3) = ARG(2) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)((int32_t)ARG(3) >> 16);
        int keep = (int32_t)ARG(2) >= 0;
        ARG(1) += 1;
        if (keep) { frame_out_tails468(c); return; }
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(1) = *W(0x08A94BC4u); f_0882196C(c);
        frame_out_tails468(c);
        return;
    }
    ARG(3) = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 96);
    ARG(3) += c->r[8];
    *W(ARG(0) + 16) = ARG(3);
    ARG(3) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = (uint32_t)S16(ARG(2) + 18);
    ARG(2) = ((ARG(3) - ARG(2)) + 0x50) & 0xFFFF;
    ARG(2) = (int32_t)ARG(2) < 161;
    int near = ARG(2) != 0;
    ARG(1) += 1;
    if (!near) { frame_out_tails468(c); return; }
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(2) = 8;
    *H(ARG(0) + 82) = 8;
    ARG(1) = *W(0x08A94BC0u); f_0882196C(c);
    frame_out_tails468(c);
}



void f_08861848(Cpu *c);
void f_08862004(Cpu *c);

static void tail_s0_s1_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at step 0 with +77 set (cleared) +7 = 1 and the hop (+73 = 1, up 0x61000 with -0x5000
 * pull, no side speed); at step 1 0x08862004, and on reaching the floor +132 +7 = 2 and +74 = 1; then
 * 0x08861848, which also runs at step 2 (and at step 1 in the air only with +77 clear) (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(08983250, hop_then_land_74) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 0x61000;
            *B(c->r[16] + 77) = 0;
            *B(c->r[16] + 73) = 1;
            c->r[5] = 0xFFFFB000u;
            *W(c->r[16] + 100) = 0x61000;
            *W(c->r[16] + 108) = 0xFFFFB000u;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
        ARG(0) = c->r[16]; f_08861848(c);
        tail_s0_s1_tails470(c);
        return;
    }
    c->r[5] = 2;
    if (ARG(0) != c->r[17]) {
        if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; f_08861848(c); }
        tail_s0_s1_tails470(c);
        return;
    }
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 7) = (uint8_t)(c->r[5] + 1);
        *B(c->r[16] + 74) = (uint8_t)c->r[17];
        ARG(0) = c->r[16]; f_08861848(c);
        tail_s0_s1_tails470(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    tail_s0_s1_tails470(c);
}



void f_08821330(Cpu *c);

static void tail_s0_s1_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): one step on (+4) with +72 = 1 and its owner's (+88) +86, +164, +148, +24, +12, +13, +14, +11,
 * +38 and +121 (the owner's +127 set to its +338), x the owner's 0x08821330 object's +18 + 0xC0 and y
 * the owner's floor (+132 and +22); then the handler for +3 from the list at 0x08A958DC (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0898DC68, place_by_owner_58dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *H(c->r[16] + 86) = *H(c->r[17] + 86);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    c->r[5] = 1;
    ARG(0) = *W(c->r[17] + 148);
    *B(c->r[16] + 72) = 1;
    *W(c->r[16] + 148) = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 338);
    c->r[5] = *H(c->r[17] + 24);
    *B(c->r[17] + 127) = (uint8_t)ARG(0);
    *H(c->r[16] + 24) = (uint16_t)c->r[5];
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *H(c->r[16] + 38) = *H(c->r[17] + 38);
    ARG(0) = c->r[16];
    c->r[5] = (uint32_t)S8(c->r[17] + 121);
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 121) = (uint8_t)c->r[5];
    f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
    c->r[5] = *B(c->r[16] + 3);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 132) = (uint16_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = (c->r[5] << 2) + 0x08A958DCu;
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    rt_call_indirect(c, c->r[5]);
    tail_s0_s1_tails471(c);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

/* (fighter): by its +6 phase: 0 faces +697 and starts step 0 (0x0886163C); 1 moves on unless +28 of
 * 0x092E1228 and 0x08861848; 2 sets 120 at +82 and starts 0x31 (0x28 with +0x33C, 0x29 with +76 of
 * 0x092E1228); 3 runs +82 down, its end setting the bit of +337 in +11 of 0x092E1228, and 0x08861848. */
SFA_FUNC(08983384, intro_phases) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 1;
    if (ARG(1) == 0) {
        ARG(1) += 1;
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        ARG(1) = 0;
        f_0886163C(c);
    } else if (ARG(1) == 1) {
        ARG(3) = 2;
        ARG(2) = (uint32_t)S8(0x092E1228u + 28);
        ARG(1) += 1;
        if (ARG(2) == 0) *B(ARG(0) + 6) = (uint8_t)ARG(1);
        f_08861848(c);
    } else if (ARG(1) == 2) {
        ARG(3) = 3;
        *B(ARG(0) + 6) = 3;
        *H(ARG(0) + 82) = 0x78;
        ARG(2) = (uint32_t)S8(ARG(0) + 0x33C);
        ARG(1) = ARG(2) == 0 ? 0x31 : 0x28;
        ARG(2) = (uint32_t)S8(0x092E1228u + 76);
        if (ARG(2) != 0) ARG(1) = 0x29;
        f_0886163C(c);
    } else {
        ARG(3) = 3;
        if (ARG(1) == 3) {
            ARG(1) = (uint32_t)S16(ARG(0) + 82);
            if (ARG(1) != 0) {
                ARG(1) -= 1;
                *H(ARG(0) + 82) = (uint16_t)ARG(1);
                if ((int16_t)ARG(1) == 0) {
                    ARG(3) = 0x092E1228u;
                    ARG(1) = ARG(2) << ((uint32_t)S8(ARG(0) + 337) & 31);
                    *B(ARG(3) + 11) = (uint8_t)((uint32_t)S8(ARG(3) + 11) | ARG(1));
                }
            }
            f_08861848(c);
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0898333C(Cpu *c);

/* An object's state handler (the table at tab by its +at, signed or not) called, then after. */
static void state_table(Cpu *c, uint32_t at, int sgn, uint32_t tab, uint32_t back,
                        void (*after)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = sgn ? (uint32_t)S8(c->r[16] + at) : *B(c->r[16] + at);
    c->r[5] = tab;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = b2; after(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +196 handler (0x08A9449C), then 0x0898333C. */
SFA_FUNC(08983194, by_196_table) { state_table(c, 196, 1, 0x08A9449Cu, 0x089831C4u, f_0898333C, 0x089831CCu); }



void f_0882196C(Cpu *c);
void f_0888288C(Cpu *c);

/* (obj): layer 2 (+9), +82 0x60, x from the parent (+88), look 0x08A94BB0's +32 and 0x0888288C. */
SFA_FUNC(0898DD40, start_on_parent_x) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = 2; c->r[6] = 0x60;
    *B(c->r[16] + 9) = (uint8_t)c->r[5];
    *H(c->r[16] + 82) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = 0x08A90000u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = 0x08A94BB0u;
    c->r[5] = *W(ARG(0) + 32);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = c->r[16]; f_0888288C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0882196C(Cpu *c);
void f_0888288C(Cpu *c);

/* (obj): layer 2 (+9), x moved 256 back toward its facing with speed 0x40000 the other way, look
 * 0x08A94BB0's +0 and 0x0888288C. */
SFA_FUNC(0898DE20, step_back_look) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[6] = *B(c->r[16] + 11);
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x08A90000u;
    if (c->r[6] != 0) {
        c->r[6] = 0x40000u;
        c->r[5] -= 0x100;
    } else {
        c->r[6] = 0xFFFC0000u;
        c->r[5] += 0x100;
    }
    *W(c->r[16] + 96) = c->r[6];
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = *W(ARG(0) + 19376);
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = c->r[16]; f_0888288C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_0882196C(Cpu *c);
void f_0888288C(Cpu *c);

/* (obj): layer 1 (+9), x moved 256 back toward its facing with speed 0x40000 the other way, look
 * 0x08A94BB0's +12 and 0x0888288C. */
SFA_FUNC(0898DE94, step_back_look_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[6] = *B(c->r[16] + 11);
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    ARG(0) = 0x08A90000u;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x08A94BB0u;
    if (c->r[6] != 0) { c->r[6] = 0x40000u; c->r[5] -= 0x100; }
    else { c->r[6] = 0xFFFC0000u; c->r[5] += 0x100; }
    *W(c->r[16] + 96) = c->r[6];
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = *W(ARG(0) + 12);
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = c->r[16]; f_0888288C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0882196C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0888288C(Cpu *c);

/* (obj): layer 2, +82 cleared, x speed 4 by facing with x nudged 1 back, the 0x08822EAC (0x3E, 5)
 * effect tied to its parent, 0x0882196C (the 0x08A94BC8 entry) and 0x0888288C. */
SFA_FUNC(0898DF0C, shot_effect_3e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    c->r[5] = *B(c->r[16] + 11);
    *H(c->r[16] + 82) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[5] != 0) {
        c->r[5] = 0x40000;
        ARG(0) += 0xFFFFFF00u;
        *W(c->r[16] + 96) = c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    } else {
        c->r[5] = 0xFFFC0000u;
        ARG(0) += 0x100;
        *W(c->r[16] + 96) = c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = 0x3E;
    c->r[5] = 5; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = *W(c->r[16] + 88);
        *W(ARG(0) + 88) = c->r[5];
    }
    ARG(0) = 0x08A94BB0u;
    c->r[5] = *W(ARG(0) + 24);
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = c->r[16]; f_0888288C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


#include "../object/step.h"

void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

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

/* (fighter): ended: standing (with +1 = 1); else a frame flag spawns effect 0x3A / 4 tied to it, and
   ticked. */
SFA_FUNC(08909028, move_end_or_effect_3a) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    if (S8(o + 75) < 0) {
        *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0; *B(o + 1) = 1;
        call2(c, o, 0, f_0886163C, 0x08909064u);
    } else {
        if (S8(o + 77) != 0) {
            *B(o + 77) = 0;
            ARG(0) = 0x3A; ARG(1) = 4; c->r[31] = 0x08909088u; f_08822EAC(c);
            gaddr e = c->r[2];
            if (e != 0) { *B(e + 1) = 0; *W(e + 88) = o; }
        }
        call1(c, o, f_08861848, 0x089090A4u);
    }
    leave(c, sv);
}



void f_08861848(Cpu *c);

/* The 0x20 frame these routines keep (the return address at +16, s0 at +16 / ra at +20 when s0 is kept). */
static void frame_out_shapes442(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): when the round's flags at +o1 and +o2 are both clear, the obj's +fld one up. Then f (obj). */
static void up_if_both_clear(Cpu *c, uint32_t round, int o1, int o2, int fld, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = round;
    c->r[6] = (uint32_t)S8(round + o1);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(round + o2);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + fld) + 1u;
            *B(ARG(0) + fld) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = back; f(c);
    frame_out_shapes442(c);
}

/* (fighter): its count at +82, if running, one down; when it runs out, the fighter's bit (1 << +337)
 * is set in the round's byte at +o. Then f (fighter). */
static void count_82_then_mark(Cpu *c, uint32_t round, int o, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (!idle) {
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[6] = 1;
            c->r[5] = 1u << (c->r[5] & 31);
            c->r[6] = round;
            c->r[7] = (uint32_t)S8(round + o);
            c->r[5] |= c->r[7];
            *B(round + o) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = back; f(c);
    frame_out_shapes442(c);
}

SFA_FUNC(089830AC, quiet_up_089830AC) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x089830E8u); }

SFA_FUNC(0890E0E4, count_82_mark_0890E0E4) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x0890E134u); }



SFA_FUNC(0890DF98, step_0890DF98) { run_step(c, (uint32_t)S8(ARG(0) + 692), 0x08A5AC54u, 5, 0x0890DFC0u); }

SFA_FUNC(0890E008, step_0890E008) { run_step(c, *B(ARG(0) + 7), 0x08A5AC80u, 5, 0x0890E030u); }

SFA_FUNC(089663E0, step_089663E0) { run_step(c, *B(ARG(0) + 4), 0x08A8AAF4u, 5, 0x08966408u); }

SFA_FUNC(08983048, step_08983048) { run_step(c, *B(ARG(0) + 6), 0x08A94470u, 5, 0x08983070u); }

SFA_FUNC(0898DC34, step_0898DC34) { run_step(c, *B(ARG(0) + 4), 0x08A958CCu, 5, 0x0898DC5Cu); }

SFA_FUNC(0898E120, step_0898E120) { run_step(c, *B(ARG(0) + 5), 0x08A95914u, 5, 0x0898E148u); }

SFA_FUNC(0898E288, step_0898E288) { run_step(c, *B(ARG(0) + 5), 0x08A95920u, 5, 0x0898E2B0u); }

