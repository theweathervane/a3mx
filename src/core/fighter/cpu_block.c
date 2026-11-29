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
