/* The game's own heap: a block of system memory handed out from the front, never given back.
 *
 * heap_grow is kept as the PSP code runs it: its first call goes on into 0x08804660 with its frame
 * and saved registers still in place (that routine asks the system for the block and finishes), so the
 * registers it leaves are part of how it works.
 */
#include "../decomp.h"
#include "frames.h"
#include "../guest_mem.h"

void f_08804660(Cpu *c);   /* heap_grow's other part: the system's block asked for, then the rest */

#define HEAP_NEXT      0x08AD8FC0u   /* the next free place */
#define HEAP_START     0x08AD8FC4u   /* 0 until the block is had */
#define HEAP_END       0x08AD8FC8u
#define HEAP_KB        0x08A02DE0u   /* the block's size in KB, 0 for 64 KB */

/* (n): n more bytes of the heap: where they start, or -1 when the heap does not reach. The first call
   (no block yet) goes on into 0x08804660 with the block's size in s1. */
SFA_FUNC(08804618, heap_grow) {
    uint32_t n = ARG(0);
    frame_alloc(c, 0x10);
    gaddr frame = frame_at(c, 0);
    *W(frame) = get_s(c, 0); set_s(c, 0, 0x08AE0000u);
    set_reg(c, R_V1, *W(HEAP_START));
    *W(frame + 8) = get_s(c, 2); set_s(c, 2, n);
    *W(frame + 12) = return_address(c);
    *W(frame + 4) = get_s(c, 1);
    if (get_reg(c, R_V1) == 0) {
        set_reg(c, R_V1, 0x08A00000u);
        ARG(0) = HEAP_KB;
        RETURN(*W(HEAP_KB));
        set_s(c, 1, RESULT != 0 ? RESULT << 10 : 0x10000);
        if (get_s(c, 1) != 0) {
            RETURN(0x08A00000u);
            f_08804660(c);   /* it finishes this call: the frame above is its */
            return;
        }
    }
    uint32_t start = *W(HEAP_START);
    RETURN(0xFFFFFFFFu);
    if (start != 0) {
        ARG(2) = 0x08AE0000u;
        uint32_t next = *W(HEAP_NEXT), after = next + n;
        ARG(1) = next; ARG(0) = after;
        set_reg(c, R_T0, after < start);
        if (after >= start) {
            set_reg(c, R_T3, 0x08AE0000u);
            set_reg(c, R_T2, *W(HEAP_END));
            set_reg(c, R_T1, get_reg(c, R_T2) < after);
            if (get_reg(c, R_T1) == 0) { RETURN(next); *W(HEAP_NEXT) = after; }
        }
    }
    set_return_address(c, *W(frame + 12)); set_s(c, 2, *W(frame + 8)); set_s(c, 1, *W(frame + 4)); set_s(c, 0, *W(frame));
    frame_free(c, 0x10);
}
