/* The library's two callback tables, filled from its own lists: 128 records, sixteen numbers, and one
 * entry looked up by its place.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_089E5A00(Cpu *c);   /* (word): entered in the second table */
void f_089E5804(Cpu *c);   /* (n): entered in the first table */

#define RECORDS_128    0x08D52380u   /* 128 records of 0x148 bytes: +24 the word */
#define ENTRIES_16     0x08AD3AF8u   /* sixteen entries of 0x14 bytes */
#define ENTRIES_8      0x08AD3C38u   /* eight entries of 0x18 bytes: +16 the word */

/* The 128 records each entered in the second table by their +24. Returns 0. (The PSP code keeps its
   counters on its stack; they are not kept here.) */
SFA_FUNC(089E1F78, enter_records_128) {
    for (uint32_t i = 0; i < 128; i++) {
        uint32_t word = *W(RECORDS_128 + i * 0x148 + 24);
        ARG(1) = word; ARG(0) = word; f_089E5A00(c);
    }
    RETURN(0);
}

/* The numbers 0 to 15 each entered in the first table. Returns 0. */
SFA_FUNC(089E2004, enter_sixteen) {
    for (uint32_t i = 0; i < 16; i++) { ARG(0) = i; f_089E5804(c); }
    RETURN(0);
}

/* (entry): one of the sixteen entries entered in the first table by its number. Returns 0. */
SFA_FUNC(089E22E8, enter_by_number) {
    gaddr entry = ARG(0);
    for (uint32_t i = 0; i < 16; i++)
        if (ENTRIES_16 + i * 0x14 == entry) { ARG(0) = i; f_089E5804(c); break; }
    RETURN(0);
}

/* (entry): one of the eight entries entered in the second table by its +16. Returns 0. */
SFA_FUNC(089E2590, enter_by_word) {
    gaddr entry = ARG(0);
    for (uint32_t i = 0; i < 8; i++) {
        gaddr at = ENTRIES_8 + i * 0x18;
        if (at == entry) { ARG(1) = at; ARG(0) = *W(at + 16); f_089E5A00(c); break; }
    }
    RETURN(0);
}

#define CALLBACK_FLAGS 0x092D9EECu  /* two bytes; they sit in the fourth word of the loader's palette
                                       row by heap (heap_palettes_at(3), select/slot_tables.h) */

/* Both callback tables entered afresh and the two flag bytes cleared. */
SFA_FUNC(088099D4, callbacks_reset) {
    f_089E1F78(c);
    f_089E2004(c);
    *B(CALLBACK_FLAGS) = 0;
    *B(CALLBACK_FLAGS + 1) = 0;
}
