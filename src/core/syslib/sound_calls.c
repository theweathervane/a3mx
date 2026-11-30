/* The game's own doors to the sound thread (the library's 0x089E6484 ... 0x089E6550): its flag's bits
 * and its tempo. Each passes straight through; what the library gives back is the answer.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_089E6550(Cpu *c);   /* (n): the tempo's other way */
void f_089E6500(Cpu *c);   /* (): the flag's bit 0x10 set */
void f_089E6528(Cpu *c);   /* (): the flag's bit 0x10 cleared */
void f_089E6484(Cpu *c);   /* (): the flag's bit 8 set */

/* (n): the tempo's other way, with n cut to 16 bits. */
SFA_FUNC(08809BC8, sound_tempo_other_set) { ARG(0) &= 0xFFFF; f_089E6550(c); }

/* The sound thread's bit 0x10 set and cleared. */
SFA_FUNC(08809FE8, sound_flag_10_on) { f_089E6500(c); }
SFA_FUNC(0880A004, sound_flag_10_off) { f_089E6528(c); }

/* The sound thread's bit 8 set. Returns 0. */
SFA_FUNC(08809FC8, sound_flag_8_on) { f_089E6484(c); RETURN(0); }
