/* Palette lists: the library's lists of colour copies a screen or effect runs.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_089E11C8(Cpu *c);   /* (to, from, bytes): memcpy of colours */

#define PALETTE_STATE  0x09358BE0u   /* +284 the colour bank, +288 the palette lists */
#define PALETTE_RAM    0x092DF980u   /* 32 bytes a palette line */
#define PALETTES_DIRTY (0x092E0000u + 2432)   /* set when the palettes changed */

/* (n): palette list n: 4-byte entries (flags, to, from, count; bit 0x80 the last); each with no low
   flag bits copies count x 16 colours from the bank's line `from` to line `to` and marks the palettes
   changed. The registers the PSP code leaves (a2, a3, t0) are left the same. */
SFA_FUNC(089E0254, palette_list_copy) {
    int32_t n = (int16_t)ARG(0);
    gaddr entry = *W(*W(PALETTE_STATE + 288) + ((uint32_t)n << 2));
    if (entry == 0) return;
    for (;;) {
        uint32_t flags = *B(entry), to = *B(entry + 1), from = *B(entry + 2), count = *B(entry + 3);
        entry += 4;
        if ((flags & 0x7F) == 0) {
            uint32_t bank = *W(PALETTE_STATE + 284);
            ARG(3) = bank; ARG(4) = (to << 5) + PALETTE_RAM;
            ARG(0) = ARG(4); ARG(1) = bank + (from << 5); ARG(2) = count << 4; f_089E11C8(c);
            *W(PALETTES_DIRTY) = 1;
        }
        ARG(2) = entry + 1;
        if (flags & 0x80) break;
    }
}

void f_089E1234(Cpu *c);   /* (n, palette): a texture's palette */

/* (pairs): for each byte pair (n, palette) up to n = 0xFF, texture n + 0xA0 takes the palette. */
SFA_FUNC(088199CC, texture_palettes) {
    for (gaddr p = ARG(0); *B(p) != 0xFF; p += 2) {
        ARG(0) = *B(p) + 0xA0u; ARG(1) = *B(p + 1); f_089E1234(c);
    }
}

/* ---- a palette animation, a portrait's colours ----------------------------------------------------- */

void f_088231C8(Cpu *c);   /* (object): freed */

#define GAME           0x08E75910u
#define G_HALT_93      93            /* s8 */
#define G_HALT_94      94            /* s8 */
#define PALETTE_LINE_3F (PALETTE_RAM + 0x3F * 32)
#define PORTRAIT_ENTRIES 0x09525DE8u   /* a pointer to 20-byte entries */
#define PORTRAIT_PICTURES 0x08ACCC36u  /* by +73 */
#define PORTRAIT_COLOURS 0x09335A00u   /* 32-byte rows */

/* (line, colours): 16 colours into a palette line, the palettes marked changed. */
static void palette_line_copy(Cpu *c, gaddr line, gaddr colours) {
    CALL3(f_089E11C8, line, colours, 0x10);
    *W(PALETTES_DIRTY) = 1;
}

/* (animation, timer): until the timer's +2 reaches the animation's +119, every +82 frames (not while
   GAME + 93 / 94 halt it) it steps through its list (+92: frames, rows on) of 32-byte colour rows (+88),
   the row copied into palette line +73; after that its last colours (+117 of the timer's +292 list,
   unless 0xFF) go into line 0x3F and it is freed. */
SFA_FUNC(089CD120, palette_anim_step) {
    gaddr anim = ARG(0), timer = ARG(1);
    if (S16(timer + 2) < (int16_t)*B(anim + 119)) {
        if (S8(GAME + G_HALT_93) != 0 || S8(GAME + G_HALT_94) != 0) return;
        gaddr rows = *W(anim + 88), list = *W(anim + 92);
        int16_t left = (int16_t)(S16(anim + 82) - 1);
        *H(anim + 82) = (uint16_t)left;
        if (left == 0) {
            int32_t step = S8(list + 1);
            *W(anim + 88) = rows + ((uint32_t)step << 5);
            list += (uint32_t)(step * 2);
            *W(anim + 92) = list;
            *H(anim + 82) = (uint16_t)(int32_t)S8(list);
        }
        palette_line_copy(c, PALETTE_RAM + ((uint32_t)S8(anim + 73) << 5), rows);
        return;
    }
    uint32_t last = *B(anim + 117);
    if (last != 0xFF) palette_line_copy(c, PALETTE_LINE_3F, *W(*W(timer + 292) + (last << 2)));
    CALL1(f_088231C8, anim);
}

/* (portrait): the next state, its owner's +24, +14 and facing, 0x40 / 0x14 from it, +12 = 1, colour
   0x16, +164 = 1, palette slot 0xE + its number (+10) mod 6; from its entry +73 and its picture (+84),
   +148 = 3; the colours for its +73 and the entry's +9 into its palette line. */
SFA_FUNC(088BC520, portrait_colours) {
    gaddr portrait = ARG(0), owner = *W(portrait + 88);
    uint32_t n = *B(portrait + 10), slot = n % 6;
    *B(portrait + 4) = (uint8_t)(*B(portrait + 4) + 1);
    *B(portrait + 9) = 0;
    *H(portrait + 24) = *H(owner + 24);
    *B(portrait + 14) = *B(owner + 14);
    *B(portrait + 11) = *B(owner + 11);
    *H(portrait + 18) = (uint16_t)(S16(owner + 18) + 0x40);
    *H(portrait + 22) = (uint16_t)(S16(owner + 22) + 0x14);
    *B(portrait + 12) = 1;
    *H(portrait + 86) = 0x16;
    *W(portrait + 164) = 1;
    *B(portrait + 13) = (uint8_t)(slot + 0xE);
    gaddr entry = *W(PORTRAIT_ENTRIES) + 20 * n;
    *B(portrait + 73) = (uint8_t)S8(entry + 8);
    int32_t look = S8(portrait + 73);
    *W(portrait + 148) = 3;
    *H(portrait + 84) = (uint16_t)(*B(PORTRAIT_PICTURES + (uint32_t)look) + 2);
    uint32_t row = ((uint32_t)(42 * (S8(entry + 9) >> 1) + look + 0xD) & 0xFFFF) << 5;
    palette_line_copy(c, PALETTE_RAM + ((slot + 0xE) << 5), PORTRAIT_COLOURS + row);
}

/* ---- a few palettes loaded by number ------------------------------------------------------------ */

#include "../select/slot_tables.h"

void f_0880AEA8(Cpu *c);   /* (list, colours, 0, line, lines): palettes loaded */

static void lines_from(Cpu *c, uint32_t list, gaddr colours, uint32_t line, uint32_t lines) {
    ARG(0) = list; ARG(1) = colours; ARG(2) = 0; ARG(3) = line; c->r[8] = lines; f_0880AEA8(c);
}

/* Six lines from 0x08A03C00 into line 0x15. */
SFA_FUNC(0880AEE4, palette_08A03C00) { lines_from(c, 0, 0x08A03C00u, 0x15, 6); }
/* One line from 0x08A328B8 into line 0x20 (list 1). */
SFA_FUNC(088AA8B4, palette_08A328B8) { lines_from(c, 1, 0x08A328B8u, 0x20, 1); }
/* (n, line, lines): list 8's palettes from its n-th into `line`. */
SFA_FUNC(088969BC, palette_fighter_0) {
    uint32_t n = ARG(0), line = ARG(1), lines = ARG(2);
    lines_from(c, 0, *W(list_palettes_at(8)) + n * 32, line, lines);
}
/* (-, colour): list 13's colour choice (eight lines each) into line 0. */
SFA_FUNC(0889DB48, palette_colour_52) { lines_from(c, 0, *W(list_palettes_at(13)) + (ARG(1) << 8), 0, 8); }

/* ---- the palette copy every colour change goes through ------------------------------------------ */

void f_089E11C8(Cpu *c);   /* (to, from, count): half-words copied */

/* (-, colours, -, line, lines): `lines` lines of 16 colours from `colours` into palette line `line`,
   and the palettes marked as changed. */
SFA_FUNC(0880AEA8, palette_load) {
    ARG(0) = PALETTE_RAM + (ARG(3) << 5);
    ARG(2) = c->r[8] << 4;
    f_089E11C8(c);
    ARG(0) = 1; ARG(1) = 0x092E0000u;   /* as the PSP code leaves them */
    *W(PALETTES_DIRTY) = 1;
}

/* (a, n, line, lines) as s8s: `lines` lines from the n-th of 0x08A2C7A8 into `line`. */
SFA_FUNC(088AC488, palette_08A2C7A8) {
    int32_t a = (int8_t)ARG(0), n = (int8_t)ARG(1), line = (int8_t)ARG(2), lines = (int8_t)ARG(3);
    c->r[9] = (uint32_t)a;
    ARG(0) = 1; ARG(1) = 0x08A2C7A8u + (uint32_t)n * 32; ARG(2) = (uint32_t)a; ARG(3) = (uint32_t)line;
    c->r[8] = (uint32_t)lines;
    f_0880AEA8(c);
}

/* ---- the palettes uploaded each frame ---- */

#define PALETTES_DIRTY 0x092E0980u   /* u32 */
#define PALETTES_ALL   0x092DF980u   /* 0x800 colours */
#define PALETTES_SENT  0x092E12E0u   /* the copy uploaded */
#define PALETTES_TO_SEND 0x092E12D8u /* u32 */

void f_089E11C8(Cpu *c);   /* (to, from, count): colours copied */
void f_089E1254(Cpu *c);   /* (first, count, colours): uploaded */

/* Each frame: when the palettes changed, all 0x800 colours copied and marked to send; when marked,
   uploaded. */
/* (wrapped by extensions/anthology_rules.c: a super finish's line 0x3F in Hyper's colours, every frame) */
SFA_FUNC_WRAPPED(0880B74C, palettes_upload, anthology_finish_upload) {
    if (*W(PALETTES_DIRTY) != 0) {
        *W(PALETTES_DIRTY) = 0;
        *W(PALETTES_TO_SEND) = 1;
        ARG(0) = PALETTES_SENT; ARG(1) = PALETTES_ALL; ARG(2) = 0x800; f_089E11C8(c);
    }
    if (*W(PALETTES_TO_SEND) != 0) {
        *W(PALETTES_TO_SEND) = 0;
        ARG(0) = 0; ARG(1) = 0x800; ARG(2) = PALETTES_SENT; f_089E1254(c);
    }
}
