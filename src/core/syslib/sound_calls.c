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

/* ---- a sound request by its kind, the sound thread's restart --------------------------------------- */

void f_08809F48(Cpu *c);   /* (n): the entry n names, 0 for none */
void f_089E2480(Cpu *c);   /* (entry, a, b, priority): a record taken */
void f_089E2590(Cpu *c);   /* (entry): its callback entered again */
void f_089E25E8(Cpu *c); void f_089E2644(Cpu *c); void f_089E26A0(Cpu *c);   /* (entry, n, 0) */
void f_089E6458(Cpu *c);   /* the sound thread restarted */

#define SOUND_MISSING  0x0A000001u
#define SOUND_SERIAL   0x092D9EECu   /* u8, 0 - 0x3F: counted on each request done (CALLBACK_FLAGS) */

/* (request): four halves, carried out by the low byte of the first: 1 a record taken by the entry the
   second names, with the third's two bytes and the fourth (the priority); 2 the entry's callback
   entered again; 8, 9, 10 0x089E25E8, 0x089E2644, 0x089E26A0 with the third. SOUND_MISSING for other
   kinds and missing entries (0 for kind 2); done (0), the serial byte counts on. */
SFA_FUNC(08809D78, sound_request_run) {
    gaddr request = ARG(0);
    uint32_t kind = (uint32_t)(int32_t)S16(request) & 0xFF, answer = SOUND_MISSING;
    if (kind == 1 || kind == 2 || (kind >= 8 && kind <= 10)) {
        if (kind == 2) answer = 0;
        ARG(0) = (uint32_t)(int32_t)S16(request + 2); f_08809F48(c);
        gaddr entry = c->r[2];
        ARG(0) = entry;
        if (entry != 0) {
            int32_t third = S16(request + 4);
            if (kind == 1) {
                ARG(1) = (uint32_t)(int32_t)(int8_t)(third >> 8);
                ARG(2) = (uint32_t)(int32_t)(int8_t)third;
                ARG(3) = (uint32_t)(int32_t)(int8_t)S16(request + 6);
                f_089E2480(c);
            } else if (kind == 2) f_089E2590(c);
            else {
                ARG(1) = kind == 10 ? (uint32_t)third : (uint32_t)(int32_t)(int8_t)third; ARG(2) = 0;
                (kind == 8 ? f_089E25E8 : kind == 9 ? f_089E2644 : f_089E26A0)(c);
            }
            answer = c->r[2];
        }
    }
    if (answer == 0) *B(SOUND_SERIAL) = (uint8_t)((*B(SOUND_SERIAL) + 1) & 0x3F);
    RETURN(answer);
}

/* The sound thread's restart behind a 0x10 frame, as the PSP code calls it. */
SFA_FUNC(0887C708, sound_thread_restart_framed) {
    c->r[29] -= 0x10;
    f_089E6458(c);
    c->r[29] += 0x10;
}
