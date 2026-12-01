/* The frame's hit pass: who gets to try a hit on whom.
 *
 * Once a frame (hit_pass), every fighter tries its attack on each fighter it targets, the hits that
 * met each other are settled, and every live projectile tries the fighters of the other side. The
 * tests themselves, and what a landed hit does, are in fighter/hit_check.c.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08870874(Cpu *c); void f_08874C14(Cpu *c); void f_08874E6C(Cpu *c); void f_08873EA8(Cpu *c);
void f_08873FC8(Cpu *c); void f_08874AA0(Cpu *c);
/* fighter/hit_check.c */
void f_08870918(Cpu *c);   /* (attacker, defender): the attack's hit tried on the defender */
void f_088740E8(Cpu *c);   /* (object, defender): its hit lands */
void f_08873570(Cpu *c);   /* (a, b, a's box, b's box): the box test */
void f_0887530C(Cpu *c);   /* (a, b, a's hit, b's hit): two hits meet */

void f_088741C8(Cpu *c);   /* (fighter): whether it can be hit now */
void f_08873D30(Cpu *c);   /* (fighter): its boxes for this frame */
void f_08874224(Cpu *c); void f_08872950(Cpu *c);
void f_088768F0(Cpu *c); void f_08821384(Cpu *c); void f_08821424(Cpu *c);   /* an object's frame: (object) */

#define BATTLE        0x092E1228u
#define B_PAUSED      7              /* bit 7, and bit 7 of +14 */
#define B_37          37
#define B_LAYOUT      56             /* s16: 0 one against one, 1 to 3 the team layouts */
#define B_NO_HITS     78

#define FIGHTER(n)    (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define FIGHTERS      0x08A17F88u    /* the four fighters' addresses */
#define PROJECTILES_A 0x09517700u    /* a list of objects, and how many: these hit side 1 */
#define PROJECTILES_B 0x09517760u    /* and these side 0 */
#define COUNT_A       0x095177C0u
#define COUNT_B       0x095177C1u
#define OBJECT_SIDES  0x08B0267Eu    /* by the two fighters' ids: the hurt boxes the first touched on the second */

#define F_LIVE        0
#define F_STATE       4
#define F_OWNER       88
#define F_SIDE        121
#define F_FLOOR       132            /* s16 */
#define F_TOUCHED     195
#define F_HITS        224            /* hit records, 32 bytes each */
#define F_TARGETS     263            /* a bit for each fighter this one may hit */
#define F_HIT_TAKEN   272
#define F_HIT_BY      276
#define F_FRAME       296            /* the animation frame's data: +1 its hit record (0: none) */
#define F_ID          337

#define HIT           0x09358410u    /* the hit being worked on (fighter/hit_check.c) */
#define HIT_PAIR      16
#define HIT_ATTACKER  24
#define HIT_DEFENDER  28

static uint32_t frame_hit(gaddr object) { return *B(*W(object + F_FRAME) + 1); }
static gaddr hit_record(gaddr object, uint32_t number) { return *W(object + F_HITS) + (number << 5); }

/* (attacker, defender): one fighter's attack against another. The hurt boxes it touched are kept
   for the pair (none when it has no attack out, or is held back by +135 or +234, or the defender
   cannot be hit). */
SFA_FUNC(08870874, fighter_hits) {
    gaddr attacker = ARG(0), defender = ARG(1);
    *W(HIT + HIT_ATTACKER) = attacker; *W(HIT + HIT_PAIR) = attacker;
    *W(HIT + HIT_DEFENDER) = defender; *W(HIT + HIT_PAIR + 4) = defender;
    int live = *B(attacker + F_LIVE) != 0;
    *B(attacker + F_TOUCHED) = 0;
    if (live && S8(attacker + 135) == 0 && S8(attacker + 234) == 0 && CALL1(f_088741C8, defender) != 0)
        CALL2(f_08870918, attacker, defender);
    *B(OBJECT_SIDES + (uint32_t)(S8(attacker + F_ID) * 4 + S8(defender + F_ID))) = *B(attacker + F_TOUCHED);
}

/* (a, b): whether the hit boxes of the two current frames overlap; 0 when b has none. */
SFA_FUNC(08874C14, hit_vs_hit) {
    gaddr a = ARG(0), b = ARG(1);
    uint32_t b_number = frame_hit(b);
    if (b_number == 0) { RETURN(0); return; }
    RETURN(CALL4(f_08873570, a, b, hit_record(a, frame_hit(a)), hit_record(b, b_number)) != 0);
}

/* Each live projectile of a list (not one with +234) against the fighters of one side that can be
   hit, the last fighter first: HIT is set for the projectile, its owner and the fighter, and a hit
   that touches lands. */
static void projectile_hits(Cpu *c, gaddr list, gaddr count, int side) {
    for (uint32_t left = *B(count); left != 0; left--, list += 4) {
        gaddr projectile = *W(list);
        if (*B(projectile + F_LIVE) != 1 || S8(projectile + 234) != 0) continue;
        for (int n = 3; n >= 0; n--) {
            gaddr fighter = *W(FIGHTERS + 4 * (uint32_t)n);
            if (S8(fighter + F_SIDE) != side || CALL1(f_088741C8, fighter) == 0) continue;
            *W(HIT + HIT_PAIR) = projectile; *W(HIT + HIT_ATTACKER) = *W(projectile + F_OWNER);
            *W(HIT + HIT_DEFENDER) = fighter; *W(HIT + HIT_PAIR + 4) = fighter;
            if (frame_hit(projectile) == 0) continue;
            *B(projectile + F_TOUCHED) = 0;
            if (CALL2(f_08870918, projectile, fighter) != 0) CALL2(f_088740E8, projectile, fighter);
        }
    }
}
SFA_FUNC(08873EA8, projectile_hits_1) { projectile_hits(c, PROJECTILES_A, COUNT_A, 1); }
SFA_FUNC(08873FC8, projectile_hits_0) { projectile_hits(c, PROJECTILES_B, COUNT_B, 0); }

/* (fighter 0, 1, 2, 3): every fighter's attack on each fighter it targets (its target bits are read
   again before each try), then the hits that met, for the pairs that face each other in the layout. */
SFA_FUNC(08874E6C, fighters_hits) {
    gaddr fighter[4] = { ARG(0), ARG(1), ARG(2), ARG(3) };
    static const struct { uint8_t attacker, defender; } TRIES[10] = {
        { 0, 1 }, { 0, 2 }, { 0, 3 }, { 1, 0 }, { 1, 2 }, { 1, 3 }, { 2, 0 }, { 2, 1 }, { 3, 0 }, { 3, 1 },
    };
    for (int i = 0; i < 10; i++) {
        gaddr attacker = fighter[TRIES[i].attacker];
        if (S8(attacker + F_TARGETS) & (1 << TRIES[i].defender))
            CALL2(f_08870874, attacker, fighter[TRIES[i].defender]);
    }
    /* by layout: the pairs whose hits can meet (-1: no second pair) */
    static const int8_t CLASHES[4][2][2] = {
        { { 0, 1 }, { -1, -1 } },
        { { 0, 2 }, { 0, 3 } },
        { { 1, 2 }, { 1, 3 } },
        { { 0, 2 }, { 1, 2 } },
    };
    int layout = S16(BATTLE + B_LAYOUT);
    if (layout < 0 || layout > 3) return;
    for (int i = 0; i < 2; i++) {
        if (CLASHES[layout][i][0] < 0) break;
        gaddr a = fighter[CLASHES[layout][i][0]], b = fighter[CLASHES[layout][i][1]];
        CALL4(f_0887530C, a, b, *W(a + F_HIT_TAKEN), *W(b + F_HIT_TAKEN));
    }
}

/* (projectile): whether its hit meets the hit of a fighter on the other side (the fighters it faces
   in the layout). */
SFA_FUNC(08874AA0, projectile_vs_hits) {
    gaddr projectile = ARG(0);
    /* by layout and the projectile's side: the fighters it can meet (-1: none) */
    static const int8_t FACES[4][2][2] = {
        { { 1, -1 }, { 0, -1 } },
        { { 2, 3 },  { 0, -1 } },
        { { 2, 3 },  { 1, -1 } },
        { { 2, -1 }, { 0, 1 } },
    };
    int layout = S16(BATTLE + B_LAYOUT);
    if (frame_hit(projectile) == 0 || layout < 0 || layout > 3) { RETURN(0); return; }
    const int8_t *faces = FACES[layout][S8(projectile + F_SIDE) != 0];
    uint32_t met = CALL2(f_08874C14, projectile, FIGHTER(faces[0]));
    if (faces[1] >= 0) met |= CALL2(f_08874C14, projectile, FIGHTER(faces[1]));
    RETURN(met);
}

/* The frame's hit pass. Unless hits are off, every fighter forgets the hit it took last frame. Then,
   unless the fight is paused or any fighter has +237 set: the boxes, the fighters' attacks and
   clashes, both projectile lists, and 0x08872950. */
SFA_FUNC(08870750, hit_pass) {
    if (S8(BATTLE + B_NO_HITS) != 0) return;
    for (uint32_t n = 0; n < 4; n++) {
        gaddr fighter = *W(FIGHTERS + 4 * n);
        *W(fighter + F_HIT_TAKEN) = 0;
        *W(fighter + F_HIT_BY) = 0;
        *B(fighter + 661) = 0;
    }
    if ((S8(BATTLE + 14) & 0x80) || (S8(BATTLE + B_PAUSED) & 0x80)) return;
    if ((S8(FIGHTER(0) + 237) | S8(FIGHTER(1) + 237) | S8(FIGHTER(2) + 237) | S8(FIGHTER(3) + 237)) != 0) return;
    for (int n = 0; n < 4; n++) CALL1(f_08873D30, FIGHTER(n));
    CALL0(f_08874224);
    CALL4(f_08874E6C, FIGHTER(0), FIGHTER(1), FIGHTER(2), FIGHTER(3));
    CALL0(f_08873EA8);
    CALL0(f_08873FC8);
    CALL0(f_08872950);
}

/* (projectile): a projectile's frame. Unless the fight is held (+37 / +78): one whose hit meets a
   fighter's hit ends (state 2); else it moves by its speed, the speed by its acceleration, and it
   ends below its floor. Its frame's routines run either way. */
SFA_FUNC(08980964, projectile_fly) {
    gaddr projectile = ARG(0);
    if ((S8(BATTLE + B_37) | S8(BATTLE + B_NO_HITS)) == 0) {
        if (CALL1(f_08874AA0, projectile) != 0) *B(projectile + F_STATE) = 2;
        else {
            uint32_t speed_x = *W(projectile + 96), speed_y = *W(projectile + 100);
            *W(projectile + 16) += speed_x;
            *W(projectile + 20) += speed_y;
            *W(projectile + 96) = speed_x + *W(projectile + 104);
            *W(projectile + 100) = speed_y + *W(projectile + 108);
            if (S16(projectile + 22) < S16(projectile + F_FLOOR)) *B(projectile + F_STATE) = 2;
        }
        CALL1(f_088768F0, projectile);
        CALL1(f_08821384, projectile);
    }
    CALL1(f_08821424, projectile);
}


void f_088765C0(Cpu *c);

/* A call made inside a frame of its own: the frame (size bytes, ra kept at ra_at) opened, fn called
 * (returning to back) and the frame closed. */
static void framed_call(Cpu *c, uint32_t size, uint32_t ra_at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + ra_at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + ra_at);
    c->r[29] += size;
}

/* (obj, mask): the count by mask (0x088765C0). */
SFA_FUNC(08980A50, count_by_mask_d) { framed_call(c, 0x20, 16, f_088765C0, 0x08980A60u); }



void f_08876678(Cpu *c);
void f_08876744(Cpu *c);

/* A call to fn in a fresh frame of `size` bytes keeping ra at `at`. */
static void framed_call_tails536(Cpu *c, uint32_t size, uint32_t at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + at);
    c->r[29] += size;
}

SFA_FUNC(08980A6C, call_76678_d) { framed_call_tails536(c, 0x20, 16, f_08876678, 0x08980A7Cu); }

SFA_FUNC(08980A88, call_76744_d) { framed_call_tails536(c, 0x20, 16, f_08876744, 0x08980A98u); }

