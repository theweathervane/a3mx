/* A fighter's second set of inputs, kept in a part of its own (+0x3A0): the stick and buttons that
 * part answers to, for the characters whose moves read it.
 *
 * A player's come from the pad (0x08863A9C); the computer's from the part's +30 / +31, when its
 * button table says one is pressed.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void rt_call_indirect(Cpu *c, uint32_t addr);

void f_08939A98(Cpu *c); void f_08939A44(Cpu *c);
void f_08863A9C(Cpu *c);   /* (fighter, out): a player's stick and buttons, two bytes into out */

#define PART           0x3A0
#define P_CPU_STICK    30            /* two bytes */
#define P_READ         32

#define F_KICK         193
#define F_STRENGTH     194
#define F_78           78
#define F_CPU_BUTTONS  290           /* u16 */
#define F_IS_CPU       373
#define F_PRESSED      760           /* u16 */

#define CPU_BUTTON_CHECKS 0x08A70A00u /* by the low four bits of the computer's buttons */

/* (fighter): whether the computer presses one of the part's buttons, by its button table. */
SFA_FUNC(08939A98, cpu_buttons_tab) {
    gaddr fighter = ARG(0);
    gaddr check = *W(CPU_BUTTON_CHECKS + ((*H(fighter + F_CPU_BUTTONS) & 0xF) << 2));
    ARG(1) = check; ARG(2) = CPU_BUTTON_CHECKS;
    rt_call_indirect(c, check);
}

/* (fighter): the punch buttons pressed: a player's from the pad, the computer's from its table. */
SFA_FUNC(08938718, buttons_456) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) == 0) { RETURN(*H(fighter + F_PRESSED) & 0x70); return; }
    RETURN(CALL1(f_08939A98, fighter) & 0xFFFF);
}

/* (fighter): the part's stick and buttons as two bytes (the low half of the answer), read through
   a buffer on the stack as the PSP code does, so the high half is what the stack held. */
SFA_FUNC(08939A44, part_stick) {
    gaddr fighter = ARG(0), part = fighter + PART;
    c->r[29] -= 0x20;
    gaddr buffer = c->r[29] + 16;
    *B(part + P_READ) = 0xFF;
    if (S8(fighter + F_IS_CPU) == 0) {
        CALL2(f_08863A9C, fighter, buffer);
    } else {
        *B(buffer) = (uint8_t)S8(part + P_CPU_STICK);
        *B(buffer + 1) = (uint8_t)S8(part + P_CPU_STICK + 1);
    }
    uint32_t stick = *W(buffer);
    c->r[29] += 0x20;
    RETURN(stick);
}

/* The part's stick, when there is something to read: the computer's when it presses one of its
   buttons, a player's when one of `buttons` is pressed. 1 with the stick read. */
static int read_part_stick(Cpu *c, gaddr fighter, uint32_t buttons, uint16_t *stick) {
    if (S8(fighter + F_IS_CPU) != 0) {
        if (CALL1(f_08939A98, fighter) == 0) return 0;
    } else if ((*H(fighter + F_PRESSED) & buttons) == 0) return 0;
    *stick = (uint16_t)CALL1(f_08939A44, fighter);
    return 1;
}

/* (fighter): the part's stick into +78 (on any of the six buttons). */
SFA_FUNC(08935F04, part_stick_78) {
    gaddr fighter = ARG(0);
    uint16_t stick;
    if (read_part_stick(c, fighter, 0x3F0, &stick)) *B(fighter + F_78) = (uint8_t)stick;
}

/* (fighter): the part's stick as the attack's strength and its kick flag (on any of the six). */
SFA_FUNC(08936470, part_stick_strength) {
    gaddr fighter = ARG(0);
    uint16_t stick;
    if (!read_part_stick(c, fighter, 0x3F0, &stick)) return;
    *B(fighter + F_STRENGTH) = (uint8_t)stick;
    *B(fighter + F_KICK) = (uint8_t)(stick >> 8);
}

/* (fighter): the part's stick into +78 and the part marked read (on the punches). */
SFA_FUNC(08938D40, part_stick_78p) {
    gaddr fighter = ARG(0);
    uint16_t stick;
    if (!read_part_stick(c, fighter, 0x70, &stick)) return;
    *B(fighter + F_78) = (uint8_t)stick;
    *B(fighter + PART + P_READ) = 1;
}
