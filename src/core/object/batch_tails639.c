/* Still longer character and object steps no scenario reaches, each written by hand from its translation,
 * the registers each leaves set kept as the PSP code leaves them. Checked with the snapshot test
 * (snaptest.c) where it can run them.
 */
#include "step.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861674(Cpu *c);
void f_0886469C(Cpu *c); void f_0886DB2C(Cpu *c); void f_0886A530(Cpu *c); void f_08862004(Cpu *c);
void f_0886B144(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c); void f_08821424(Cpu *c); void f_0887C614(Cpu *c); void f_08864740(Cpu *c);
void f_088D3EC0(Cpu *c); void f_0886CA2C(Cpu *c);

void f_08863114(Cpu *c); void f_088D3A64(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c);
void f_088D31AC(Cpu *c); void f_08821368(Cpu *c); void f_088D2E04(Cpu *c); void f_089D8C40(Cpu *c);
void f_08821AA8(Cpu *c); void f_08821044(Cpu *c);

void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c); void f_0887C408(Cpu *c);
void f_0882196C(Cpu *c); void f_08822EAC(Cpu *c); void f_0886E294(Cpu *c); void f_0886AE04(Cpu *c);
void f_0886C6EC(Cpu *c); void f_0886D2EC(Cpu *c); void f_08837098(Cpu *c); void f_08863A50(Cpu *c);
void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_08821330(Cpu *c); void f_0886BB1C(Cpu *c);
void f_088768F0(Cpu *c); void f_0887684C(Cpu *c); void f_0887DF88(Cpu *c); void f_088231C8(Cpu *c);
void f_08821A64(Cpu *c); void f_08863114(Cpu *c); void f_0886A6D4(Cpu *c); void f_0887FD2C(Cpu *c);
void f_0880A6CC(Cpu *c); void f_0880AEA8(Cpu *c); void f_08822D2C(Cpu *c); void f_089426E4(Cpu *c);
void f_088D3A64(Cpu *c); void f_088D2E04(Cpu *c); void f_088D31AC(Cpu *c); void f_08821AA8(Cpu *c);
void f_089F3430(Cpu *c); void f_089F351C(Cpu *c); void f_089F370C(Cpu *c); void f_089F3E94(Cpu *c);
void f_089F54CC(Cpu *c); void f_089F7BB4(Cpu *c); void f_089F8BCC(Cpu *c); void f_089F8E84(Cpu *c);
void f_089F9488(Cpu *c); void f_089FB8CC(Cpu *c); void f_089FB928(Cpu *c); void f_089FBAD8(Cpu *c);

/* The full vfprintf (0x089F40E0): as the one without floating point (lib_vfiprintf), with e, f,
 * g, E and G, and writing a file through 0x089F3E94. Written register for register: its frame
 * (0x200) holds s0..s8 at +472 to +508 and
 *   +32 the sign (or blank), +34 the character read, +36 the text's length, +40 a character
 *   item, +388 the digits built backwards (and the 0x), +392 0, +396 "bug in vfprintf: bad
 *   base", +400 / +408 the hex digits, +404 "(null)", +416 / +420 a double, +424 the arguments,
 *   +432 / +436 the double printed, +440 the zeroes, +444 the blanks, +448 the # flag, +452 the
 *   left-or-zero flags, +456 the digits, +460 the left flag, +464 the precision, +468 the count.
 * The registers: s0 the character, s1 the format, s2 the stream, s3 the precision, s4 the flags
 * (1 #, 2 0x, 4 left, 8 L, 0x10 long, 0x20 quad, 0x40 short, 0x80 zeroes, 0x200 grouping), s5
 * the text, s6 the digits / the item's size, s7 the blanks, fp the width, ra the base (0 octal,
 * 1 decimal, 2 hex). 0x089F4A98, an instruction no branch reaches, stores s6 at +456 and runs on
 * into the octal digits: the entry VF_OCTAL. */

/* n bytes at src to the stream s2: into its memory as far as there is room, or to its file
 * (0x089F3E94; file 0 of a stream with no flags becomes 1 first). a1 holds whether it writes to
 * memory (its flags' 0x200) and a2 its flags, as the code before leaves them; the three return
 * addresses are this place's three calls. VF_FLAGS: the flags are read again after it (a2, and
 * a1 & 0x200), as the next piece wants them; VF_TEXT: the item's text, whose length the original
 * reads back from +36. */
enum { VF_PLAIN, VF_FLAGS, VF_TEXT };
static void vf_put(Cpu *c, gaddr src, uint32_t n, uint32_t full, uint32_t part, uint32_t file, int mode)
{
    gaddr fp = c->r[18];
    if (c->r[5] != 0) {
        c->r[5] = *W(fp + 8);
        ARG(0) = (int32_t)n < (int32_t)c->r[5];
        c->r[6] = *W(fp);
        if (ARG(0) != 0) {
            ARG(0) = c->r[6]; c->r[5] = src; c->r[6] = n;
            c->r[31] = full; f_089F3430(c);
            ARG(0) = *W(fp);
            if (mode == VF_TEXT) {
                c->r[5] = *W(c->r[29] + 36);
                c->r[6] = *W(fp + 8);
                ARG(0) += c->r[5];
                *W(fp) = ARG(0);
                ARG(0) = c->r[6] - c->r[5];
                *W(fp + 8) = ARG(0);
                return;
            }
            c->r[5] = *W(fp + 8);
            ARG(0) += n;
            *W(fp) = ARG(0);
            if (mode == VF_FLAGS) c->r[6] = (uint32_t)S16(fp + 12);
            ARG(0) = c->r[5] - n;
            *W(fp + 8) = ARG(0);
        } else {
            ARG(0) = c->r[6]; c->r[6] = c->r[5]; c->r[5] = src;
            c->r[31] = part; f_089F3430(c);
            ARG(0) = *W(fp);
            c->r[5] = *W(fp + 8);
            if (mode == VF_FLAGS) c->r[6] = (uint32_t)S16(fp + 12);
            ARG(0) += c->r[5];
            *W(fp) = ARG(0);
            *W(fp + 8) = 0;
        }
    } else {
        c->r[5] = (uint32_t)S16(fp + 14);
        ARG(0) = c->r[5];
        if (c->r[5] == 0 && c->r[6] == 0) {
            *H(fp + 14) = 1;
            c->r[5] = (uint32_t)S16(fp + 14);
            ARG(0) = c->r[5];
        }
        c->r[5] = src; c->r[6] = n; c->r[7] = 0;
        c->r[31] = file; f_089F3E94(c);
        if (mode == VF_FLAGS) c->r[6] = (uint32_t)S16(fp + 12);
    }
    if (mode == VF_FLAGS) c->r[5] = c->r[6] & 0x200;
}

/* An integer argument by the size flags (a1 the quad flag, as the code before leaves it): the
 * quad's low word into a2 (`quad_a2`) or a1, a long or int into a1, a short sign- or zero-
 * extended; a0 the arguments' next place. */
static void vf_int_arg(Cpu *c, int quad_a2, int sign_short)
{
    gaddr sp = c->r[29];
    int quad = c->r[5] != 0;
    ARG(0) = c->r[20] & 0x10;
    if (quad) {
        ARG(0) = *W(sp + 424) + 4;
        c->r[quad_a2 ? 6 : 5] = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        return;
    }
    int is_long = ARG(0) != 0;
    ARG(0) = c->r[20] & 0x40;
    int is_short = !is_long && ARG(0) != 0;
    ARG(0) = *W(sp + 424) + 4;
    c->r[5] = *W(ARG(0) - 4);
    *W(sp + 424) = ARG(0);
    if (is_short) c->r[5] = sign_short ? (uint32_t)(int32_t)(int16_t)c->r[5] : c->r[5] & 0xFFFF;
    if (quad_a2) c->r[6] = c->r[5];
}

enum { VF_START, VF_OCTAL };
static void vfprintf_run(Cpu *c, int entry)
{
    gaddr sp;
    if (entry == VF_OCTAL) { sp = c->r[29]; goto octal; }
    c->r[29] -= 0x200;
    sp = c->r[29];
    *W(sp + 476) = c->r[17];
    *W(sp + 480) = c->r[18];
    c->r[17] = ARG(2);                            /* the format */
    c->r[18] = ARG(1);                            /* the stream */
    *W(sp + 472) = c->r[16];
    *W(sp + 484) = c->r[19];
    *W(sp + 488) = c->r[20];
    *W(sp + 492) = c->r[21];
    *W(sp + 496) = c->r[22];
    *W(sp + 500) = c->r[23];
    *W(sp + 504) = c->r[30];
    *W(sp + 508) = c->r[31];
    *W(sp + 424) = ARG(3);                        /* the arguments */
    c->r[31] = 0x089F411Cu; f_089F7BB4(c);
    *W(sp + 392) = 0;
    *W(sp + 468) = 0;
    *W(sp + 444) = 0x08AD8538u;                   /* sixteen blanks */
    *W(sp + 440) = 0x08AD8548u;                   /* sixteen zeroes */
    *W(sp + 404) = 0x08A0295Cu;                   /* "(null)" */
    *W(sp + 408) = 0x08A02948u;                   /* "0123456789abcdef" */
    c->r[5] = 0x08A02964u;                        /* "0123456789ABCDEF" */
    *W(sp + 400) = c->r[5];
    ARG(0) = 0x08A02978u;                         /* "bug in vfprintf: bad base" */
    *W(sp + 396) = ARG(0);

next_text:
    /* the plain text up to the next %, a character at a time in the locale's encoding */
    c->r[20] = c->r[17];
    c->r[21] = 0x25;
    c->r[22] = sp + 0x188;
    c->r[30] = sp + 0x22;
    c->r[19] = 0x08AE0000u;
    c->r[23] = 0x08AE0000u;
    for (;;) {
        ARG(0) = *W(0x08AD84DCu);
        c->r[7] = *W(0x08AD89D0u);
        c->r[5] = c->r[30];
        c->r[6] = c->r[17];
        c->r[8] = c->r[22];
        c->r[31] = 0x089F41A0u; f_089F8E84(c);
        c->r[16] = c->r[2];
        if ((int32_t)c->r[16] <= 0) break;
        ARG(0) = *H(sp + 34);
        c->r[17] += c->r[16];
        if (ARG(0) == c->r[21]) { c->r[17] -= 1; break; }
    }
    c->r[19] = c->r[17] - c->r[20];
    c->r[7] = c->r[19];
    if (c->r[7] != 0) {
        c->r[6] = (uint32_t)S16(c->r[18] + 12);
        ARG(0) = c->r[6] & 0x200;
        c->r[5] = ARG(0);
        vf_put(c, c->r[20], c->r[19], 0x089F4200u, 0x089F422Cu, 0x089F4274u, VF_PLAIN);
        ARG(0) = c->r[19] + *W(sp + 468);
        *W(sp + 468) = ARG(0);
    }
    if ((int32_t)c->r[16] <= 0) { ARG(0) = (uint32_t)S16(c->r[18] + 12); goto done; }
    ARG(0) = *W(c->r[18] + 8);
    if ((int32_t)ARG(0) <= 0) {
        ARG(0) = (uint32_t)S16(c->r[18] + 12) & 0x200;
        if (ARG(0) != 0) { ARG(0) = (uint32_t)S16(c->r[18] + 12); goto done; }
    }
    ARG(0) = 0;

    /* the item: flags, width, precision and size, then its character */
    c->r[17] += 1;
    *W(sp + 464) = ARG(0);
    c->r[20] = 0;
    c->r[19] = 0xFFFFFFFFu;
    c->r[30] = 0;
    *B(sp + 32) = 0;
    c->r[6] = c->r[17] + 1;
read_char:
    c->r[16] = (uint32_t)S8(c->r[17]);
    c->r[17] = c->r[6];
    c->r[7] = c->r[16] - 0x20;
    c->r[9] = c->r[7] < 0x59u;
dispatch:
    if (c->r[9] == 0) goto other;
    c->r[7] <<= 2;
    c->r[1] = *W(0x08A02A28u + c->r[7]);          /* the jump table, by character from ' ' */
    switch ((int32_t)c->r[16]) {
    case ' ':
        ARG(0) = (uint32_t)S8(sp + 32);
        c->r[6] = c->r[17] + 1;
        if (ARG(0) == 0) { ARG(0) = 0x20; *B(sp + 32) = 0x20; }
        goto read_char;
    case '#': c->r[20] |= 1; c->r[6] = c->r[17] + 1; goto read_char;
    case '\'': c->r[20] |= 0x200; c->r[6] = c->r[17] + 1; goto read_char;
    case '*':
        ARG(0) = *W(sp + 424);
        c->r[6] = c->r[17] + 1;
        ARG(0) += 4;
        c->r[30] = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        if ((int32_t)c->r[30] >= 0) goto read_char;
        c->r[30] = 0u - c->r[30];
        c->r[5] = c->r[20] | 4;
        c->r[20] = c->r[5];
        goto read_char;
    case '-':
        c->r[6] = c->r[17] + 1;
        c->r[5] = c->r[20] | 4;
        c->r[20] = c->r[5];
        goto read_char;
    case '+': ARG(0) = 0x2B; *B(sp + 32) = 0x2B; c->r[6] = c->r[17] + 1; goto read_char;
    case '.':
        c->r[16] = (uint32_t)S8(c->r[6]);
        c->r[6] = c->r[17] + 1;
        ARG(0) = 0x2A;
        c->r[17] = c->r[6];
        if (c->r[16] == ARG(0)) {
            ARG(0) = *W(sp + 424);
            c->r[6] = c->r[17] + 1;
            ARG(0) += 4;
            c->r[5] = *W(ARG(0) - 4);
            *W(sp + 424) = ARG(0);
            if ((int32_t)c->r[5] < 0) c->r[5] = 0xFFFFFFFFu;
            c->r[19] = c->r[5];
            goto read_char;
        }
        ARG(0) = (c->r[16] - 0x30) < 10u;
        c->r[5] = 0;
        while (ARG(0) != 0) {
            c->r[5] = c->r[5] * 10 + c->r[16];
            c->r[16] = (uint32_t)S8(c->r[6]);
            c->r[6] = c->r[17] + 1;
            ARG(0) = c->r[16] - 0x30;
            c->r[5] -= 0x30;
            ARG(0) = ARG(0) < 10u;
            c->r[17] = c->r[6];
        }
        c->r[7] = c->r[16] - 0x20;
        c->r[9] = c->r[7] < 0x59u;
        if ((int32_t)c->r[5] < 0) c->r[5] = 0xFFFFFFFFu;
        c->r[19] = c->r[5];
        goto dispatch;
    case '0': c->r[20] |= 0x80; c->r[6] = c->r[17] + 1; goto read_char;
    case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
        c->r[5] = 0;
        do {
            c->r[5] = c->r[5] * 10 + c->r[16];
            c->r[16] = (uint32_t)S8(c->r[6]);
            c->r[6] = c->r[17] + 1;
            ARG(0) = c->r[16] - 0x30;
            c->r[5] -= 0x30;
            ARG(0) = ARG(0) < 10u;
            c->r[17] = c->r[6];
        } while (ARG(0) != 0);
        c->r[7] = c->r[16] - 0x20;
        c->r[30] = c->r[5];                       /* the width */
        c->r[9] = c->r[7] < 0x59u;
        goto dispatch;
    case 'L': c->r[20] |= 8; c->r[6] = c->r[17] + 1; goto read_char;
    case 'h': c->r[20] |= 0x40; c->r[6] = c->r[17] + 1; goto read_char;
    case 'l':
        ARG(0) = (uint32_t)S8(c->r[17]);
        c->r[5] = 0x6C;
        c->r[6] = c->r[17] + 1;
        if (ARG(0) != c->r[5]) { c->r[20] |= 0x10; goto read_char; }
        c->r[17] = c->r[6];
        c->r[20] |= 0x20;
        c->r[6] = c->r[17] + 1;
        goto read_char;
    case 'q': c->r[20] |= 0x20; c->r[6] = c->r[17] + 1; goto read_char;
    case 'c':
        ARG(0) = *W(sp + 424);
        c->r[21] = sp + 0x28;
        ARG(0) += 4;
        c->r[5] = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        c->r[7] = 1;
        *B(c->r[21]) = (uint8_t)c->r[5];
        *W(sp + 36) = 1;
        ARG(0) = c->r[20] & 0x84;
        *B(sp + 32) = 0;
        c->r[5] = c->r[20] & 4;
        *W(sp + 452) = ARG(0);
        *W(sp + 460) = c->r[5];
        goto out;
    case 'D': case 'd': case 'i':
        if (c->r[16] == 'D') c->r[20] |= 0x10;
        c->r[5] = c->r[20] & 0x20;
        vf_int_arg(c, 1, 1);
        c->r[5] = c->r[6];
        c->r[31] = 1;
        if ((int32_t)c->r[5] < 0) {
            ARG(0) = 0x2D;
            c->r[5] = 0u - c->r[6];
            *B(sp + 32) = 0x2D;
        }
        c->r[7] = c->r[5] | c->r[19];
        goto digits;
    case 'e': case 'f': case 'g': case 'E': case 'G':
        goto floating;
    case 'n':
        /* the count so far, into the argument's place by its size */
        ARG(0) = c->r[20] & 0x20;
        c->r[5] = *W(sp + 468);
        if (ARG(0) == 0) {
            ARG(0) = c->r[20] & 0x10;
            int is_long = ARG(0) != 0;
            ARG(0) = c->r[20] & 0x40;
            if (!is_long && ARG(0) != 0) {
                ARG(0) = *W(sp + 424) + 4;
                c->r[6] = *W(ARG(0) - 4);
                *W(sp + 424) = ARG(0);
                *H(c->r[6]) = (uint16_t)c->r[5];
                goto next_text;
            }
        }
        ARG(0) = *W(sp + 424) + 4;
        c->r[6] = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        *W(c->r[6]) = c->r[5];
        goto next_text;
    case 'O': case 'o':
        if (c->r[16] == 'O') c->r[20] |= 0x10;
        c->r[5] = c->r[20] & 0x20;
        vf_int_arg(c, 0, 0);
        c->r[31] = 0;
        c->r[7] = c->r[5] | c->r[19];
        goto unsigned_digits;
    case 'p':
        ARG(0) = *W(sp + 424);
        c->r[6] = *W(sp + 408);
        ARG(0) += 4;
        c->r[5] = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        c->r[31] = 2;
        c->r[20] |= 2;
        *W(sp + 456) = c->r[6];
        c->r[16] = 0x78;
        c->r[7] = c->r[5] | c->r[19];
        goto unsigned_digits;
    case 's':
        ARG(0) = *W(sp + 424);
        c->r[5] = c->r[20] & 0x84;
        ARG(0) += 4;
        c->r[21] = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        c->r[22] = *W(sp + 456);
        ARG(0) = c->r[20] & 4;
        *W(sp + 452) = c->r[5];
        *W(sp + 460) = ARG(0);
        if (c->r[21] == 0) c->r[21] = *W(sp + 404);
        ARG(0) = c->r[21];
        if ((int32_t)c->r[19] < 0) {
            c->r[31] = 0x089F48D4u; f_089F351C(c);
            *W(sp + 36) = c->r[2];
            c->r[7] = c->r[2];
        } else {
            /* at most the precision, up to a 0 */
            c->r[5] = 0;
            c->r[6] = c->r[19];
            c->r[31] = 0x089F489Cu; f_089F9488(c);
            c->r[5] = c->r[2];
            c->r[7] = c->r[5] - c->r[21];
            if (c->r[5] == 0) { *W(sp + 36) = c->r[19]; c->r[7] = c->r[19]; }
            else {
                ARG(0) = (int32_t)c->r[19] < (int32_t)c->r[7];
                *W(sp + 36) = c->r[7];
                if (ARG(0) != 0) { *W(sp + 36) = c->r[19]; c->r[7] = c->r[19]; }
            }
        }
        *W(sp + 456) = c->r[22];
        *B(sp + 32) = 0;
        goto out;
    case 'U': case 'u':
        if (c->r[16] == 'U') c->r[20] |= 0x10;
        c->r[5] = c->r[20] & 0x20;
        c->r[22] = *W(sp + 456);
        vf_int_arg(c, 0, 0);
        c->r[31] = 1;
        *W(sp + 456) = c->r[22];
        c->r[7] = c->r[5] | c->r[19];
        goto unsigned_digits;
    case 'X': case 'x':
        c->r[22] = *W(sp + (c->r[16] == 'X' ? 400 : 408));
        c->r[5] = c->r[20] & 0x20;
        c->r[7] = c->r[20] & 1;
        vf_int_arg(c, 1, 0);
        ARG(0) = c->r[7];
        c->r[5] = c->r[6];
        *W(sp + 456) = c->r[22];
        c->r[31] = 2;
        c->r[7] = c->r[5] | c->r[19];
        if (ARG(0) != 0 && c->r[6] != 0) c->r[20] |= 2;   /* # with a value: 0x */
        goto unsigned_digits;
    default:
        goto other;
    }

floating:
    /* e f g E G: the double, by 0x089F370C into text */
    ARG(0) = c->r[20] & 1;
    c->r[5] = c->r[20] & 0x84;
    *W(sp + 448) = ARG(0);
    c->r[6] = c->r[20] & 4;
    *W(sp + 452) = c->r[5];
    c->r[21] = 0;
    *W(sp + 460) = c->r[6];
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[19] == ARG(0)) c->r[19] = 6;
    ARG(0) = *W(sp + 424);
    c->r[5] = ARG(0) & 7;                         /* (8-aligned) */
    ARG(0) += c->r[5] + 8;
    c->r[7] = *W(ARG(0) - 4);
    c->r[6] = *W(ARG(0) - 8);
    *W(sp + 424) = ARG(0);
    ARG(0) = 0x67;
    *W(sp + 436) = c->r[7];
    if (c->r[16] != ARG(0)) {
        ARG(0) = 0x47;
        *W(sp + 432) = c->r[6];
        if (c->r[16] != ARG(0)) goto float_text;
        *W(sp + 436) = c->r[7];
    }
    /* g / G: f style when the exponent is within the limit at 0x08AD8558 and below the precision,
       else e (E for G) */
    *W(sp + 432) = c->r[6];
    ARG(0) = 0x08AE0000u;
    c->r[9] = *W(0x08AD850Cu);
    c->r[8] = *W(0x08AD8508u);
    c->r[5] = c->r[7];
    ARG(0) = c->r[6];
    c->r[7] = c->r[9];
    c->r[6] = c->r[8];
    c->r[31] = 0x089F45E8u; f_089FB8CC(c);        /* compared with the double at 0x08AD8508 */
    ARG(0) = 0x08AE0000u;
    if (c->r[2] == 0) {
        c->r[7] = *W(0x08AD8514u);
        c->r[6] = *W(0x08AD8510u);
    } else {
        c->r[23] = *W(sp + 436);
        c->r[22] = *W(sp + 432);
        c->r[7] = *W(0x08AD850Cu);
        c->r[6] = *W(0x08AD8508u);
        c->r[5] = c->r[23];
        ARG(0) = c->r[22];
        c->r[31] = 0x089F4610u; f_089FB8CC(c);
        if ((int32_t)c->r[2] < 0) {
            c->r[5] = *W(sp + 436);
            ARG(0) = *W(sp + 432);
            c->r[31] = 0x089F4624u; f_089FBAD8(c);  /* negated: its magnitude */
            c->r[23] = c->r[3];
            c->r[22] = c->r[2];
        }
        c->r[5] = c->r[23];
        ARG(0) = c->r[22];
        c->r[31] = 0x089F4638u; f_089F8BCC(c);    /* its exponent (0x089F8BCC) */
        c->r[7] = c->r[3];
        c->r[6] = c->r[2];
    }
    *W(sp + 420) = c->r[7];
    *W(sp + 416) = c->r[6];
    ARG(0) = 0x08AE0000u;
    c->r[9] = *W(0x08AD855Cu);
    c->r[8] = *W(0x08AD8558u);
    c->r[5] = c->r[7];
    ARG(0) = c->r[6];
    c->r[21] = 0x66;
    c->r[7] = c->r[9];
    c->r[6] = c->r[8];
    c->r[31] = 0x089F4678u; f_089FB8CC(c);        /* the exponent against the double at 0x08AD8558 */
    {
        int below = (int32_t)c->r[2] < 0;
        c->r[5] = 0x45;
        if (!below) {
            ARG(0) = c->r[19];
            c->r[31] = 0x089F4688u; f_089FB928(c);    /* the precision as a double */
            c->r[5] = *W(sp + 420);
            ARG(0) = *W(sp + 416);
            c->r[7] = c->r[3];
            c->r[6] = c->r[2];
            c->r[31] = 0x089F469Cu; f_089FB8CC(c);
            if ((int32_t)c->r[2] < 0) { c->r[16] = c->r[21]; goto g_style_set; }   /* f */
            c->r[5] = 0x45;
        }
        ARG(0) = 0x67;
        if (c->r[16] == ARG(0)) c->r[5] = 0x65;   /* e (E for G) */
        c->r[21] = c->r[5];
        c->r[16] = c->r[21];
    }
g_style_set:
    c->r[21] = 1;
float_text:
    ARG(0) = *W(sp + 448);
    c->r[7] = c->r[16] << 24;
    if (ARG(0) != 0) {                            /* #: precision at least 1, trailing zeroes kept */
        if (c->r[19] == 0) c->r[19] = 1;
        c->r[21] = 0;
        c->r[7] = c->r[16] << 24;
    }
    c->r[5] = *W(sp + 436);
    ARG(0) = *W(sp + 432);
    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 24);
    c->r[6] = c->r[19];
    c->r[9] = sp + 0x20;
    c->r[8] = c->r[21];
    c->r[31] = 0x089F46F8u; f_089F370C(c);
    c->r[21] = c->r[2];
    ARG(0) = c->r[21];
    c->r[31] = 0x089F4704u; f_089F351C(c);
    *W(sp + 36) = c->r[2];
    ARG(0) = c->r[20] & 0x200;
    c->r[7] = c->r[2];
    if (ARG(0) == 0) goto out;
    c->r[6] = c->r[21] + c->r[7];
    ARG(0) = c->r[21];
    c->r[7] = sp + 0x24;
    c->r[5] = c->r[21];
    c->r[31] = 0x089F4728u; f_089F54CC(c);        /* digits in groups */
    c->r[21] = c->r[2];
    c->r[7] = *W(sp + 36);
    goto out;

unsigned_digits:
    *B(sp + 32) = 0;
digits:
    /* the value (a1) in its base, backwards from +388 */
    c->r[22] = *W(sp + 456);
    *W(sp + 464) = c->r[19];
    if ((int32_t)c->r[19] >= 0) c->r[20] &= 0xFFFFFF7Fu;   /* a precision: no zeroes */
    ARG(0) = c->r[20] & 0x84;
    c->r[6] = c->r[20] & 4;
    *W(sp + 452) = ARG(0);
    c->r[21] = sp + 0x184;
    *W(sp + 460) = c->r[6];
    if (c->r[7] == 0) goto digits_done;           /* 0 with precision 0: no digits */
    {
        int over0 = (int32_t)c->r[31] > 0;
        ARG(0) = (int32_t)c->r[31] < 2;
        if (!over0) {
            if ((int32_t)c->r[31] >= 0) { *W(sp + 456) = c->r[22]; goto octal; }
            c->r[21] = *W(sp + 396);
            goto bad_base;
        }
        int dec = ARG(0) != 0;
        ARG(0) = c->r[5] < 10u;
        if (dec) goto decimal;
        ARG(0) = (int32_t)c->r[31] < 3;
        if (ARG(0) == 0) { c->r[21] = *W(sp + 396); goto bad_base; }
        ARG(0) = c->r[5] & 0xF;
        goto hex;
    }
bad_base:
    *W(sp + 456) = c->r[22];
    ARG(0) = c->r[21];
    c->r[31] = 0x089F4A70u; f_089F351C(c);
    *W(sp + 36) = c->r[2];
    c->r[7] = c->r[2];
    goto out;
octal:
    /* (0x089F4A9C) */
    c->r[6] = c->r[20] & 1;
    do {
        ARG(0) = (c->r[5] & 7) + 0x30;
        c->r[21] -= 1;
        c->r[5] >>= 3;
        *B(c->r[21]) = (uint8_t)ARG(0);
    } while (c->r[5] != 0);
    c->r[22] = *W(sp + 456);
    if (c->r[6] == 0) goto digits_done;
    ARG(0) = (uint32_t)S8(c->r[21]);
    c->r[5] = 0x30;
    if (ARG(0) == c->r[5]) { *W(sp + 456) = c->r[22]; goto digits_stored; }
    c->r[21] -= 1;
    *B(c->r[21]) = 0x30;                          /* #: a leading 0 */
    goto digits_done;
decimal:
    c->r[6] = 10;
    while (ARG(0) == 0) {
        DIVU(c, c->r[5], c->r[6]);
        c->r[21] -= 1;
        ARG(0) = c->hi;
        DIVU(c, c->r[5], c->r[6]);
        ARG(0) += 0x30;
        *B(c->r[21]) = (uint8_t)ARG(0);
        c->r[5] = c->lo;
        ARG(0) = c->r[5] < 10u;
    }
    ARG(0) = c->r[5] + 0x30;
    c->r[21] -= 1;
    *B(c->r[21]) = (uint8_t)ARG(0);
    goto digits_done;
hex:
    for (;;) {
        ARG(0) = (uint32_t)S8(c->r[22] + ARG(0));
        c->r[21] -= 1;
        c->r[5] >>= 4;
        *B(c->r[21]) = (uint8_t)ARG(0);
        if (c->r[5] == 0) break;
        ARG(0) = c->r[5] & 0xF;
    }
digits_done:
    *W(sp + 456) = c->r[22];
digits_stored:
    ARG(0) = 1;
    c->r[5] = sp + 0x184;
    if (c->r[31] == ARG(0)) {
        ARG(0) = c->r[20] & 0x200;
        c->r[7] = c->r[5] - c->r[21];
        if (ARG(0) != 0) {
            c->r[6] = c->r[5];
            ARG(0) = sp + 0x28;
            c->r[7] = sp + 0x24;
            c->r[5] = c->r[21];
            c->r[31] = 0x089F4B70u; f_089F54CC(c);    /* digits in groups */
            c->r[21] = c->r[2];
            c->r[7] = *W(sp + 36);
            goto out;
        }
    } else c->r[7] = c->r[5] - c->r[21];
    *W(sp + 36) = c->r[7];
    goto out;

other:
    /* any other character prints as itself; the format's end ends it */
    c->r[21] = sp + 0x28;
    if (c->r[16] == 0) { ARG(0) = (uint32_t)S16(c->r[18] + 12); goto done; }
    c->r[7] = 1;
    *B(c->r[21]) = (uint8_t)c->r[16];
    *W(sp + 36) = 1;
    ARG(0) = c->r[20] & 0x84;
    *B(sp + 32) = 0;
    c->r[5] = c->r[20] & 4;
    *W(sp + 452) = ARG(0);
    *W(sp + 460) = c->r[5];

out:
    /* out it goes: blanks, the sign or 0x, zeroes to the width, zeroes to the precision, the
       text, blanks; s6 the item's whole size */
    c->r[9] = *W(sp + 464);
    c->r[6] = (uint32_t)S16(c->r[18] + 12);
    ARG(0) = (int32_t)c->r[7] < (int32_t)c->r[9];
    c->r[5] = c->r[6] & 0x200;
    c->r[10] = (uint32_t)S8(sp + 32);
    if (ARG(0) == 0) c->r[9] = c->r[7];
    c->r[22] = c->r[9];
    if (c->r[10] != 0) c->r[22] = c->r[9] + 1;
    else {
        ARG(0) = c->r[20] & 2;
        if (ARG(0) != 0) c->r[22] = c->r[9] + 2;
    }
    ARG(0) = *W(sp + 452);
    c->r[19] = c->r[30] - c->r[22];
    if (ARG(0) == 0) ARG(0) = (int32_t)c->r[19] < 17;
    if (*W(sp + 452) == 0 && (int32_t)c->r[19] > 0) {
        c->r[23] = *W(sp + 444);
        while (ARG(0) == 0) {
            vf_put(c, c->r[23], 16, 0x089F4C30u, 0x089F4C64u, 0x089F4CACu, VF_FLAGS);
            c->r[19] -= 16;
            ARG(0) = (int32_t)c->r[19] < 17;
        }
        vf_put(c, c->r[23], c->r[19], 0x089F4CECu, 0x089F4D24u, 0x089F4D78u, VF_FLAGS);
        c->r[10] = (uint32_t)S8(sp + 32);
    }
    c->r[23] = *W(sp + 444);
    c->r[7] = sp + 0x184;
    c->r[9] = sp + 0x20;
    if (c->r[10] != 0) vf_put(c, c->r[9], 1, 0x089F4DBCu, 0x089F4DF0u, 0x089F4E40u, VF_FLAGS);
    else {
        ARG(0) = c->r[20] & 2;
        if (ARG(0) != 0) {
            ARG(0) = 0x30;
            *B(sp + 388) = 0x30;
            *B(sp + 389) = (uint8_t)c->r[16];
            vf_put(c, c->r[7], 2, 0x089F4E84u, 0x089F4EB8u, 0x089F4F0Cu, VF_FLAGS);
        }
    }
    c->r[7] = *W(sp + 452);
    ARG(0) = 0x80;
    c->r[20] = 1;
    if (c->r[7] == ARG(0)) {
        c->r[16] = c->r[30] - c->r[22];
        ARG(0) = (int32_t)c->r[16] < 17;
        if ((int32_t)c->r[16] > 0) {
            c->r[19] = *W(sp + 440);
            while (ARG(0) == 0) {
                vf_put(c, c->r[19], 16, 0x089F4F60u, 0x089F4F94u, 0x089F4FDCu, VF_FLAGS);
                c->r[16] -= 16;
                ARG(0) = (int32_t)c->r[16] < 17;
            }
            vf_put(c, c->r[19], c->r[16], 0x089F501Cu, 0x089F5050u, 0x089F509Cu, VF_FLAGS);
        }
    }
    c->r[16] = *W(sp + 464);
    c->r[7] = *W(sp + 36);
    c->r[16] -= c->r[7];
    c->r[19] = *W(sp + 440);
    if ((int32_t)c->r[16] > 0) {
        ARG(0) = (int32_t)c->r[16] < 17;
        while (ARG(0) == 0) {
            vf_put(c, c->r[19], 16, 0x089F50ECu, 0x089F5120u, 0x089F5168u, VF_FLAGS);
            c->r[16] -= 16;
            ARG(0) = (int32_t)c->r[16] < 17;
        }
        vf_put(c, c->r[19], c->r[16], 0x089F51A8u, 0x089F51E0u, 0x089F5230u, VF_FLAGS);
        c->r[7] = *W(sp + 36);
    }
    vf_put(c, c->r[21], c->r[7], 0x089F5264u, 0x089F5294u, 0x089F52D8u, VF_TEXT);
    ARG(0) = *W(sp + 460);
    c->r[5] = c->r[22];
    if (ARG(0) != 0) {
        c->r[16] = c->r[30] - c->r[22];
        if ((int32_t)c->r[16] > 0) {
            c->r[6] = (uint32_t)S16(c->r[18] + 12);
            ARG(0) = (int32_t)c->r[16] < 17;
            c->r[5] = c->r[6] & 0x200;
            while (ARG(0) == 0) {
                vf_put(c, c->r[23], 16, 0x089F5328u, 0x089F535Cu, 0x089F53A4u, VF_FLAGS);
                c->r[16] -= 16;
                ARG(0) = (int32_t)c->r[16] < 17;
            }
            vf_put(c, c->r[23], c->r[16], 0x089F53E4u, 0x089F5410u, 0x089F5454u, VF_PLAIN);
            c->r[5] = c->r[22];
        }
    }
    ARG(0) = (int32_t)c->r[5] < (int32_t)c->r[30];
    if (ARG(0) != 0) c->r[5] = c->r[30];          /* the larger of the item and the width */
    ARG(0) = *W(sp + 468) + c->r[5];
    *W(sp + 468) = ARG(0);
    goto next_text;

done:
    /* the end: a file stream is flushed (0x089F3E94 with no bytes, flush 1) */
    ARG(0) &= 0x200;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[18] + 14);
        c->r[5] = 0;
        c->r[6] = 0;
        c->r[7] = 1;
        c->r[31] = 0x089F5498u; f_089F3E94(c);
    }
    c->r[2] = *W(sp + 468);
    c->r[16] = *W(sp + 472);
    c->r[17] = *W(sp + 476);
    c->r[18] = *W(sp + 480);
    c->r[19] = *W(sp + 484);
    c->r[20] = *W(sp + 488);
    c->r[21] = *W(sp + 492);
    c->r[22] = *W(sp + 496);
    c->r[23] = *W(sp + 500);
    c->r[30] = *W(sp + 504);
    c->r[31] = *W(sp + 508);
    c->r[29] += 0x200;
}

/* (-, stream, format, arguments) */
SFA_FUNC(089F40E0, lib_vfprintf) { vfprintf_run(c, VF_START); }
/* Never reached (after the base test's jump): s6 to +456, then on with the octal digits. */
SFA_FUNC(089F4A98, lib_vfprintf_octal) {
    *W(c->r[29] + 456) = c->r[22];
    vfprintf_run(c, VF_OCTAL);
}
