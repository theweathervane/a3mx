/* The computer's blocking: is there something coming that it should block?
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08876F44(Cpu *c);   /* (fighter, other, other): the check for an attack that is not in reach */
void f_08876F78(Cpu *c); void f_08876EA0(Cpu *c);

#define F_LIVE      0
#define F_FACING    11
#define F_X         18            /* s16 */
#define F_AIRBORNE  73
#define F_OPPONENT  92
#define F_SIDE      121
#define F_136       136           /* s8: below zero, a projectile that is spent */
#define F_ATTACKING 235
#define F_307       307           /* bit 7: an attack not to block */
#define F_502       502           /* an attack always to block */
#define PROJECTILES_A 0x0950FFB0u /* two lists of twelve objects, 0x168 bytes each */
#define PROJECTILES_B 0x09511090u
#define PROJECTILE_REACH 80
#define F_SCRIPT    28            /* the animation script: 10 bytes a frame (+1 flags, +6 the step to the next, +8 its data) */
#define F_HITS      224           /* hit records, 32 bytes each: +0 the reach */
#define F_FRAMES    416           /* +16: the frames' data, 12 bytes each (+1 the frame's hit record) */
#define F_551       551

#define REACH       96            /* how close the hit must come, either side */

/* (fighter, other): whether the other's coming attack would reach the fighter. Its animation is
   followed from the current frame to the first with a hit; if that hit's reach comes within 96 of
   the fighter, the answer is whether the other's +551 is clear. A hit further off, or a frame
   flagged 0xC0 before any hit, leaves it to the other check. */
SFA_FUNC(08876F78, attack_reach_check) {
    gaddr fighter = ARG(0), other = ARG(1);
    gaddr frames = *W(*W(other + F_FRAMES) + 16);
    for (gaddr step = *W(other + F_SCRIPT); ; step += (uint32_t)(S16(step + 6) * 10)) {
        uint32_t hit = *B(frames + *H(step + 8) * 12u + 1);
        if (hit != 0) {
            int32_t reach = S16(*W(other + F_HITS) + (hit << 5));
            if (*B(other + F_FACING) != 0) reach = -reach;
            uint32_t gap = ((uint32_t)reach + (uint32_t)S16(other + F_X) - (uint32_t)S16(fighter + F_X) + REACH) & 0xFFFF;
            if (gap <= 2 * REACH) RETURN(S8(other + F_551) == 0);
            else RETURN(CALL3(f_08876F44, fighter, other, other));
            return;
        }
        if (S8(step + 1) & 0xC0) { RETURN(CALL3(f_08876F44, fighter, other, other)); return; }
    }
}

/* (fighter, other): whether the other's attack is one to block. Never when the fighter is in the
   air and the other on the ground; always when the other's attack has +502; never for one with
   +307 bit 7, or when the other is not attacking; otherwise, whether it would reach. */
SFA_FUNC(08876EA0, attack_to_block) {
    gaddr fighter = ARG(0), other = ARG(1);
    if (S8(fighter + F_AIRBORNE) != 0 && S8(other + F_AIRBORNE) == 0) { RETURN(0); return; }
    if (S8(other + F_502) != 0) { RETURN(1); return; }
    if (*B(other + F_307) & 0x80) { RETURN(0); return; }
    if (S8(other + F_ATTACKING) == 0) { RETURN(0); return; }
    RETURN(CALL3(f_08876F78, fighter, other, other));
}

/* (fighter): whether there is something to block: a live projectile of the other side within 80 of
   the fighter, in either list; else the opponent's attack. */
SFA_FUNC(08876C50, something_to_block) {
    gaddr fighter = ARG(0);
    int side = S8(fighter + F_SIDE), x = S16(fighter + F_X);
    static const gaddr LISTS[2] = { PROJECTILES_A, PROJECTILES_B };
    for (int l = 0; l < 2; l++) {
        for (uint32_t i = 0; i < 12; i++) {
            gaddr projectile = LISTS[l] + i * 0x168;
            if (*B(projectile + F_LIVE) != 1 || S8(projectile + F_136) < 0 || S8(projectile + F_SIDE) == side) continue;
            if ((((uint32_t)S16(projectile + F_X) - (uint32_t)x + PROJECTILE_REACH) & 0xFFFF) < 2 * PROJECTILE_REACH) {
                RETURN(1);
                return;
            }
        }
    }
    RETURN(CALL2(f_08876EA0, fighter, *W(fighter + F_OPPONENT)));
}


void f_08876EA0(Cpu *c);

/* Whether one of the 12 objects from base (0x168 apart) is live (+0 1, +136 not negative), on the other
 * side (+121) and within 80 across. */
static int near_foe_in(Cpu *c, uint32_t base) {
    c->r[6] = base;
    for (c->r[18] = 0; (int32_t)c->r[18] < 12; c->r[6] += 0x168) {
        c->r[7] = *B(c->r[6]);
        if (c->r[7] == c->r[17] && S8(c->r[6] + 136) >= 0 && (uint32_t)S8(c->r[6] + 121) != c->r[5]) {
            c->r[7] = (((uint32_t)S16(c->r[6] + 18) - ARG(0) + 0x50) & 0xFFFF);
            c->r[7] = (int32_t)c->r[7] < 160;
            if (c->r[7] != 0) return 1;
        }
        c->r[18] += 1;
        c->r[7] = (int32_t)c->r[18] < 12;
    }
    return 0;
}

/* (fighter): r2 1 when a foe object of either list (0x0950FFB0, 0x09511090) is within 80 across, or one
 * of its four +263 checks of 0x08A17F88 takes by 0x08876EA0; else 0 (s0..s3 and ra kept at +16, 0x30
 * frame). */
SFA_FUNC(08876D3C, foe_near_check) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 121);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0;
    c->r[17] = 1;
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    int hit = near_foe_in(c, 0x0950FFB0u) || near_foe_in(c, 0x09511090u);
    if (!hit) {
        c->r[19] = 0x08A17F88u;
        for (c->r[18] = 0; (int32_t)c->r[18] < 4; c->r[19] += 4) {
            ARG(0) = (uint32_t)S8(c->r[16] + 263);
            c->r[5] = c->r[17] << (c->r[18] & 31);
            ARG(0) &= c->r[5];
            if (ARG(0) != 0) {
                c->r[5] = *W(c->r[19]);
                ARG(0) = c->r[16]; f_08876EA0(c);
                if (c->r[2] != 0) { hit = 1; break; }
            }
            c->r[18] += 1;
            ARG(0) = (int32_t)c->r[18] < 4;
        }
    }
    c->r[2] = hit ? c->r[17] : 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

#include "../object/step.h"

void f_0886163C(Cpu *c);

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): blocking: step 1 / 0 / 6 / 0; crouching (+696, step 2, move 0x18) when the opponent is in
   the fight and crouched (+310 / +696), else move 0x15; the block flags +480 / +481 = 1, +482 = 6, +483
   cleared. */
SFA_FUNC(0887709C, move_block_start) {
    gaddr o = ARG(0); uint32_t ra;
    *B(o + 4) = 1; *B(o + 6) = 6; *B(o + 7) = 0;
    gaddr opp = *W(o + 92);
    *B(o + 5) = 0;
    int32_t out = S8(opp + 73);
    frame_in(c, &ra);
    uint32_t crouch = 0, n = 0x15;
    if (out == 0 && (S8(opp + 310) != 0 || S8(opp + 696) != 0)) { crouch = 1; *B(o + 7) = 2; n = 0x18; }
    *B(o + 696) = (uint8_t)crouch;
    *B(o + 481) = 1; *B(o + 480) = 1; *B(o + 482) = 6; *B(o + 483) = 0;
    call2(c, o, n, f_0886163C, 0x08877120u);
    frame_out(c, ra);
}
