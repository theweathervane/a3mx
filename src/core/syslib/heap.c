/* The game's own heap: a block of system memory handed out from the front, never given back.
 *
 * heap_grow is kept as the PSP code runs it: its first call goes on into 0x08804660 with its frame
 * and saved registers still in place (that routine asks the system for the block and finishes), so the
 * registers it leaves are part of how it works.
 */
#include "../decomp.h"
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
    c->r[29] -= 0x10;
    gaddr frame = c->r[29];
    *W(frame) = c->r[16]; c->r[16] = 0x08AE0000u;
    c->r[3] = *W(HEAP_START);
    *W(frame + 8) = c->r[18]; c->r[18] = n;
    *W(frame + 12) = c->r[31];
    *W(frame + 4) = c->r[17];
    if (c->r[3] == 0) {
        c->r[3] = 0x08A00000u;
        ARG(0) = HEAP_KB;
        c->r[2] = *W(HEAP_KB);
        c->r[17] = c->r[2] != 0 ? c->r[2] << 10 : 0x10000;
        if (c->r[17] != 0) {
            c->r[2] = 0x08A00000u;
            f_08804660(c);   /* it finishes this call: the frame above is its */
            return;
        }
    }
    uint32_t start = *W(HEAP_START);
    c->r[2] = 0xFFFFFFFFu;
    if (start != 0) {
        c->r[6] = 0x08AE0000u;
        uint32_t next = *W(HEAP_NEXT), after = next + n;
        ARG(1) = next; ARG(0) = after;
        c->r[8] = after < start;
        if (after >= start) {
            c->r[11] = 0x08AE0000u;
            c->r[10] = *W(HEAP_END);
            c->r[9] = c->r[10] < after;
            if (c->r[9] == 0) { c->r[2] = next; *W(HEAP_NEXT) = after; }
        }
    }
    c->r[31] = *W(frame + 12); c->r[18] = *W(frame + 8); c->r[17] = *W(frame + 4); c->r[16] = *W(frame);
    c->r[29] += 0x10;
}
