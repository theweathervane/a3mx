/* The computer's blocking: is there something coming that it should block?
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08876F44(Cpu *c);   /* (fighter, other, other): the check for an attack that is not in reach */

#define F_FACING    11
#define F_X         18            /* s16 */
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
