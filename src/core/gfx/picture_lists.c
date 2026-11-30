/* The lists of pictures a screen loads, given to the library together (0x089E0A74 takes a list and
 * whether its entries are given back first). Each screen's set is named by its lists' addresses.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_089E0A74(Cpu *c);   /* (list, first): the list's records loaded, its entries given back first when first is set */

/* (list, first) */
static void load(Cpu *c, gaddr list, uint32_t first) { CALL2(f_089E0A74, list, first); }

/* From the mode menu and the link's screens: 0x08A05524 (its entries given back first), 0x08A05040 and 0x08A05050. */
SFA_FUNC(088157A0, lists_5524_5040_5050) {
    load(c, 0x08A05524u, 1);
    load(c, 0x08A05040u, 0);
    load(c, 0x08A05050u, 0);
}

/* 0x09358408 (its entries given back first) and 0x08A054C0. */
SFA_FUNC(088157E4, lists_8408_54c0) {
    load(c, 0x09358408u, 1);
    load(c, 0x08A054C0u, 0);
}

/* The stage's lists (from the stage's setup, stage/setup.c): 0x08A053CC (its entries given back first)
   and 0x08A051B4. */
SFA_FUNC(08815818, lists_stage) {
    load(c, 0x08A053CCu, 1);
    load(c, 0x08A051B4u, 0);
}

/* The ending's lists (from the fight's end, task/fight.c): 0x08A053CC (its entries given back first)
   and 0x08A05070. */
SFA_FUNC(08815870, lists_ending) {
    load(c, 0x08A053CCu, 1);
    load(c, 0x08A05070u, 0);
}
