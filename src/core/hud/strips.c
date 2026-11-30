/* The strips drawn every frame: ten 0x18-byte records from 0x092DF840 (+0 in use, +1 shown, +6 / +10
 * the place, +12 the kind, +16, +20).
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

void f_089E4F94(Cpu *c);   /* (kind, x, y, +16, +20): a strip drawn */
void f_088E3550(Cpu *c);   /* (): whether the link holds it */
void f_088D7E80(Cpu *c);   /* (): net_flag_59 */
void f_088E3FE0(Cpu *c);

#define STRIPS         0x092DF840u
#define STRIP_SIZE     0x18
#define STRIP_COUNT    10

/* Each strip in use and shown is drawn; with neither the link (0x088E3550) nor the network's flag
   (0x088D7E80) holding it, it is then given up and 0x088E3FE0 runs. */
SFA_FUNC(0880F2FC, strips_draw) {
    gaddr strip = STRIPS;
    for (uint32_t left = STRIP_COUNT; left != 0; left--, strip += STRIP_SIZE) {
        if (*B(strip) == 0 || *B(strip + 1) == 0) continue;
        ARG(0) = *B(strip + 12);
        ARG(1) = (uint32_t)(int32_t)S16(strip + 6);
        ARG(2) = (uint32_t)(int32_t)S16(strip + 10);
        ARG(3) = *W(strip + 16);
        ARG(4) = *B(strip + 20);
        f_089E4F94(c);
        f_088E3550(c);
        if (c->r[2] != 0) continue;
        f_088D7E80(c);
        if (c->r[2] != 0) continue;
        *B(strip) = 0;
        f_088E3FE0(c);
    }
}

/* ---- the text lines drawn every frame ---------------------------------------------------------- */

void f_08812284(Cpu *c);   /* (line): a text line drawn */

#define TEXT_LINES     0x092DF930u   /* four 20-byte lines: +0 in use, +1 its characters */

/* Each text line in use with characters is drawn; with neither the link nor the network's flag
   holding it, it is then given up and 0x088E3FE0 runs. */
SFA_FUNC(0880F278, text_lines_draw) {
    gaddr line = TEXT_LINES;
    for (uint32_t left = 4; left != 0; left--, line += 0x14) {
        if (*B(line) == 0 || *B(line + 1) == 0) continue;
        ARG(0) = line; f_08812284(c);
        f_088E3550(c);
        if (c->r[2] != 0) continue;
        f_088D7E80(c);
        if (c->r[2] != 0) continue;
        *B(line) = 0;
        f_088E3FE0(c);
    }
}

/* ---- the combo texts and the play time ------------------------------------------------------------- */

void f_08832728(Cpu *c);   /* (fighter, x, y): its combo text */
void f_088D7C4C(Cpu *c);   /* (0): whether the time shows */
void f_0883296C(Cpu *c);   /* (text, hours, minutes, seconds): the time written out */
void f_0880A6CC(Cpu *c);   /* (text, kind, x, y, n): a text drawn */

#define F_COMBO_SHOWS  412           /* s8: 0 hidden, else the hits shown plus one */
#define PLAY_TIME      (0x08E75910u + 141)   /* GAME + 141 .. 143: hours, minutes, seconds */
#define TIME_TEXT      0x08A0F7F5u
#define BATTLE_NO_TIME (0x092E1228u + 36)    /* s8 */

/* (x, y): in the fight proper (x's first three halves 1, 2, 3) both fighters' combo texts show,
   unless y's +36: x's +89 plus one (1 for none); drawn at 0x20 / 0x40 and 0x100 / 0x108 unless y's
   +23. */
SFA_FUNC(08832678, combo_texts) {
    gaddr x = ARG(0), y = ARG(1);
    if (*H(x) != 1 || *H(x + 2) != 2 || *H(x + 4) != 3) return;
    int32_t shows = 0;
    if (S8(y + 36) == 0) shows = S8(x + 89) == 0 ? 1 : (int8_t)(S8(x + 89) + 1);
    *B(fighter_at(1) + F_COMBO_SHOWS) = (uint8_t)shows;
    *B(fighter_at(0) + F_COMBO_SHOWS) = (uint8_t)shows;
    if (S8(y + 23) != 0) return;
    CALL3(f_08832728, fighter_at(0), 0x20, 0x40);
    CALL3(f_08832728, fighter_at(1), 0x100, 0x108);
}

/* The play time: unless the battle hides it, and when 0x088D7C4C says so, written out and drawn at
   0x128 / 0xB8. */
SFA_FUNC(08832BB0, time_on_screen) {
    if (S8(BATTLE_NO_TIME) != 0) return;
    if (CALL1(f_088D7C4C, 0) == 0) return;
    CALL4(f_0883296C, TIME_TEXT, (uint32_t)(int32_t)S8(PLAY_TIME), (uint32_t)(int32_t)S8(PLAY_TIME + 1),
          (uint32_t)(int32_t)S8(PLAY_TIME + 2));
    CALL5(f_0880A6CC, TIME_TEXT, 1, 0x128, 0xB8, 3);
}

void f_0880E788(Cpu *c);   /* (x0, y0, x1, y1, colour, depth): a rectangle */

#define FRAME_BYTE     (0x08E75910u + 32)   /* u8: the frame counter */

/* (x, y, w, h, colour, depth): the rectangle with its alpha pulsing by the frame counter (its size as a
   signed byte) + 0x30. */
SFA_FUNC(088D6D74, rect_pulse) {
    int32_t x = (int32_t)ARG(0), y = (int32_t)ARG(1), w = (int32_t)ARG(2), h = (int32_t)ARG(3);
    uint32_t colour = ARG(4), depth = ARG(5);
    int32_t alpha = (int8_t)*B(FRAME_BYTE);
    if (alpha < 0) alpha = (int8_t)-alpha;
    ARG(0) = (uint32_t)(int32_t)(int16_t)x; ARG(1) = (uint32_t)(int32_t)(int16_t)y;
    ARG(2) = (uint32_t)(int32_t)(int16_t)(w + x); ARG(3) = (uint32_t)(int32_t)(int16_t)(h + y);
    ARG(4) = ((uint32_t)alpha << 24) + (colour & 0x00FFFFFFu) + 0x30000000u;
    ARG(5) = depth;
    c->r[2] = (uint32_t)h;
    f_0880E788(c);
}

/* ---- the two black side bands ---- */

#define BANDS          0x08AD92F0u   /* four vertices of 12 bytes: x, y, depth (s16), colour (u32 at +8) */
#define BAND_EDGE      0x08E75A04u   /* float: where the left band ends */
#define BAND_SCALE     0x08E759E8u   /* float: the screen's width scale */

void f_089E10D8(Cpu *c);   /* (vertices, 4, 0): a flat quad drawn */

static float float_at(gaddr a) { uint32_t w = RW(a); float f; memcpy(&f, &w, 4); return f; }

/* One band from x `left` to x `right`, y 8 - 0xE8 at depth 0x15, black. */
static void band(Cpu *c, int32_t left, int32_t right) {
    gaddr v = BANDS;
    for (int i = 0; i < 4; i++) {
        *W(v + i * 12 + 8) = 0xFF000000u;
        *H(v + i * 12) = (uint16_t)(i == 0 || i == 1 ? left : right);
        *H(v + i * 12 + 2) = i == 0 || i == 2 ? 8 : 0xE8;
        *H(v + i * 12 + 4) = 0x15;
    }
    ARG(0) = v; ARG(1) = 4; ARG(2) = 0; f_089E10D8(c);
}

/* Each frame: two black bands, from x -0x30 to the left edge, and from the left edge plus 384 x the
   width scale to x 0x1B0. */
SFA_FUNC(0880A930, side_bands) {
    float edge = float_at(BAND_EDGE);
    band(c, -0x30, CVT_TRUNC(c, edge));
    band(c, CVT_TRUNC(c, edge + float_at(BAND_SCALE) * 384.0f), 0x1B0);
}
