/* The fight's six queued pictures.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_0880C308(Cpu *c);   /* (picture): draws one */

#define GAME        0x08E75910u
#define G_SECOND    145           /* the second set is the one in use */
#define QUEUED      0x092E29A8u   /* six flags, then from +8 six pictures */
#define QUEUED_2    0x092E29D0u   /* the second set, 40 bytes on */

/* (): draws the pictures that are queued, the last first. */
SFA_FUNC(0880BEEC, queued_six_draw) {
    gaddr set = S8(GAME + G_SECOND) != 0 ? QUEUED_2 : QUEUED;
    for (int i = 5; i >= 0; i--)
        if (*B(set + (uint32_t)i) != 0) CALL1(f_0880C308, *W(set + 8 + 4 * (uint32_t)i));
}
