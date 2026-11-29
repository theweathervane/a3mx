/* Two linked objects stepped together (a and b): a's step (+8) picks a handler from a table, unless
 * the link is being reset (a's +38 = 1) or held (+39).
 *
 * What the pair is has not been pinned down yet; offsets stay numbers until something shows what
 * they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void rt_call_indirect(Cpu *c, uint32_t addr);

void f_088249A0(Cpu *c);
void f_08821F58(Cpu *c);   /* (a, b, -1): the pair reset */

#define A_STEP        8             /* u16 */
#define A_RESET       38
#define A_HELD        39
#define A_72          72
#define B_14          14
#define B_15          15

/* (a, b): the link reset: a's +38 and +72 and b's +14 to -1, b's +15 cleared, then the pair reset. */
SFA_FUNC(088249A0, link_reset) {
    gaddr a = ARG(0), b = ARG(1);
    *B(a + A_RESET) = 0xFF; *B(b + B_14) = 0xFF; *B(a + A_72) = 0xFF;
    *B(b + B_15) = 0;
    CALL3(f_08821F58, a, b, 0xFFFFFFFFu);
}

/* A link step through a table of handlers. */
static void link_step(Cpu *c, gaddr table) {
    gaddr a = ARG(0), b = ARG(1);
    if (S8(a + A_RESET) == 1) { CALL2(f_088249A0, a, b); return; }
    if (S8(a + A_HELD) != 0) return;
    gaddr handler = *W(table + ((uint32_t)*H(a + A_STEP) << 2));
    ARG(0) = a; ARG(1) = b; ARG(2) = b; ARG(3) = handler;
    rt_call_indirect(c, handler);
}

/* (a, b) */
SFA_FUNC(0882538C, link_step_e218) { link_step(c, 0x08A0E218u); }
SFA_FUNC(08826ADC, link_step_e284) { link_step(c, 0x08A0E284u); }
