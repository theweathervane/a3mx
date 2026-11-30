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
