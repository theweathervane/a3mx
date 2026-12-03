/* The game's own string and memory routines (from the compiler's C library, linked into BOOT.BIN).
 *
 * They are called from everywhere, so they are among the first functions decompiled. Each one keeps
 * the original's exact behaviour, including the cases a host C library leaves undefined:
 *   - copies run forwards one byte at a time, so an overlapping copy gives what the PSP gave;
 *   - strcmp compares bytes as unsigned and returns their difference, not just the sign.
 */
#include "../decomp.h"
#include "frames.h"

static gaddr copy_bytes(gaddr dst, gaddr src, uint32_t count) {
    uint8_t *to = guest_ptr(dst);
    const uint8_t *from = guest_ptr(src);
    for (uint32_t i = 0; i < count; i++) to[i] = from[i];
    return dst;
}

static gaddr fill_bytes(gaddr dst, uint8_t value, uint32_t count) {
    uint8_t *to = guest_ptr(dst);
    for (uint32_t i = 0; i < count; i++) to[i] = value;
    return dst;
}

static int32_t compare_strings(gaddr a, gaddr b) {
    const uint8_t *s = guest_ptr(a), *t = guest_ptr(b);
    while (*s != 0 && *s == *t) { s++; t++; }
    return (int32_t)*s - (int32_t)*t;
}

static gaddr copy_string(gaddr dst, gaddr src) {
    uint8_t *to = guest_ptr(dst);
    const uint8_t *from = guest_ptr(src);
    do { *to++ = *from; } while (*from++ != 0);
    return dst;
}

static uint32_t string_length(gaddr s) {
    const uint8_t *p = guest_ptr(s);
    uint32_t n = 0;
    while (p[n] != 0) n++;
    return n;
}

/* void *memcpy(void *dst, const void *src, size_t n) */
SFA_FUNC(089F3430, game_memcpy) { RETURN(copy_bytes(ARG(0), ARG(1), ARG(2))); }

/* void *memset(void *dst, int value, size_t n) */
SFA_FUNC(089F3470, game_memset) { RETURN(fill_bytes(ARG(0), (uint8_t)ARG(1), ARG(2))); }

/* int strcmp(const char *a, const char *b) */
SFA_FUNC(089F34A4, game_strcmp) { RETURN(compare_strings(ARG(0), ARG(1))); }

/* char *strcpy(char *dst, const char *src) */
SFA_FUNC(089F34D8, game_strcpy) { RETURN(copy_string(ARG(0), ARG(1))); }

/* size_t strlen(const char *s) */
SFA_FUNC(089F351C, game_strlen) { RETURN(string_length(ARG(0))); }

/* ---------------------------------------------------------------- more of string.h */

static int32_t compare_bytes(gaddr a, gaddr b, uint32_t count) {
    const uint8_t *s = guest_ptr(a), *t = guest_ptr(b);
    for (uint32_t i = 0; i < count; i++)
        if (s[i] != t[i]) return (int32_t)s[i] - (int32_t)t[i];
    return 0;
}

/* Copies up to count bytes, stopping after the terminator, then pads with zeros to count bytes. */
static gaddr copy_string_n(gaddr dst, gaddr src, uint32_t count) {
    uint8_t *to = guest_ptr(dst);
    const uint8_t *from = guest_ptr(src);
    while (count != 0) {
        count--;
        if ((*to++ = *from++) == 0) break;
    }
    while (count != 0) { *to++ = 0; count--; }
    return dst;
}

/* int memcmp(const void *a, const void *b, size_t n) */
SFA_FUNC(089F33E4, game_memcmp) { RETURN(compare_bytes(ARG(0), ARG(1), ARG(2))); }

/* char *strncpy(char *dst, const char *src, size_t n) */
SFA_FUNC(089F3540, game_strncpy) { RETURN(copy_string_n(ARG(0), ARG(1), ARG(2))); }

#include "../guest_mem.h"
#define SOUND 0x08E69200u

void f_0880A028(Cpu *c);
void f_0880A0B4(Cpu *c);
void f_089E6130(Cpu *c);
void f_089E6628(Cpu *c);
void f_089E68A4(Cpu *c);
void f_089F34A4(Cpu *c);
void f_089F351C(Cpu *c);
void hle_sceKernelExitDeleteThread(Cpu *c);
void f_0880986C(Cpu *c); void f_089E6288(Cpu *c); void f_089F8E84(Cpu *c);





/* (r, to, s, n, state): one character is read from the string s (of n bytes) to the halfword at
   `to` (a place in the frame when 0), in the encoding the locale at r's +52 names. Returns the
   bytes used, 0 for the string's end or no string, -1 for what is not a character.
     none, a name under two letters, or any name not below: each byte is a character.
     "C-SJIS": a first byte of 0x81..0x9F or 0xE0..0xEF takes a second of 0x40..0x7E or
       0x80..0xFC; anything else is one byte.
     "C-EUCJP": a first byte of 0xA1..0xFE takes a second of the same; anything else is one byte.
     "C-JIS": the bytes go through the two tables at 0x08AD8C80 (what to do) and 0x08AD8AD0 (the
       state after), nine kinds of byte for each of the states, from the state `state` points
       at; with no string that state is cleared and 1 returned.
   A 0x30 frame keeping s0..s5. */
SFA_FUNC(089F8E84, mbtowc_reent) {
    uint32_t t0 = get_reg(c, R_T0);
    uint32_t sv[7];
    for (int i = 0; i < 6; i++) sv[i] = c->r[16 + i];
    sv[6] = return_address(c);
    frame_alloc(c, 0x30);
    gaddr sp = frame_at(c, 0);
    *W(sp + 20) = sv[0]; *W(sp + 24) = sv[1]; *W(sp + 28) = sv[2]; *W(sp + 32) = sv[3];
    *W(sp + 36) = sv[4]; *W(sp + 40) = sv[5];
    gaddr r = ARG(0), to = ARG(1), s = ARG(2), state = t0;
    uint32_t n = ARG(3);
    set_s(c, 5, s); set_s(c, 0, r); set_s(c, 1, to); set_s(c, 2, s); set_s(c, 3, n); set_s(c, 4, state);
    *W(sp + 44) = sv[6];
    if (to == 0) { to = sp + 0x10; set_s(c, 1, to); }
    uint32_t answer;
    do {
        if (s != 0 && n == 0) { answer = 0xFFFFFFFFu; break; }
        gaddr locale = *W(r + 52);
        ARG(0) = locale;
        int plain = locale == 0;
        if (!plain) {
            f_089F351C(c);
            t0 = get_reg(c, R_T0);
            ARG(0) = (int32_t)RESULT < 2;
            ARG(1) = 0x08A00000u;
            plain = (int32_t)RESULT < 2;
        }
        if (!plain) {
            ARG(0) = *W(r + 52); ARG(1) = 0x08A02D70u;
            f_089F34A4(c);
            t0 = get_reg(c, R_T0);
            ARG(1) = 0x08A00000u;
            if (RESULT == 0) {
                if (s == 0) { answer = 0; break; }
                int32_t ch = *B(s);
                ARG(0) = (uint32_t)ch;
                if ((ch >= 129 && ch < 160) || (ch >= 224 && ch < 240)) {
                    int32_t second = *B(s + 1);
                    set_s(c, 5, (uint32_t)second);
                    if (n < 2) { answer = 0xFFFFFFFFu; break; }
                    if ((second >= 64 && second < 127) || (second >= 128 && second < 253)) {
                        ARG(0) = (uint32_t)((ch << 8) + second);
                        *H(to) = (uint16_t)ARG(0);
                        answer = 2;
                    } else answer = 0xFFFFFFFFu;
                    break;
                }
                plain = 1;
            }
        }
        if (!plain) {
            ARG(0) = *W(r + 52); ARG(1) = 0x08A02D78u;
            f_089F34A4(c);
            t0 = get_reg(c, R_T0);
            ARG(1) = 0x08A00000u;
            if (RESULT == 0) {
                if (s == 0) { answer = 0; break; }
                int32_t ch = *B(s);
                ARG(0) = (uint32_t)ch;
                if (ch >= 161 && ch < 255) {
                    int32_t second = *B(s + 1);
                    set_s(c, 5, (uint32_t)second);
                    if (n < 2) { answer = 0xFFFFFFFFu; break; }
                    if (second >= 161 && second < 255) {
                        ARG(0) = (uint32_t)((ch << 8) + second);
                        *H(to) = (uint16_t)ARG(0);
                        answer = 2;
                    } else answer = 0xFFFFFFFFu;
                    break;
                }
                plain = 1;
            }
        }
        if (!plain) {
            ARG(0) = *W(r + 52); ARG(1) = 0x08A02D80u;
            f_089F34A4(c);
            t0 = get_reg(c, R_T0);
            if (RESULT == 0) {
                if (s == 0) { *W(state) = 0; answer = 1; break; }
                uint32_t st = *W(state) == 0 ? 0 : 3;
                uint32_t i = 0;
                gaddr p = s, from = s;
                answer = 0xFFFFFFFFu;
                int done = 0;
                while (!done && i < n) {
                    uint32_t ch = *B(p), kind;
                    switch (ch) {
                    case 0x1B: kind = 0; break;
                    case '$': kind = 1; break;
                    case '(': kind = 2; break;
                    case '@': kind = 3; break;
                    case 'B': kind = 4; break;
                    case 'J': kind = 5; break;
                    case 0: kind = 6; break;
                    default: kind = (ch >= 33 && ch < 127) ? 7 : 8; break;
                    }
                    uint32_t action = *W(0x08AD8C80u + st * 36 + kind * 4);
                    st = *W(0x08AD8AD0u + st * 36 + kind * 4);
                    done = 1;
                    switch (action) {
                    case 0:
                        *W(state) = 0;
                        *H(to) = *B(from);
                        answer = i + 1;
                        break;
                    case 1:
                        *W(state) = 0;
                        *H(to) = (uint16_t)((*B(from) << 8) + *B(from + 1));
                        t0 = get_reg(c, R_T0);
                        answer = i + 1;
                        break;
                    case 2:
                        *W(state) = 1;
                        *H(to) = (uint16_t)((*B(from) << 8) + *B(from + 1));
                        t0 = get_reg(c, R_T0);
                        answer = from - s + 2;
                        break;
                    case 3: case 4:
                        from = p + 1;
                        i++; p++;
                        done = 0;
                        break;
                    case 5:
                        i++; p++;
                        done = 0;
                        break;
                    case 6:
                        *W(state) = 0;
                        *H(to) = 0;
                        answer = i;
                        break;
                    default:
                        answer = 0xFFFFFFFFu;
                        break;
                    }
                }
                break;
            }
        }
        if (s == 0) { answer = 0; break; }
        ARG(0) = *B(s);
        *H(to) = (uint16_t)ARG(0);
        answer = *B(s) != 0;
    } while (0);
    RETURN(answer);
    for (int i = 0; i < 6; i++) c->r[16 + i] = sv[i];
    set_return_address(c, sv[6]); frame_free(c, 0x30);
}


/* Tail of mbtowc: *s4 = 0, 1 returned, s0..s5 and ra restored, the 0x30 frame popped. */
SFA_FUNC(089F9128, mbtowc_one) {
    *W(c->r[20]) = 0;
    RETURN(1);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 20 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}
