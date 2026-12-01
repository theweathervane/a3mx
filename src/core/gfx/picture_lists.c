/* The lists of pictures a screen loads, given to the library together (0x089E0A74 takes a list and
 * whether its entries are given back first). Each screen's set is named by its lists' addresses.
 */
#include "../decomp.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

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

/* ---- the fighters matched to three characters' picture heaps ---- */

#define BATTLE_PL      0x092E1228u   /* +56 s16: the line-up */
#define HEAP_BY_SIDE   0x092E89E8u   /* u32 by side: the heap its pictures come from */
#define HEAP_BY_SLOT   0x09358BD0u   /* u32 by the line-up's place */

void f_08812FD4(Cpu *c);   /* (fighter): the character it shows */

/* (list): the line-up's fighters (0: 1 and 2; 1: 1, 3, 4; 2: 2, 3, 4; 3: 1, 2, 3) matched to the list's
   three characters (s16 each): for each heap in turn, every fighter not yet taken that shows its
   character takes that heap's pictures, tiles and palettes in its side's lists, and the heap's number.
   Gives the fighters taken (bit by place) with 0x10 / 0x100 / 0x1000 for the heaps that matched. */
SFA_FUNC(088158A4, fighters_by_character_list) {
    static const uint32_t LINEUPS[4][3] = { { 0, 1, 0 }, { 0, 2, 3 }, { 1, 2, 3 }, { 0, 1, 2 } };
    static const uint32_t HEAP_MARK[3] = { 0x10, 0x100, 0x1000 };
    gaddr list = ARG(0);
    int32_t lineup = S16(BATTLE_PL + 56);
    int32_t n = lineup == 0 ? 2 : 3;
    gaddr fighters[3] = { 0, 0, 0 };
    if (lineup >= 0 && lineup <= 3)
        for (int32_t i = 0; i < n; i++) fighters[i] = fighter_at(LINEUPS[lineup][i]);
    uint32_t taken = 0;
    for (uint32_t heap = 0; heap < 3; heap++) {
        int32_t want = S16(list + heap * 2);
        for (int32_t i = 0; i < n; i++) {
            ARG(0) = fighters[i]; f_08812FD4(c);
            if ((uint32_t)want != c->r[2]) continue;
            uint32_t bit = 1u << i;
            if (taken & bit) continue;
            uint32_t side = (uint32_t)(int32_t)S8(fighters[i] + 337);
            *W(list_pictures_at(side)) = *W(heap_pictures_at(heap));
            *W(list_tiles_at(side)) = *W(heap_tiles_at(heap));
            *W(list_palettes_at(side)) = *W(heap_palettes_at(heap));
            *W(HEAP_BY_SIDE + side * 4) = heap;
            taken = ((taken | bit) | HEAP_MARK[heap]) & 0xFFFF;
            *W(HEAP_BY_SLOT + (uint32_t)i * 4) = heap;
        }
    }
    RETURN(taken);
}


void f_089E0A74(Cpu *c);

/* The library routine 0x089E0A74 on the record at 0x08A054C8, with 1. */
SFA_FUNC(0881584C, record_54c8_on) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 0x08A054C8u; ARG(1) = 1;
    f_089E0A74(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

