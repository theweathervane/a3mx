/* The C library's formatted printing: sprintf, the choice between the printing with and without
 * floating point, the one without (vfiprintf), memchr it uses, and the file writes it goes through.
 *
 * The printing keeps the PSP code's own steps where it is entered part-way.
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"

#include "../guest_mem.h"
#define REENT    0x08AD84DCu /* points at the library's state */
#define LINE     0x08E75858u /* the 128 bytes a file's output is gathered in */
#define LINE_N   0x08AD8560u /* how many are in it */
#define LINE_AT  0x08AD8564u /* the next place in it */
#define BLANKS   0x08AD8568u /* sixteen spaces */
#define ZEROES   0x08AD8578u /* sixteen zeroes */
#define FMT   c->r[17]
#define AP    c->r[30]
#define FLAGS c->r[20]
#define WIDTH c->r[22]
#define PREC  c->r[19]

void f_089F3430(Cpu *c);
void f_089F351C(Cpu *c);
void f_089F40E0(Cpu *c);
void f_089F54CC(Cpu *c);
void f_089F8E84(Cpu *c);
void hle_sceIoWrite(Cpu *c);
void hle_sceKernelStderr(Cpu *c);
void hle_sceKernelStdin(Cpu *c);
void hle_sceKernelStdout(Cpu *c);
void f_088047B4(Cpu *c); void f_088047EC(Cpu *c); void f_089F31AC(Cpu *c); void f_089F3FF0(Cpu *c); void f_089F569C(Cpu *c); void f_089F5820(Cpu *c); void f_089F5F94(Cpu *c); void f_089F9488(Cpu *c);

/* (-, stream, format, arguments): the printing without floating point. The format's plain text
   is copied, a character at a time in the locale's encoding, and each % item printed:
     flags  space and + (a sign), # (0 before octal, 0x before hex), - (left), 0 (zeroes), '
            (digits in groups, by the routine at 0x089F54CC)
     width and .precision, each a number or * for an argument
     sizes  h, l, ll and q (the last two are read as one word all the same)
     items  d i u o x X (and D U O as long), p, c, s (no string prints "(null)"), n, and any
            other character as itself
   The frame of 0xB0 holds the item's parts where the original keeps them: the sign at +32, the
   character read at +34, the text's length at +36, the digits built backwards from +80, the
   two letters of a 0x at +80, the encoding's state at +84, the tables at +88 to +108, the
   left-or-zero flags at +112, the item's whole size at +116, the hex digits at +120, the left
   flag at +124, the precision at +128, and the count returned at +132. Keeps s0..s8 (at +136 to
   +172), and the registers hold what the original's do across every call.
   0x089F5F94, an instruction no branch reaches, stores t7 at +120 and runs on into the octal
   digits: that entry (VFI_OCTAL) takes the item as the registers hold it there (a1 the value, s4
   the flags, s5 the text's start, s3 the precision, t7 the digits, ra the base). */
enum { VFI_START, VFI_OCTAL };

/* n bytes go to the stream: into its memory as far as there is room, or to its file (file 0 of a
   stream with no flags becomes 1 first). The three return addresses are the three calls this is
   in the original at each place it is used. */
static void emit(Cpu *c, gaddr fp, gaddr p, int32_t n, uint32_t full, uint32_t part, uint32_t file) {
    if ((S16(fp + 12) & 0x200) != 0) {
        int32_t room = (int32_t)*W(fp + 8);
        if (n < room) {
            ARG(0) = *W(fp); ARG(1) = p; ARG(2) = (uint32_t)n;
            c->r[31] = full; f_089F3430(c);
            *W(fp) = *W(fp) + (uint32_t)n;
            *W(fp + 8) = *W(fp + 8) - (uint32_t)n;
        } else {
            ARG(0) = *W(fp); ARG(2) = (uint32_t)room; ARG(1) = p;
            c->r[31] = part; f_089F3430(c);
            uint32_t at = *W(fp), left = *W(fp + 8);
            *W(fp + 8) = 0;
            *W(fp) = at + left;
        }
    } else {
        int32_t to = S16(fp + 14);
        if (to == 0 && S16(fp + 12) == 0) {
            *H(fp + 14) = 1;
            to = S16(fp + 14);
        }
        ARG(0) = (uint32_t)to; ARG(1) = p; ARG(2) = (uint32_t)n; ARG(3) = 0;
        c->r[31] = file; f_089F569C(c);
    }
}

/* The count in the register `reg` (above 0) of the sixteen bytes at `with` go to the stream,
   sixteen at a time; the register keeps what the last piece was. */
static void pad(Cpu *c, gaddr fp, gaddr with, int reg, const uint32_t back[6]) {
    while ((int32_t)c->r[reg] >= 17) {
        emit(c, fp, with, 16, back[0], back[1], back[2]);
        c->r[reg] -= 16;
    }
    emit(c, fp, with, (int32_t)c->r[reg], back[3], back[4], back[5]);
}

static int is_digit(int32_t ch) { return (uint32_t)(ch - 0x30) < 10; }

static void vfiprintf_run(Cpu *c, int entry)
{
    uint32_t sv[10];
    gaddr sp, fp, text = 0, digits = 0;
    int32_t ch = 0;
    int by_precision = 0, base = 0;
    uint32_t value = 0;
    if (entry == VFI_OCTAL) {
        sp = c->r[29];
        fp = c->r[18];
        value = ARG(1);
        text = c->r[21];
        digits = c->r[15];
        base = (int32_t)c->r[31];
        ch = (int32_t)c->r[16];
        goto octal_digits;
    }
    for (int i = 0; i < 8; i++) sv[i] = c->r[16 + i];
    sv[8] = c->r[30]; sv[9] = c->r[31];
    c->r[29] -= 0xB0;
    sp = c->r[29];
    *W(sp + 140) = sv[1];
    *W(sp + 84) = 0;
    *W(sp + 132) = 0;
    *W(sp + 88) = BLANKS;
    *W(sp + 108) = ZEROES;
    *W(sp + 100) = 0x08A02BA4u; /* "(null)" */
    *W(sp + 104) = 0x08A02B90u; /* "0123456789abcdef" */
    *W(sp + 96) = 0x08A02BACu;  /* "0123456789ABCDEF" */
    *W(sp + 144) = sv[2]; *W(sp + 164) = sv[7]; *W(sp + 168) = sv[8];
    *W(sp + 92) = 0x08A02BC0u;  /* "bug in vfprintf: bad base" */
    *W(sp + 136) = sv[0]; *W(sp + 148) = sv[3]; *W(sp + 152) = sv[4]; *W(sp + 156) = sv[5];
    *W(sp + 160) = sv[6]; *W(sp + 172) = sv[9];
    fp = ARG(1);
    c->r[17] = ARG(2);
    c->r[23] = 0x2A;
    c->r[18] = fp;
    c->r[30] = ARG(3);
#define FMT   c->r[17]
#define AP    c->r[30]
#define FLAGS c->r[20]
#define WIDTH c->r[22]
#define PREC  c->r[19]
    for (;;) {
        /* The plain text up to the next %. */
        c->r[20] = FMT;
        c->r[21] = 0x25;
        c->r[22] = sp + 0x54;
        c->r[19] = 0x08AE0000u;
        for (;;) {
            ARG(0) = *W(REENT);
            ARG(3) = *W(0x08AD89D0u);
            ARG(1) = sp + 0x22;
            ARG(2) = FMT;
            c->r[8] = c->r[22];
            f_089F8E84(c);
            c->r[16] = RESULT;
            if ((int32_t)c->r[16] <= 0) break;
            FMT += c->r[16];
            if (*H(sp + 34) == 0x25) { FMT -= 1; break; }
        }
        c->r[19] = FMT - c->r[20];
        if (c->r[19] != 0) {
            emit(c, fp, c->r[20], (int32_t)c->r[19], 0x089F593Cu, 0x089F5968u, 0x089F59B0u);
            *W(sp + 132) = c->r[19] + *W(sp + 132);
        }
        if ((int32_t)c->r[16] <= 0) break;
        if ((int32_t)*W(fp + 8) <= 0 && (S16(fp + 12) & 0x200) != 0) break;

        /* The item's flags, width, precision and size. */
        FMT++;
        *W(sp + 128) = 0;
        FLAGS = 0;
        WIDTH = 0;
        PREC = 0xFFFFFFFFu;
        *B(sp + 32) = 0;
        ch = 0;
        int again = 0;
        for (;;) {
            if (!again) { ch = S8(FMT); FMT++; }
            again = 0;
            c->r[16] = (uint32_t)ch;
            if (ch == ' ') { if (S8(sp + 32) == 0) *B(sp + 32) = 0x20; }
            else if (ch == '#') FLAGS |= 1;
            else if (ch == '\'') FLAGS |= 0x200;
            else if (ch == '*') {
                AP += 4;
                WIDTH = *W(AP - 4);
                if ((int32_t)WIDTH < 0) { WIDTH = 0 - WIDTH; FLAGS |= 4; }
            }
            else if (ch == '-') FLAGS |= 4;
            else if (ch == '+') *B(sp + 32) = 0x2B;
            else if (ch == '.') {
                ch = S8(FMT); FMT++;
                c->r[16] = (uint32_t)ch;
                if (ch == '*') {
                    AP += 4;
                    int32_t v = (int32_t)*W(AP - 4);
                    PREC = v < 0 ? 0xFFFFFFFFu : (uint32_t)v;
                } else {
                    int32_t n = 0;
                    while (is_digit(ch)) { n = n * 10 + ch - 0x30; ch = S8(FMT); FMT++; }
                    PREC = n < 0 ? 0xFFFFFFFFu : (uint32_t)n;
                    again = 1;
                }
            }
            else if (ch == '0') FLAGS |= 0x80;
            else if (ch >= '1' && ch <= '9') {
                int32_t n = 0;
                do { n = n * 10 + ch - 0x30; ch = S8(FMT); FMT++; } while (is_digit(ch));
                WIDTH = (uint32_t)n;
                again = 1;
            }
            else if (ch == 'h') FLAGS |= 0x40;
            else if (ch == 'l') {
                if (S8(FMT) == 'l') { FMT++; FLAGS |= 0x20; }
                else FLAGS |= 0x10;
            }
            else if (ch == 'q') FLAGS |= 0x20;
            else break;
        }

        /* The item itself: its text at `text`, its length at +36. */
        if (ch == 'n') {
            gaddr to = *W(AP);
            uint32_t count = *W(sp + 132);
            AP += 4;
            if ((FLAGS & 0x20) == 0 && (FLAGS & 0x10) == 0 && (FLAGS & 0x40) != 0) *H(to) = (uint16_t)count;
            else *W(to) = count;
            continue;
        }
        if (ch == 'c' || (ch != 's' && ch != 'd' && ch != 'i' && ch != 'D' && ch != 'o' && ch != 'O'
                          && ch != 'u' && ch != 'U' && ch != 'x' && ch != 'X' && ch != 'p')) {
            if (ch == 0) break;
            text = sp + 0x28;
            if (ch == 'c') { AP += 4; *B(text) = (uint8_t)*W(AP - 4); }
            else *B(text) = (uint8_t)ch;
            *B(sp + 32) = 0;
            *W(sp + 36) = 1;
            *W(sp + 112) = FLAGS & 0x84;
            *W(sp + 124) = FLAGS & 4;
            by_precision = 0;
        } else if (ch == 's') {
            AP += 4;
            text = *W(AP - 4);
            *W(sp + 112) = FLAGS & 0x84;
            *W(sp + 124) = FLAGS & 4;
            if (text == 0) text = *W(sp + 100);
            c->r[21] = text;
            int32_t length;
            if ((int32_t)PREC >= 0) {
                ARG(0) = text; ARG(1) = 0; ARG(2) = PREC;
                f_089F9488(c);
                length = (int32_t)PREC;
                if (RESULT != 0 && (int32_t)(RESULT - text) <= (int32_t)PREC) length = (int32_t)(RESULT - text);
            } else {
                ARG(0) = text;
                f_089F351C(c);
                length = (int32_t)RESULT;
            }
            *W(sp + 36) = (uint32_t)length;
            *B(sp + 32) = 0;
            by_precision = length < 0;
        } else {
            /* base: 0 octal, 1 decimal, 2 hex */
            if (ch == 'D' || ch == 'O' || ch == 'U') FLAGS |= 0x10;
            if (ch == 'p') {
                AP += 4;
                value = *W(AP - 4);
                base = 2;
                FLAGS |= 2;
                *W(sp + 120) = *W(sp + 104);
                ch = 'x';
                c->r[16] = 0x78;
                *B(sp + 32) = 0;
            } else {
                AP += 4;
                value = *W(AP - 4);
                int is_short = (FLAGS & 0x20) == 0 && (FLAGS & 0x10) == 0 && (FLAGS & 0x40) != 0;
                if (ch == 'd' || ch == 'i' || ch == 'D') {
                    if (is_short) value = (uint32_t)(int16_t)value;
                    base = 1;
                    if ((int32_t)value < 0) { *B(sp + 32) = 0x2D; value = 0 - value; }
                } else {
                    if (is_short) value &= 0xFFFF;
                    if (ch == 'o' || ch == 'O') base = 0;
                    else if (ch == 'u' || ch == 'U') base = 1;
                    else {
                        base = 2;
                        *W(sp + 120) = ch == 'X' ? *W(sp + 96) : *W(sp + 104);
                        if ((FLAGS & 1) != 0 && value != 0) FLAGS |= 2;
                    }
                    *B(sp + 32) = 0;
                }
            }
            digits = *W(sp + 120);
            c->r[15] = digits;
            *W(sp + 128) = PREC;
            if ((int32_t)PREC >= 0) FLAGS &= 0xFFFFFF7Fu;
            *W(sp + 112) = FLAGS & 0x84;
            *W(sp + 124) = FLAGS & 4;
            text = sp + 0x50;
            if ((value | PREC) != 0) {
                if (base == 0) {
octal_digits:
                    do { text--; *B(text) = (uint8_t)((value & 7) + 0x30); value >>= 3; } while (value != 0);
                    if ((FLAGS & 1) != 0 && S8(text) != 0x30) { text--; *B(text) = 0x30; }
                } else if (base == 1) {
                    while (value >= 10) {
                        DIVU(c, value, 10);
                        text--;
                        *B(text) = (uint8_t)(c->hi + 0x30);
                        value = c->lo;
                    }
                    text--;
                    *B(text) = (uint8_t)(value + 0x30);
                } else {
                    do { text--; *B(text) = *B(digits + (value & 0xF)); value >>= 4; } while (value != 0);
                }
            }
            *W(sp + 120) = digits;
            c->r[21] = text;
            if (base == 1 && (FLAGS & 0x200) != 0) {
                ARG(0) = sp + 0x28; ARG(3) = sp + 0x24; ARG(1) = text; ARG(2) = sp + 0x50;
                f_089F54CC(c);
                text = RESULT;
            } else {
                *W(sp + 36) = sp + 0x50 - text;
            }
            by_precision = (int32_t)*W(sp + 36) < (int32_t)PREC;
        }
        c->r[21] = text;

        /* Out it goes: blanks, the sign or 0x, zeroes, the text, blanks. */
        int32_t sign = S8(sp + 32);
        uint32_t whole = by_precision ? *W(sp + 128) : *W(sp + 36);
        if (sign != 0) whole += 1;
        else if ((FLAGS & 2) != 0) whole += 2;
        *W(sp + 116) = whole;
        if (*W(sp + 112) == 0) {
            static const uint32_t back[6] = { 0x089F6160u, 0x089F6194u, 0x089F61DCu, 0x089F621Cu, 0x089F6250u, 0x089F62A8u };
            c->r[19] = WIDTH - whole;
            if ((int32_t)c->r[19] > 0) pad(c, fp, *W(sp + 88), 19, back);
        }
        c->r[19] = *W(sp + 108);
        if (S8(sp + 32) != 0) {
            emit(c, fp, sp + 0x20, 1, 0x089F62ECu, 0x089F631Cu, 0x089F636Cu);
        } else if ((FLAGS & 2) != 0) {
            *B(sp + 80) = 0x30;
            *B(sp + 81) = (uint8_t)c->r[16];
            emit(c, fp, sp + 0x50, 2, 0x089F63B0u, 0x089F63E0u, 0x089F6434u);
        }
        c->r[20] = 1;
        if (*W(sp + 112) == 0x80) {
            static const uint32_t back[6] = { 0x089F648Cu, 0x089F64C0u, 0x089F6508u, 0x089F6548u, 0x089F6578u, 0x089F65C4u };
            c->r[16] = WIDTH - *W(sp + 116);
            if ((int32_t)c->r[16] > 0) pad(c, fp, c->r[19], 16, back);
        }
        {
            static const uint32_t back[6] = { 0x089F6610u, 0x089F6644u, 0x089F668Cu, 0x089F66CCu, 0x089F6700u, 0x089F6750u };
            c->r[16] = *W(sp + 128) - *W(sp + 36);
            if ((int32_t)c->r[16] > 0) pad(c, fp, c->r[19], 16, back);
        }
        emit(c, fp, text, (int32_t)*W(sp + 36), 0x089F6784u, 0x089F67B4u, 0x089F67F8u);
        if (*W(sp + 124) != 0) {
            static const uint32_t back[6] = { 0x089F6850u, 0x089F6884u, 0x089F68CCu, 0x089F690Cu, 0x089F6938u, 0x089F697Cu };
            c->r[16] = WIDTH - *W(sp + 116);
            if ((int32_t)c->r[16] > 0) {
                c->r[19] = *W(sp + 88);
                pad(c, fp, c->r[19], 16, back);
            }
        }
        uint32_t counted = *W(sp + 116);
        if ((int32_t)counted < (int32_t)WIDTH) counted = WIDTH;
        *W(sp + 132) = *W(sp + 132) + counted;
    }
#undef FMT
#undef AP
#undef FLAGS
#undef WIDTH
#undef PREC
    if ((S16(fp + 12) & 0x200) == 0) {
        ARG(0) = (uint32_t)S16(fp + 14); ARG(1) = 0; ARG(2) = 0; ARG(3) = 1;
        f_089F569C(c);
    }
    RETURN(*W(sp + 132));
    for (int i = 0; i < 8; i++) c->r[16 + i] = *W(sp + 136 + 4 * (uint32_t)i);
    c->r[30] = *W(sp + 168); c->r[31] = *W(sp + 172);
    c->r[29] += 0xB0;
}

/* (p, ch, n): the first of the n bytes at p that is ch, or 0. */
SFA_FUNC(089F9488, lib_memchr) {
    gaddr p = ARG(0);
    uint32_t n = ARG(2);
    RETURN(p);
    ARG(3) = n;
    ARG(0) = n - 1;
    ARG(1) &= 0xFF;
    ARG(2) = n - 1;
    if (n != 0) {
        for (;;) {
            ARG(3) = *B(RESULT);
            if (ARG(3) == ARG(1)) { ARG(3) = ARG(0); return; }
            ARG(3) = ARG(0);
            ARG(0) = ARG(2) - 1;
            RESULT++;
            if (ARG(3) == 0) break;
            ARG(2) = ARG(0);
        }
    }
    RETURN(0);
}

/* The end of the write to a file: the bytes (s0, s1 of them) go to the system's file in r2
   unless that is below 0 (the answer is then -9); the frame of 0x10 that kept s0, s1 closes. */
SFA_FUNC(088047EC, tail_file_write) {
    gaddr sp = c->r[29];
    c->r[3] = 0xFFFFFFF7u;
    if ((int32_t)RESULT >= 0) {
        ARG(0) = RESULT; ARG(1) = c->r[16]; ARG(2) = c->r[17];
        hle_sceIoWrite(c);
        c->r[3] = RESULT;
    }
    c->r[31] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    RETURN(c->r[3]);
    c->r[29] += 0x10;
}

/* (file, bytes, n): n bytes written to a file: 0, 1 and 2 are the system's input, output and
   error files, anything else the system's own number. A 0x10 frame keeping s0, s1, which the
   end closes. */
SFA_FUNC(088047B4, file_write) {
    int32_t file = (int32_t)ARG(0);
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    c->r[3] = 1;
    *W(sp + 4) = c->r[17];
    c->r[17] = ARG(2);
    *W(sp) = c->r[16];
    c->r[16] = ARG(1);
    *W(sp + 8) = c->r[31];
    if (file == 1) { hle_sceKernelStdout(c); }
    else if (file == 2) { c->r[3] = 0; ARG(1) = 2; hle_sceKernelStderr(c); }
    else if (file == 0) { c->r[3] = 1; ARG(1) = 2; hle_sceKernelStdin(c); }
    else { c->r[3] = file < 2; RETURN((uint32_t)file); }
    f_088047EC(c);
}

/* (file, bytes, n, flush): output to a file through the line of 128 bytes: each byte goes into
   the line, which is written out when it is full (0 is returned if that write answers 0, else
   n). With flush at 1 the line is written out as it is, and the write's answer returned. A 0x30
   frame keeping s0..s6. */
SFA_FUNC(089F569C, file_put) {
    uint32_t sv[7], ra = return_address(c);
    for (int i = 0; i < 7; i++) sv[i] = get_s(c, i);
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 20) = sv[1]; *W(sp + 24) = sv[2];
    set_reg(c, R_T0, 1);
    set_s(c, 2, ARG(0));
    set_s(c, 1, ARG(1));
    *W(sp + 16) = sv[0]; *W(sp + 28) = sv[3]; *W(sp + 32) = sv[4]; *W(sp + 36) = sv[5];
    *W(sp + 40) = sv[6]; *W(sp + 44) = ra;
    set_s(c, 0, ARG(2));
    uint32_t answer;
    if (ARG(3) == 1) {
        set_s(c, 0, 0x08AE0000u);
        set_s(c, 1, LINE);
        ARG(2) = *W(LINE_N);
        ARG(0) = get_s(c, 2); ARG(1) = LINE;
        f_088047B4(c);
        *W(LINE_N) = 0;
        *W(LINE_AT) = LINE;
        answer = RESULT;
    } else {
        gaddr bytes = get_s(c, 1);
        uint32_t n = get_s(c, 0);
        set_s(c, 3, 0);
        set_s(c, 6, 0x08E70000u);
        answer = 0;
        if (n != 0) {
            set_s(c, 6, LINE);
            set_s(c, 4, 0x08AE0000u); set_s(c, 5, 0x08AE0000u);
            int stopped = 0;
            do {
                *B(*W(LINE_AT)) = *B(bytes + get_s(c, 3));
                *W(LINE_AT) = *W(LINE_AT) + 1;
                uint32_t held = *W(LINE_N) + 1;
                *W(LINE_N) = held;
                if ((int32_t)held >= 128) {
                    ARG(2) = held; ARG(0) = get_s(c, 2); ARG(1) = LINE;
                    f_088047B4(c);
                    *W(LINE_AT) = LINE;
                    *W(LINE_N) = 0;
                    if (RESULT == 0) { stopped = 1; break; }
                }
                set_s(c, 3, get_s(c, 3) + 1);
            } while (get_s(c, 3) < n);
            answer = stopped ? 0 : get_s(c, 3);
        }
    }
    RETURN(answer);
    for (int i = 0; i < 7; i++) set_s(c, i, sv[i]);
    set_return_address(c, ra); frame_free(c, 0x30);
}

SFA_FUNC(089F5820, lib_vfiprintf) { vfiprintf_run(c, VFI_START); }

/* Never reached (it follows the hex digits' jump): t7 to +120, then on with the octal digits. */
SFA_FUNC(089F5F94, lib_vfiprintf_octal) {
    *W(c->r[29] + 120) = c->r[15];
    vfiprintf_run(c, VFI_OCTAL);
}

/* (stream, format, arguments): the format is looked through for an item that needs floating
   point (e, f, g, E, G or L after a %'s flags and sizes): with one the full printing runs, else
   the one without. A 0x20 frame. */
SFA_FUNC(089F3FF0, lib_vfprintf_pick) {
    gaddr stream = ARG(0), format = ARG(1);
    uint32_t args = ARG(2);
    uint32_t ra = return_address(c);
    frame_alloc(c, 0x20);
    gaddr p = format;
    int32_t ch = S8(p);
    ARG(3) = *W(stream + 84);
    *W(frame_at(c, 16)) = ra;
    int floats = 0;
    while (ch != 0) {
        if (ch == 0x25 && S8(p + 1) != 0) {
            p++;
            ch = S8(p);
            while (ch < 65 && S8(p + 1) != 0) { p++; ch = S8(p); }
            if (ch == 'E' || ch == 'G' || ch == 'L' || ch == 'e' || ch == 'f' || ch == 'g') { floats = 1; break; }
        }
        p++;
        ch = S8(p);
    }
    c->r[8] = format; c->r[9] = args;
    ARG(0) = ARG(3); ARG(1) = stream; ARG(2) = format; ARG(3) = args;
    if (floats) { f_089F40E0(c); }
    else { f_089F5820(c); }
    set_return_address(c, ra); frame_free(c, 0x20);
}

/* (to, format, ...): sprintf: a stream that writes to memory at `to` with no end is made in the
   frame (at +20), the arguments given in registers are put where the rest follow (+120), the
   printing runs, and the text is closed with a 0. A 0x90 frame. */
SFA_FUNC(089F31AC, lib_sprintf) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    gaddr to = ARG(0);
    uint32_t ra = return_address(c);
    gaddr sp = frame_alloc(c, 0x90);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    *W(sp + 120) = ARG(2); *W(sp + 124) = ARG(3); *W(sp + 128) = t0; *W(sp + 132) = t1;
    *W(sp + 136) = t2; *W(sp + 140) = t3;
    *W(sp + 20) = to;
    *H(sp + 32) = 0x208;
    *W(sp + 36) = to;
    *W(sp + 28) = 0x7FFFFFFFu;
    *W(sp + 40) = 0x7FFFFFFFu;
    *W(sp + 104) = *W(REENT);
    *W(sp + 108) = ra;
    ARG(2) = sp + 0x78;
    ARG(0) = sp + 0x14;
    f_089F3FF0(c);
    ARG(0) = *W(sp + 20);
    *B(ARG(0)) = 0;
    set_return_address(c, ra); frame_free(c, 0x90);
}


void f_08804904(Cpu *c);
void f_088049C0(Cpu *c);
void f_088049DC(Cpu *c);
void hle_sceIoClose(Cpu *c);
void hle_sceIoRename(Cpu *c);
void hle_sceKernelLibcClock(Cpu *c);
void hle_sceKernelLibcGettimeofday(Cpu *c);
void hle_sceKernelLibcTime(Cpu *c);

/* A system call in a 0x10 frame whose return is the shared frame end that follows. */
static void sys_call_then(Cpu *c, void (*sys)(Cpu *), uint32_t back, void (*tail)(Cpu *)) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = back; sys(c);
    tail(c);
}

/* (old, new): rename a file (sceIoRename), the frame closed by 0x08804904. */
SFA_FUNC(088048F4, io_rename) { sys_call_then(c, hle_sceIoRename, 0x08804904u, f_08804904); }

/* (): the C library's clock(). */
SFA_FUNC(08804994, libc_clock) {
    frame_ra_in_at(c, 0x10, 0);
    call(c, hle_sceKernelLibcClock, 0x088049A4u);
    frame_out_at(c, 0x10, 0);
}

/* (t): the C library's time(), the frame closed by 0x088049C0. */
SFA_FUNC(088049B0, libc_time) { sys_call_then(c, hle_sceKernelLibcTime, 0x088049C0u, f_088049C0); }

/* (tv, tz): the C library's gettimeofday(), the frame closed by 0x088049DC. */
SFA_FUNC(088049CC, libc_gettimeofday) { sys_call_then(c, hle_sceKernelLibcGettimeofday, 0x088049DCu, f_088049DC); }

/* (tail, v0 the file or an error): the file closed (sceIoClose) and its result returned, or -9 when
 * it never opened (the 0x10 frame closed). */
SFA_FUNC(08804880, io_close_tail) {
    c->r[3] = 0xFFFFFFF7u;
    if ((int32_t)RESULT >= 0) {
        ARG(0) = RESULT;
        call(c, hle_sceIoClose, 0x08804890u);
        c->r[3] = RESULT;
    }
    c->r[31] = *W(c->r[29]);
    RETURN(c->r[3]);
    c->r[29] += 0x10;
}



void f_08804974(Cpu *c);
void hle_sceKernelFreePartitionMemory(Cpu *c);

/* (): the heap block (0x08ADF8CC) given back to the system (sceKernelFreePartitionMemory) and
 * forgotten, then the shared frame end 0x08804974. */
SFA_FUNC(08804958, heap_free) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = 0x08AE0000u;
    c->r[3] = *W(c->r[16] - 28724);
    *W(c->r[29] + 4) = c->r[31];
    ARG(0) = c->r[3];
    if (c->r[3] != 0) {
        call(c, hle_sceKernelFreePartitionMemory, 0x0880498Cu);
        *W(c->r[16] - 28724) = 0;
    }
    f_08804974(c);
}



void f_089F5820(Cpu *c);

/* (r, a, b): 0x089F5820 (r's +84, r, a, b). */
SFA_FUNC(089F57F8, f5820_with_84) {
    frame_ra_in(c);
    ARG(3) = ARG(2);
    ARG(2) = ARG(1);
    ARG(1) = ARG(0);
    ARG(0) = *W(ARG(1) + 84);
    call(c, f_089F5820, 0x089F5814u);
    frame_out(c);
}


void f_089F3430(Cpu *c);

/* (dst, begin, end, out_len): a number's text [begin, end] with the thousands grouped by
 * commas, built backwards in a stack buffer and copied to dst by 0x089F3430 (its length to
 * *out_len). The fraction after a '.' is left alone; a number with an exponent (e / E) is not
 * touched and begin is returned; missing arguments return 0; else dst. An fp frame of 0x30
 * with the buffer below it, keeping s0..s2. */
SFA_FUNC(089F54CC, number_group_digits) {
    frame_alloc(c, 0x30);
    uint32_t fp = frame_at(c, 0);
    *W(fp + 36) = get_reg(c, R_S8);
    set_reg(c, R_S8, fp);
    *W(fp + 24) = get_s(c, 0);
    uint32_t dst = ARG(0), begin = ARG(1), end = ARG(2);
    set_s(c, 0, dst);
    uint32_t len = end - begin + 10;
    ARG(0) = len;
    *W(fp + 28) = get_s(c, 1);
    set_reg(c, R_T0, len + 15);
    set_reg(c, R_T1, 0xFFFFFFF0u);
    set_s(c, 1, ARG(3));
    ARG(3) = get_reg(c, R_T0) & get_reg(c, R_T1);
    *W(fp + 32) = get_s(c, 2);
    *W(fp + 40) = return_address(c);
    frame_alloc(c, ARG(3));
    uint32_t w = frame_at(c, 0x10) + len - 1;      /* the buffer is filled from its end */
    ARG(3) = w;
    set_reg(c, R_T0, 0);
    if (dst == 0 || begin == 0 || end == 0) { RETURN(0); goto out; }

    /* Find the decimal point and any exponent. */
    *W(fp + 16) = 0;
    set_reg(c, R_T5, begin);
    *W(fp + 20) = end;
    set_reg(c, R_T3, 2);
    RETURN('e'); set_reg(c, R_V1, 'E'); set_reg(c, R_T4, '.');
    set_reg(c, R_T1, 0);                                  /* 0 none yet, 1 a point, 2 an exponent */
    set_reg(c, R_T6, end);                               /* where the point is */
    set_reg(c, R_T2, end < get_reg(c, R_T5));
    while (get_reg(c, R_T2) == 0 && get_reg(c, R_T1) != 2) {
        set_reg(c, R_T2, (uint32_t)S8(get_reg(c, R_T5)));
        if (get_reg(c, R_T2) == 'e' || get_reg(c, R_T2) == 'E') set_reg(c, R_T1, 2);
        else if (get_reg(c, R_T2) == '.') {
            set_reg(c, R_T6, get_reg(c, R_T5));
            if (get_reg(c, R_T1) == 0) set_reg(c, R_T1, 1);
        }
        set_reg(c, R_T5, get_reg(c, R_T5) + 1);
        set_reg(c, R_T2, end < get_reg(c, R_T5));
    }
    *W(fp + 16) = get_reg(c, R_T1);
    *W(fp + 20) = get_reg(c, R_T6);
    set_reg(c, R_T1, *W(fp + 16));
    set_reg(c, R_T2, begin < end);
    if (get_reg(c, R_T1) == 2) { RETURN(begin); goto out; }
    set_reg(c, R_T1, (uint32_t)S8(end));
    if (get_reg(c, R_T2) != 0) {
        /* Copy backwards, a comma before every third digit left of the point. */
        set_reg(c, R_T2, *W(fp + 20));
        set_reg(c, R_T3, 3);
        RETURN(',');
        uint32_t pos = end;
        do {
            *B(ARG(3)) = (uint8_t)get_reg(c, R_T1);
            set_reg(c, R_T1, get_reg(c, R_T2) < pos);
            ARG(3)--;
            if (get_reg(c, R_T1) == 0) {
                DIV(c, get_reg(c, R_T0), get_reg(c, R_T3));
                set_reg(c, R_T1, c->hi);
                if (get_reg(c, R_T1) == 0 && get_reg(c, R_T0) != 0) {
                    *B(ARG(3)) = ',';
                    ARG(3)--;
                    ARG(0)++;
                }
                set_reg(c, R_T0, get_reg(c, R_T0) + 1);
            }
            pos--;
            ARG(2) = pos;
            set_reg(c, R_V1, begin < pos);
            set_reg(c, R_T1, (uint32_t)S8(pos));
        } while (get_reg(c, R_V1) != 0);
    }
    set_s(c, 2, ARG(0) - 10);
    *B(ARG(3)) = (uint8_t)get_reg(c, R_T1);
    ARG(0) = dst; ARG(1) = ARG(3); ARG(2) = get_s(c, 2);
    call(c, f_089F3430, 0x089F5674u);
    *W(get_s(c, 1)) = get_s(c, 2);
    RETURN(get_s(c, 0));
out:
    frame_reset(c, get_reg(c, R_S8));
    frame_take_s(c, 24, 0);
    frame_take_s(c, 28, 1);
    frame_take_s(c, 32, 2);
    set_reg(c, R_S8, *W(frame_at(c, 36)));
    frame_take_ra(c, 40);
    frame_free(c, 0x30);
}


void f_08804880(Cpu *c);
void hle_sceKernelStderr(Cpu *c);

SFA_FUNC(088048A4, print_stderr_b) {
    call(c, hle_sceKernelStderr, 0x088048ACu);
    f_08804880(c);
}



void f_08804880(Cpu *c);
void f_088048A4(Cpu *c);
void hle_sceKernelStdin(Cpu *c);
void hle_sceKernelStdout(Cpu *c);

/* (fd): the print path's descriptor to handle (0 stdin, 1 stdout, 2 stderr by 0x088048A4,
 * others as they are), then the print at 0x08804880. Opens its 0x10 frame. */
SFA_FUNC(08804858, print_fd_handle) {
    c->r[29] -= 0x10;
    int32_t fd = (int32_t)ARG(0);
    c->r[3] = 1;
    *W(c->r[29]) = c->r[31];
    if (fd == 1) { call(c, hle_sceKernelStdout, 0x088048D4u); f_08804880(c); return; }
    c->r[3] = fd < 2;
    ARG(1) = 2;
    if (fd < 2) {
        if (fd != 0) RETURN((uint32_t)fd);
        else { call(c, hle_sceKernelStdin, 0x088048C4u); }
        f_08804880(c);
        return;
    }
    if (fd == 2) { f_088048A4(c); return; }
    RETURN((uint32_t)fd);
    f_08804880(c);
}



void f_089F3430(Cpu *c);
void f_089F351C(Cpu *c);
void f_089F370C(Cpu *c);
void f_089F3E94(Cpu *c);
void f_089F54CC(Cpu *c);
void f_089F7BB4(Cpu *c);
void f_089F8BCC(Cpu *c);
void f_089F8E84(Cpu *c);
void f_089F9488(Cpu *c);
void f_089FB8CC(Cpu *c);
void f_089FB928(Cpu *c);
void f_089FBAD8(Cpu *c);

/* n bytes at src to the stream s2: into its memory as far as there is room, or to its file
 * (0x089F3E94; file 0 of a stream with no flags becomes 1 first). a1 holds whether it writes to
 * memory (its flags' 0x200) and a2 its flags, as the code before leaves them; the three return
 * addresses are this place's three calls. VF_FLAGS: the flags are read again after it (a2, and
 * a1 & 0x200), as the next piece wants them; VF_TEXT: the item's text, whose length the original
 * reads back from +36. */
enum { VF_PLAIN, VF_FLAGS, VF_TEXT };

enum { VF_START, VF_OCTAL };

static void vf_put(Cpu *c, gaddr src, uint32_t n, uint32_t full, uint32_t part, uint32_t file, int mode)
{
    gaddr fp = c->r[18];
    if (ARG(1) != 0) {
        ARG(1) = *W(fp + 8);
        ARG(0) = (int32_t)n < (int32_t)ARG(1);
        ARG(2) = *W(fp);
        if (ARG(0) != 0) {
            ARG(0) = ARG(2); ARG(1) = src; ARG(2) = n;
            c->r[31] = full; f_089F3430(c);
            ARG(0) = *W(fp);
            if (mode == VF_TEXT) {
                ARG(1) = *W(c->r[29] + 36);
                ARG(2) = *W(fp + 8);
                ARG(0) += ARG(1);
                *W(fp) = ARG(0);
                ARG(0) = ARG(2) - ARG(1);
                *W(fp + 8) = ARG(0);
                return;
            }
            ARG(1) = *W(fp + 8);
            ARG(0) += n;
            *W(fp) = ARG(0);
            if (mode == VF_FLAGS) ARG(2) = (uint32_t)S16(fp + 12);
            ARG(0) = ARG(1) - n;
            *W(fp + 8) = ARG(0);
        } else {
            ARG(0) = ARG(2); ARG(2) = ARG(1); ARG(1) = src;
            c->r[31] = part; f_089F3430(c);
            ARG(0) = *W(fp);
            ARG(1) = *W(fp + 8);
            if (mode == VF_FLAGS) ARG(2) = (uint32_t)S16(fp + 12);
            ARG(0) += ARG(1);
            *W(fp) = ARG(0);
            *W(fp + 8) = 0;
        }
    } else {
        ARG(1) = (uint32_t)S16(fp + 14);
        ARG(0) = ARG(1);
        if (ARG(1) == 0 && ARG(2) == 0) {
            *H(fp + 14) = 1;
            ARG(1) = (uint32_t)S16(fp + 14);
            ARG(0) = ARG(1);
        }
        ARG(1) = src; ARG(2) = n; ARG(3) = 0;
        c->r[31] = file; f_089F3E94(c);
        if (mode == VF_FLAGS) ARG(2) = (uint32_t)S16(fp + 12);
    }
    if (mode == VF_FLAGS) ARG(1) = ARG(2) & 0x200;
}

/* An integer argument by the size flags (a1 the quad flag, as the code before leaves it): the
 * quad's low word into a2 (`quad_a2`) or a1, a long or int into a1, a short sign- or zero-
 * extended; a0 the arguments' next place. */
static void vf_int_arg(Cpu *c, int quad_a2, int sign_short)
{
    gaddr sp = c->r[29];
    int quad = ARG(1) != 0;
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
    ARG(1) = *W(ARG(0) - 4);
    *W(sp + 424) = ARG(0);
    if (is_short) ARG(1) = sign_short ? (uint32_t)(int32_t)(int16_t)ARG(1) : ARG(1) & 0xFFFF;
    if (quad_a2) ARG(2) = ARG(1);
}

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
    f_089F7BB4(c);
    *W(sp + 392) = 0;
    *W(sp + 468) = 0;
    *W(sp + 444) = 0x08AD8538u;                   /* sixteen blanks */
    *W(sp + 440) = 0x08AD8548u;                   /* sixteen zeroes */
    *W(sp + 404) = 0x08A0295Cu;                   /* "(null)" */
    *W(sp + 408) = 0x08A02948u;                   /* "0123456789abcdef" */
    ARG(1) = 0x08A02964u;                        /* "0123456789ABCDEF" */
    *W(sp + 400) = ARG(1);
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
        ARG(3) = *W(0x08AD89D0u);
        ARG(1) = c->r[30];
        ARG(2) = c->r[17];
        c->r[8] = c->r[22];
        f_089F8E84(c);
        c->r[16] = RESULT;
        if ((int32_t)c->r[16] <= 0) break;
        ARG(0) = *H(sp + 34);
        c->r[17] += c->r[16];
        if (ARG(0) == c->r[21]) { c->r[17] -= 1; break; }
    }
    c->r[19] = c->r[17] - c->r[20];
    ARG(3) = c->r[19];
    if (ARG(3) != 0) {
        ARG(2) = (uint32_t)S16(c->r[18] + 12);
        ARG(0) = ARG(2) & 0x200;
        ARG(1) = ARG(0);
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
    ARG(2) = c->r[17] + 1;
read_char:
    c->r[16] = (uint32_t)S8(c->r[17]);
    c->r[17] = ARG(2);
    ARG(3) = c->r[16] - 0x20;
    c->r[9] = ARG(3) < 0x59u;
dispatch:
    if (c->r[9] == 0) goto other;
    ARG(3) <<= 2;
    c->r[1] = *W(0x08A02A28u + ARG(3));          /* the jump table, by character from ' ' */
    switch ((int32_t)c->r[16]) {
    case ' ':
        ARG(0) = (uint32_t)S8(sp + 32);
        ARG(2) = c->r[17] + 1;
        if (ARG(0) == 0) { ARG(0) = 0x20; *B(sp + 32) = 0x20; }
        goto read_char;
    case '#': c->r[20] |= 1; ARG(2) = c->r[17] + 1; goto read_char;
    case '\'': c->r[20] |= 0x200; ARG(2) = c->r[17] + 1; goto read_char;
    case '*':
        ARG(0) = *W(sp + 424);
        ARG(2) = c->r[17] + 1;
        ARG(0) += 4;
        c->r[30] = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        if ((int32_t)c->r[30] >= 0) goto read_char;
        c->r[30] = 0u - c->r[30];
        ARG(1) = c->r[20] | 4;
        c->r[20] = ARG(1);
        goto read_char;
    case '-':
        ARG(2) = c->r[17] + 1;
        ARG(1) = c->r[20] | 4;
        c->r[20] = ARG(1);
        goto read_char;
    case '+': ARG(0) = 0x2B; *B(sp + 32) = 0x2B; ARG(2) = c->r[17] + 1; goto read_char;
    case '.':
        c->r[16] = (uint32_t)S8(ARG(2));
        ARG(2) = c->r[17] + 1;
        ARG(0) = 0x2A;
        c->r[17] = ARG(2);
        if (c->r[16] == ARG(0)) {
            ARG(0) = *W(sp + 424);
            ARG(2) = c->r[17] + 1;
            ARG(0) += 4;
            ARG(1) = *W(ARG(0) - 4);
            *W(sp + 424) = ARG(0);
            if ((int32_t)ARG(1) < 0) ARG(1) = 0xFFFFFFFFu;
            c->r[19] = ARG(1);
            goto read_char;
        }
        ARG(0) = (c->r[16] - 0x30) < 10u;
        ARG(1) = 0;
        while (ARG(0) != 0) {
            ARG(1) = ARG(1) * 10 + c->r[16];
            c->r[16] = (uint32_t)S8(ARG(2));
            ARG(2) = c->r[17] + 1;
            ARG(0) = c->r[16] - 0x30;
            ARG(1) -= 0x30;
            ARG(0) = ARG(0) < 10u;
            c->r[17] = ARG(2);
        }
        ARG(3) = c->r[16] - 0x20;
        c->r[9] = ARG(3) < 0x59u;
        if ((int32_t)ARG(1) < 0) ARG(1) = 0xFFFFFFFFu;
        c->r[19] = ARG(1);
        goto dispatch;
    case '0': c->r[20] |= 0x80; ARG(2) = c->r[17] + 1; goto read_char;
    case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
        ARG(1) = 0;
        do {
            ARG(1) = ARG(1) * 10 + c->r[16];
            c->r[16] = (uint32_t)S8(ARG(2));
            ARG(2) = c->r[17] + 1;
            ARG(0) = c->r[16] - 0x30;
            ARG(1) -= 0x30;
            ARG(0) = ARG(0) < 10u;
            c->r[17] = ARG(2);
        } while (ARG(0) != 0);
        ARG(3) = c->r[16] - 0x20;
        c->r[30] = ARG(1);                       /* the width */
        c->r[9] = ARG(3) < 0x59u;
        goto dispatch;
    case 'L': c->r[20] |= 8; ARG(2) = c->r[17] + 1; goto read_char;
    case 'h': c->r[20] |= 0x40; ARG(2) = c->r[17] + 1; goto read_char;
    case 'l':
        ARG(0) = (uint32_t)S8(c->r[17]);
        ARG(1) = 0x6C;
        ARG(2) = c->r[17] + 1;
        if (ARG(0) != ARG(1)) { c->r[20] |= 0x10; goto read_char; }
        c->r[17] = ARG(2);
        c->r[20] |= 0x20;
        ARG(2) = c->r[17] + 1;
        goto read_char;
    case 'q': c->r[20] |= 0x20; ARG(2) = c->r[17] + 1; goto read_char;
    case 'c':
        ARG(0) = *W(sp + 424);
        c->r[21] = sp + 0x28;
        ARG(0) += 4;
        ARG(1) = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        ARG(3) = 1;
        *B(c->r[21]) = (uint8_t)ARG(1);
        *W(sp + 36) = 1;
        ARG(0) = c->r[20] & 0x84;
        *B(sp + 32) = 0;
        ARG(1) = c->r[20] & 4;
        *W(sp + 452) = ARG(0);
        *W(sp + 460) = ARG(1);
        goto out;
    case 'D': case 'd': case 'i':
        if (c->r[16] == 'D') c->r[20] |= 0x10;
        ARG(1) = c->r[20] & 0x20;
        vf_int_arg(c, 1, 1);
        ARG(1) = ARG(2);
        c->r[31] = 1;
        if ((int32_t)ARG(1) < 0) {
            ARG(0) = 0x2D;
            ARG(1) = 0u - ARG(2);
            *B(sp + 32) = 0x2D;
        }
        ARG(3) = ARG(1) | c->r[19];
        goto digits;
    case 'e': case 'f': case 'g': case 'E': case 'G':
        goto floating;
    case 'n':
        /* the count so far, into the argument's place by its size */
        ARG(0) = c->r[20] & 0x20;
        ARG(1) = *W(sp + 468);
        if (ARG(0) == 0) {
            ARG(0) = c->r[20] & 0x10;
            int is_long = ARG(0) != 0;
            ARG(0) = c->r[20] & 0x40;
            if (!is_long && ARG(0) != 0) {
                ARG(0) = *W(sp + 424) + 4;
                ARG(2) = *W(ARG(0) - 4);
                *W(sp + 424) = ARG(0);
                *H(ARG(2)) = (uint16_t)ARG(1);
                goto next_text;
            }
        }
        ARG(0) = *W(sp + 424) + 4;
        ARG(2) = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        *W(ARG(2)) = ARG(1);
        goto next_text;
    case 'O': case 'o':
        if (c->r[16] == 'O') c->r[20] |= 0x10;
        ARG(1) = c->r[20] & 0x20;
        vf_int_arg(c, 0, 0);
        c->r[31] = 0;
        ARG(3) = ARG(1) | c->r[19];
        goto unsigned_digits;
    case 'p':
        ARG(0) = *W(sp + 424);
        ARG(2) = *W(sp + 408);
        ARG(0) += 4;
        ARG(1) = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        c->r[31] = 2;
        c->r[20] |= 2;
        *W(sp + 456) = ARG(2);
        c->r[16] = 0x78;
        ARG(3) = ARG(1) | c->r[19];
        goto unsigned_digits;
    case 's':
        ARG(0) = *W(sp + 424);
        ARG(1) = c->r[20] & 0x84;
        ARG(0) += 4;
        c->r[21] = *W(ARG(0) - 4);
        *W(sp + 424) = ARG(0);
        c->r[22] = *W(sp + 456);
        ARG(0) = c->r[20] & 4;
        *W(sp + 452) = ARG(1);
        *W(sp + 460) = ARG(0);
        if (c->r[21] == 0) c->r[21] = *W(sp + 404);
        ARG(0) = c->r[21];
        if ((int32_t)c->r[19] < 0) {
            f_089F351C(c);
            *W(sp + 36) = RESULT;
            ARG(3) = RESULT;
        } else {
            /* at most the precision, up to a 0 */
            ARG(1) = 0;
            ARG(2) = c->r[19];
            f_089F9488(c);
            ARG(1) = RESULT;
            ARG(3) = ARG(1) - c->r[21];
            if (ARG(1) == 0) { *W(sp + 36) = c->r[19]; ARG(3) = c->r[19]; }
            else {
                ARG(0) = (int32_t)c->r[19] < (int32_t)ARG(3);
                *W(sp + 36) = ARG(3);
                if (ARG(0) != 0) { *W(sp + 36) = c->r[19]; ARG(3) = c->r[19]; }
            }
        }
        *W(sp + 456) = c->r[22];
        *B(sp + 32) = 0;
        goto out;
    case 'U': case 'u':
        if (c->r[16] == 'U') c->r[20] |= 0x10;
        ARG(1) = c->r[20] & 0x20;
        c->r[22] = *W(sp + 456);
        vf_int_arg(c, 0, 0);
        c->r[31] = 1;
        *W(sp + 456) = c->r[22];
        ARG(3) = ARG(1) | c->r[19];
        goto unsigned_digits;
    case 'X': case 'x':
        c->r[22] = *W(sp + (c->r[16] == 'X' ? 400 : 408));
        ARG(1) = c->r[20] & 0x20;
        ARG(3) = c->r[20] & 1;
        vf_int_arg(c, 1, 0);
        ARG(0) = ARG(3);
        ARG(1) = ARG(2);
        *W(sp + 456) = c->r[22];
        c->r[31] = 2;
        ARG(3) = ARG(1) | c->r[19];
        if (ARG(0) != 0 && ARG(2) != 0) c->r[20] |= 2;   /* # with a value: 0x */
        goto unsigned_digits;
    default:
        goto other;
    }

floating:
    /* e f g E G: the double, by 0x089F370C into text */
    ARG(0) = c->r[20] & 1;
    ARG(1) = c->r[20] & 0x84;
    *W(sp + 448) = ARG(0);
    ARG(2) = c->r[20] & 4;
    *W(sp + 452) = ARG(1);
    c->r[21] = 0;
    *W(sp + 460) = ARG(2);
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[19] == ARG(0)) c->r[19] = 6;
    ARG(0) = *W(sp + 424);
    ARG(1) = ARG(0) & 7;                         /* (8-aligned) */
    ARG(0) += ARG(1) + 8;
    ARG(3) = *W(ARG(0) - 4);
    ARG(2) = *W(ARG(0) - 8);
    *W(sp + 424) = ARG(0);
    ARG(0) = 0x67;
    *W(sp + 436) = ARG(3);
    if (c->r[16] != ARG(0)) {
        ARG(0) = 0x47;
        *W(sp + 432) = ARG(2);
        if (c->r[16] != ARG(0)) goto float_text;
        *W(sp + 436) = ARG(3);
    }
    /* g / G: f style when the exponent is within the limit at 0x08AD8558 and below the precision,
       else e (E for G) */
    *W(sp + 432) = ARG(2);
    ARG(0) = 0x08AE0000u;
    c->r[9] = *W(0x08AD850Cu);
    c->r[8] = *W(0x08AD8508u);
    ARG(1) = ARG(3);
    ARG(0) = ARG(2);
    ARG(3) = c->r[9];
    ARG(2) = c->r[8];
    f_089FB8CC(c);        /* compared with the double at 0x08AD8508 */
    ARG(0) = 0x08AE0000u;
    if (RESULT == 0) {
        ARG(3) = *W(0x08AD8514u);
        ARG(2) = *W(0x08AD8510u);
    } else {
        c->r[23] = *W(sp + 436);
        c->r[22] = *W(sp + 432);
        ARG(3) = *W(0x08AD850Cu);
        ARG(2) = *W(0x08AD8508u);
        ARG(1) = c->r[23];
        ARG(0) = c->r[22];
        f_089FB8CC(c);
        if ((int32_t)RESULT < 0) {
            ARG(1) = *W(sp + 436);
            ARG(0) = *W(sp + 432);
            f_089FBAD8(c);  /* negated: its magnitude */
            c->r[23] = c->r[3];
            c->r[22] = RESULT;
        }
        ARG(1) = c->r[23];
        ARG(0) = c->r[22];
        f_089F8BCC(c);    /* its exponent (0x089F8BCC) */
        ARG(3) = c->r[3];
        ARG(2) = RESULT;
    }
    *W(sp + 420) = ARG(3);
    *W(sp + 416) = ARG(2);
    ARG(0) = 0x08AE0000u;
    c->r[9] = *W(0x08AD855Cu);
    c->r[8] = *W(0x08AD8558u);
    ARG(1) = ARG(3);
    ARG(0) = ARG(2);
    c->r[21] = 0x66;
    ARG(3) = c->r[9];
    ARG(2) = c->r[8];
    f_089FB8CC(c);        /* the exponent against the double at 0x08AD8558 */
    {
        int below = (int32_t)RESULT < 0;
        ARG(1) = 0x45;
        if (!below) {
            ARG(0) = c->r[19];
            f_089FB928(c);    /* the precision as a double */
            ARG(1) = *W(sp + 420);
            ARG(0) = *W(sp + 416);
            ARG(3) = c->r[3];
            ARG(2) = RESULT;
            f_089FB8CC(c);
            if ((int32_t)RESULT < 0) { c->r[16] = c->r[21]; goto g_style_set; }   /* f */
            ARG(1) = 0x45;
        }
        ARG(0) = 0x67;
        if (c->r[16] == ARG(0)) ARG(1) = 0x65;   /* e (E for G) */
        c->r[21] = ARG(1);
        c->r[16] = c->r[21];
    }
g_style_set:
    c->r[21] = 1;
float_text:
    ARG(0) = *W(sp + 448);
    ARG(3) = c->r[16] << 24;
    if (ARG(0) != 0) {                            /* #: precision at least 1, trailing zeroes kept */
        if (c->r[19] == 0) c->r[19] = 1;
        c->r[21] = 0;
        ARG(3) = c->r[16] << 24;
    }
    ARG(1) = *W(sp + 436);
    ARG(0) = *W(sp + 432);
    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 24);
    ARG(2) = c->r[19];
    c->r[9] = sp + 0x20;
    c->r[8] = c->r[21];
    f_089F370C(c);
    c->r[21] = RESULT;
    ARG(0) = c->r[21];
    f_089F351C(c);
    *W(sp + 36) = RESULT;
    ARG(0) = c->r[20] & 0x200;
    ARG(3) = RESULT;
    if (ARG(0) == 0) goto out;
    ARG(2) = c->r[21] + ARG(3);
    ARG(0) = c->r[21];
    ARG(3) = sp + 0x24;
    ARG(1) = c->r[21];
    f_089F54CC(c);        /* digits in groups */
    c->r[21] = RESULT;
    ARG(3) = *W(sp + 36);
    goto out;

unsigned_digits:
    *B(sp + 32) = 0;
digits:
    /* the value (a1) in its base, backwards from +388 */
    c->r[22] = *W(sp + 456);
    *W(sp + 464) = c->r[19];
    if ((int32_t)c->r[19] >= 0) c->r[20] &= 0xFFFFFF7Fu;   /* a precision: no zeroes */
    ARG(0) = c->r[20] & 0x84;
    ARG(2) = c->r[20] & 4;
    *W(sp + 452) = ARG(0);
    c->r[21] = sp + 0x184;
    *W(sp + 460) = ARG(2);
    if (ARG(3) == 0) goto digits_done;           /* 0 with precision 0: no digits */
    {
        int over0 = (int32_t)c->r[31] > 0;
        ARG(0) = (int32_t)c->r[31] < 2;
        if (!over0) {
            if ((int32_t)c->r[31] >= 0) { *W(sp + 456) = c->r[22]; goto octal; }
            c->r[21] = *W(sp + 396);
            goto bad_base;
        }
        int dec = ARG(0) != 0;
        ARG(0) = ARG(1) < 10u;
        if (dec) goto decimal;
        ARG(0) = (int32_t)c->r[31] < 3;
        if (ARG(0) == 0) { c->r[21] = *W(sp + 396); goto bad_base; }
        ARG(0) = ARG(1) & 0xF;
        goto hex;
    }
bad_base:
    *W(sp + 456) = c->r[22];
    ARG(0) = c->r[21];
    f_089F351C(c);
    *W(sp + 36) = RESULT;
    ARG(3) = RESULT;
    goto out;
octal:
    /* (0x089F4A9C) */
    ARG(2) = c->r[20] & 1;
    do {
        ARG(0) = (ARG(1) & 7) + 0x30;
        c->r[21] -= 1;
        ARG(1) >>= 3;
        *B(c->r[21]) = (uint8_t)ARG(0);
    } while (ARG(1) != 0);
    c->r[22] = *W(sp + 456);
    if (ARG(2) == 0) goto digits_done;
    ARG(0) = (uint32_t)S8(c->r[21]);
    ARG(1) = 0x30;
    if (ARG(0) == ARG(1)) { *W(sp + 456) = c->r[22]; goto digits_stored; }
    c->r[21] -= 1;
    *B(c->r[21]) = 0x30;                          /* #: a leading 0 */
    goto digits_done;
decimal:
    ARG(2) = 10;
    while (ARG(0) == 0) {
        DIVU(c, ARG(1), ARG(2));
        c->r[21] -= 1;
        ARG(0) = c->hi;
        DIVU(c, ARG(1), ARG(2));
        ARG(0) += 0x30;
        *B(c->r[21]) = (uint8_t)ARG(0);
        ARG(1) = c->lo;
        ARG(0) = ARG(1) < 10u;
    }
    ARG(0) = ARG(1) + 0x30;
    c->r[21] -= 1;
    *B(c->r[21]) = (uint8_t)ARG(0);
    goto digits_done;
hex:
    for (;;) {
        ARG(0) = (uint32_t)S8(c->r[22] + ARG(0));
        c->r[21] -= 1;
        ARG(1) >>= 4;
        *B(c->r[21]) = (uint8_t)ARG(0);
        if (ARG(1) == 0) break;
        ARG(0) = ARG(1) & 0xF;
    }
digits_done:
    *W(sp + 456) = c->r[22];
digits_stored:
    ARG(0) = 1;
    ARG(1) = sp + 0x184;
    if (c->r[31] == ARG(0)) {
        ARG(0) = c->r[20] & 0x200;
        ARG(3) = ARG(1) - c->r[21];
        if (ARG(0) != 0) {
            ARG(2) = ARG(1);
            ARG(0) = sp + 0x28;
            ARG(3) = sp + 0x24;
            ARG(1) = c->r[21];
            f_089F54CC(c);    /* digits in groups */
            c->r[21] = RESULT;
            ARG(3) = *W(sp + 36);
            goto out;
        }
    } else ARG(3) = ARG(1) - c->r[21];
    *W(sp + 36) = ARG(3);
    goto out;

other:
    /* any other character prints as itself; the format's end ends it */
    c->r[21] = sp + 0x28;
    if (c->r[16] == 0) { ARG(0) = (uint32_t)S16(c->r[18] + 12); goto done; }
    ARG(3) = 1;
    *B(c->r[21]) = (uint8_t)c->r[16];
    *W(sp + 36) = 1;
    ARG(0) = c->r[20] & 0x84;
    *B(sp + 32) = 0;
    ARG(1) = c->r[20] & 4;
    *W(sp + 452) = ARG(0);
    *W(sp + 460) = ARG(1);

out:
    /* out it goes: blanks, the sign or 0x, zeroes to the width, zeroes to the precision, the
       text, blanks; s6 the item's whole size */
    c->r[9] = *W(sp + 464);
    ARG(2) = (uint32_t)S16(c->r[18] + 12);
    ARG(0) = (int32_t)ARG(3) < (int32_t)c->r[9];
    ARG(1) = ARG(2) & 0x200;
    c->r[10] = (uint32_t)S8(sp + 32);
    if (ARG(0) == 0) c->r[9] = ARG(3);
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
    ARG(3) = sp + 0x184;
    c->r[9] = sp + 0x20;
    if (c->r[10] != 0) vf_put(c, c->r[9], 1, 0x089F4DBCu, 0x089F4DF0u, 0x089F4E40u, VF_FLAGS);
    else {
        ARG(0) = c->r[20] & 2;
        if (ARG(0) != 0) {
            ARG(0) = 0x30;
            *B(sp + 388) = 0x30;
            *B(sp + 389) = (uint8_t)c->r[16];
            vf_put(c, ARG(3), 2, 0x089F4E84u, 0x089F4EB8u, 0x089F4F0Cu, VF_FLAGS);
        }
    }
    ARG(3) = *W(sp + 452);
    ARG(0) = 0x80;
    c->r[20] = 1;
    if (ARG(3) == ARG(0)) {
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
    ARG(3) = *W(sp + 36);
    c->r[16] -= ARG(3);
    c->r[19] = *W(sp + 440);
    if ((int32_t)c->r[16] > 0) {
        ARG(0) = (int32_t)c->r[16] < 17;
        while (ARG(0) == 0) {
            vf_put(c, c->r[19], 16, 0x089F50ECu, 0x089F5120u, 0x089F5168u, VF_FLAGS);
            c->r[16] -= 16;
            ARG(0) = (int32_t)c->r[16] < 17;
        }
        vf_put(c, c->r[19], c->r[16], 0x089F51A8u, 0x089F51E0u, 0x089F5230u, VF_FLAGS);
        ARG(3) = *W(sp + 36);
    }
    vf_put(c, c->r[21], ARG(3), 0x089F5264u, 0x089F5294u, 0x089F52D8u, VF_TEXT);
    ARG(0) = *W(sp + 460);
    ARG(1) = c->r[22];
    if (ARG(0) != 0) {
        c->r[16] = c->r[30] - c->r[22];
        if ((int32_t)c->r[16] > 0) {
            ARG(2) = (uint32_t)S16(c->r[18] + 12);
            ARG(0) = (int32_t)c->r[16] < 17;
            ARG(1) = ARG(2) & 0x200;
            while (ARG(0) == 0) {
                vf_put(c, c->r[23], 16, 0x089F5328u, 0x089F535Cu, 0x089F53A4u, VF_FLAGS);
                c->r[16] -= 16;
                ARG(0) = (int32_t)c->r[16] < 17;
            }
            vf_put(c, c->r[23], c->r[16], 0x089F53E4u, 0x089F5410u, 0x089F5454u, VF_PLAIN);
            ARG(1) = c->r[22];
        }
    }
    ARG(0) = (int32_t)ARG(1) < (int32_t)c->r[30];
    if (ARG(0) != 0) ARG(1) = c->r[30];          /* the larger of the item and the width */
    ARG(0) = *W(sp + 468) + ARG(1);
    *W(sp + 468) = ARG(0);
    goto next_text;

done:
    /* the end: a file stream is flushed (0x089F3E94 with no bytes, flush 1) */
    ARG(0) &= 0x200;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[18] + 14);
        ARG(1) = 0;
        ARG(2) = 0;
        ARG(3) = 1;
        f_089F3E94(c);
    }
    RETURN(*W(sp + 468));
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
