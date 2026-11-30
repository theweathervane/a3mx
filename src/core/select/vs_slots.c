/* The VS screen's fighters in their select slots: the slots' pictures, the wait for the loader, the
 * slots' characters copied back, and the fighters' colours.
 *
 * Every read of the per-character slot tables goes through select/slot_tables.h.
 */
#include "../decomp.h"
#include "../guest_mem.h"
#include "slot_tables.h"

void f_08815D60(Cpu *c);   /* fighters_select_slots */
void f_088054F0(Cpu *c);   /* (n): a frame passes */
void f_088158A4(Cpu *c);   /* (slot characters): fighters_by_character_list */
void f_0881304C(Cpu *c);   /* (player 1, player 2, 0): the fighters' colours */

#define FILE_DONE      0x08E76068u   /* +4: the file read is done */
#define PLAYER(n)      (0x092E3EA0u + (uint32_t)(n) * 0x498u)

/* The VS fighters' slots: fighters_select_slots, a wait for the loader, the slots' characters copied
   back into the live list, fighters_by_character_list on it and both fighters' colours. */
SFA_FUNC(08813268, vs_fighters_slots) {
    f_08815D60(c);
    while (*B(FILE_DONE + 4) == 0) { ARG(0) = 1; f_088054F0(c); }
    for (uint32_t slot = 0; slot < SELECT_SLOTS; slot++)
        *H(slot_character_live_at(slot)) = (uint16_t)S16(slot_character_at(slot));
    ARG(0) = slot_character_live_at(0); f_088158A4(c);
    ARG(0) = PLAYER(0); ARG(1) = PLAYER(1); ARG(2) = 0; f_0881304C(c);
}
