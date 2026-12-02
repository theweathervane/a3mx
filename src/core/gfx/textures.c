/* The 2D library's texture copies: textures that get a copy of their pixels of their own, kept in
 * a slot, and the fast pool a slot's copy can move into.
 *
 * A texture's picture starts with a header (GBIX or PVRT); its size and format are read from there
 * the first time they are needed.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../select/slot_tables.h"
#include "../guest_mem.h"

void f_089E05A4(Cpu *c); void f_089E07AC(Cpu *c); void f_089E0958(Cpu *c);
void f_089E0778(Cpu *c);   /* (entry): a free slot */
void f_089E06BC(Cpu *c);   /* (slot): lets a slot's copy go */
void f_089E04EC(Cpu *c);   /* (bytes): memory */
void f_089F3430(Cpu *c);   /* (to, from, bytes): memcpy */
void hle_sceKernelDcacheWritebackRange(Cpu *c); void hle_sceDmacMemcpy(Cpu *c);
void hle_sceKernelDcacheInvalidateRange(Cpu *c);

#define MAGIC_GBIX    0x58494247u
#define MAGIC_PVRT    0x54525650u

/* a texture: +0 its picture, +4 the format (high half), +16 width, +20 height */
#define T_PICTURE     0
#define T_FORMAT      4
#define T_WIDTH       16
#define T_HEIGHT      20

/* a slot, 24 bytes */
#define SLOTS         0x08B0C334u
#define S_PIXELS      0             /* the copy */
#define S_WAS         4             /* where the copy was before it moved to the pool */
#define S_FLAGS       8             /* bit 0: in the pool */
#define S_16          16
#define S_RECORD      20
#define RECORDS       0x08B12334u   /* 68 bytes each: +0 the entry's +8, from +0x18 the texture's 40 bytes */
#define COPIES_MADE   0x08ACCD84u

#define POOL_TOP      0x08B23354u
#define POOL_END      0x08B23358u
#define ENTRY_LIST    0x08B23334u   /* a pointer to the entries, 12 bytes each */

/* an entry: +0 the texture, +4 flags (0x40000000: wants a copy), +8 */
#define E_WANTS_COPY  0x40000000u

static gaddr slot_at(uint32_t n) { return SLOTS + n * 24; }

/* (texture): the bytes its pixels take: width times height (read from the picture's header the
   first time, with the format), by the format: 0x500 half a byte a pixel, 0x700 one, else two. */
SFA_FUNC(089E05A4, texture_bytes) {
    gaddr texture = ARG(0), info = texture + T_FORMAT;
    uint32_t pixels = *W(info + 12) * *W(info + 16);
    if (pixels == 0) {
        gaddr head = *W(texture + T_PICTURE);
        uint32_t magic = *W(head);
        if (magic == MAGIC_GBIX || magic == MAGIC_PVRT) {
            uint32_t at = magic == MAGIC_GBIX ? 24 : 8;
            *W(info) = ((uint32_t)*H(head + at) << 16) + *H(head + at + 2);
            *W(info + 12) = *H(*W(texture + T_PICTURE) + at + 4);
            uint32_t height = *H(*W(texture + T_PICTURE) + at + 6);
            pixels = *W(info + 12) * height;
            *W(info + 16) = height;
        }
    }
    uint32_t format = *W(info) >> 16;
    if (format == 0x500) RETURN((pixels << 2) >> 3);
    else if (format == 0x700) RETURN((pixels << 3) >> 3);
    else RETURN((pixels << 4) >> 3);
}

/* (entry): an entry that wants a copy gets one: a slot (its old copy let go), memory for the pixels
   and 16 more, the pixels copied from behind the picture's header, and the slot's record filled from
   the texture. Always 1. */
SFA_FUNC(089E07AC, texture_copy_make) {
    gaddr entry = ARG(0);
    if (*W(entry + 4) & E_WANTS_COPY) {
        uint32_t n = CALL1(f_089E0778, entry);
        gaddr slot = slot_at(n);
        if (*W(slot + S_PIXELS) != 0) CALL1(f_089E06BC, n);
        gaddr texture = *W(entry);
        uint32_t bytes = CALL1(f_089E05A4, texture);
        *W(slot + S_PIXELS) = CALL1(f_089E04EC, bytes + 0x10);
        gaddr head = *W(texture + T_PICTURE);
        uint32_t magic = *W(head);
        uint32_t header = magic == MAGIC_GBIX ? 0x20 : magic == MAGIC_PVRT ? 0x10 : 0;
        CALL3(f_089F3430, *W(slot + S_PIXELS), head + header, bytes);
        gaddr record = RECORDS + n * 68;
        *W(slot + S_FLAGS) = 0;
        *W(slot + S_RECORD) = record;
        *W(COPIES_MADE) = *W(COPIES_MADE) + 1;
        *W(slot + S_16) = 0x80000000u;
        CALL3(f_089F3430, record + 0x18, texture + 4, 0x28);
        *W(record) = *W(entry + 8);
    }
    RETURN(1);
}

/* (slot): moves a slot's copy into the fast pool: 0 when it does not fit; else the copy moves, the
   slot remembering where it was, and the pool grows by the size in whole 64s: 1. An empty slot is
   left alone (and answers nothing). */
SFA_FUNC(089E0958, texture_to_pool) {
    gaddr slot = slot_at(ARG(0));
    if (*W(slot + S_PIXELS) == 0) return;
    uint32_t bytes = CALL1(f_089E05A4, *W(slot + S_RECORD) + 0x14);
    gaddr top = *W(POOL_TOP);
    if (*W(POOL_END) < top + bytes) { RETURN(0); return; }
    CALL3(f_089F3430, top, *W(slot + S_PIXELS), bytes);
    uint32_t was = *W(slot + S_PIXELS);
    top = *W(POOL_TOP);
    uint32_t flags = *W(slot + S_FLAGS);
    *W(slot + S_WAS) = was;
    *W(slot + S_PIXELS) = top;
    *W(slot + S_FLAGS) = flags | 1;
    *W(POOL_TOP) = top + ((bytes >> 6) << 6);
    RETURN(1);
}

/* (slot): the same, called through a frame of its own. */
SFA_FUNC(089E0A58, texture_to_pool_call) { CALL1(f_089E0958, ARG(0)); }

/* (list): a copy made for every entry of a list (+0 the entries, +4 how many). 0. */
SFA_FUNC(089E0D54, texture_copies_make) {
    gaddr list = ARG(0);
    for (uint32_t i = 0; i < *W(list + 4); i++) CALL1(f_089E07AC, *W(list) + i * 12);
    RETURN(0);
}

/* (n): a copy made for entry n of the entry list. 0. */
SFA_FUNC(089E0E70, texture_copy_make_nth) {
    CALL1(f_089E07AC, *W(ENTRY_LIST) + ARG(0) * 12);
    RETURN(0);
}

/* (slot, pixels): new pixels for a slot's copy: written back from the cache, copied over the copy,
   and the cache dropped for it. 0. */
SFA_FUNC(089E14D8, texture_pixels_set) {
    gaddr slot = slot_at(ARG(0)), from = ARG(1);
    uint32_t bytes = CALL1(f_089E05A4, *W(slot + S_RECORD) + 0x14);
    CALL2(hle_sceKernelDcacheWritebackRange, from, bytes);
    CALL3(hle_sceDmacMemcpy, *W(slot + S_PIXELS), from, bytes);
    CALL2(hle_sceKernelDcacheInvalidateRange, *W(slot + S_PIXELS), bytes);
    RETURN(0);
}

void f_088D7EA0(Cpu *c);   /* (on) */
void f_08815374(Cpu *c);   /* (): the select screen's textures freed */

/* The select screen's textures freed, between 0x088D7EA0 (1) and (0). */
SFA_FUNC(08815348, select_textures_free) {
    CALL1(f_088D7EA0, 1);
    f_08815374(c);
    CALL1(f_088D7EA0, 0);
}

void f_089E0C24(Cpu *c);   /* (texture): let go */
void f_089E0540(Cpu *c);   /* (buffer): let go */

#define SELECT_TILES   list_tiles_kept_at(34)   /* list 34's tile list: +0 its entries (12 bytes, +8 the texture), +4 how many */
#define SELECT_BUFFER  (0x08A05834u + 20)

/* The select screen's tiles freed: each entry's texture, then the buffer at 0x08A05848. */
SFA_FUNC(088152B0, select_tiles_free) {
    gaddr list = *W(SELECT_TILES);
    for (uint32_t i = 0; i < *W(list + 4); i++) { ARG(0) = *W(*W(list) + 12 * i + 8); f_089E0C24(c); }
    if (*W(SELECT_BUFFER) != 0) {
        ARG(0) = *W(SELECT_BUFFER); f_089E0540(c);
        *W(SELECT_BUFFER) = 0;
    }
}

#define SELECT_TILES_2   list_tiles_kept_at(39)
#define SELECT_BUFFER_2  (0x08A0577Cu + 156)
#define SELECT_KEEP      (0x08A058A0u + 510)   /* u8: the entry kept is this less 1 */

/* The select screen's other tiles freed: each entry's texture but the one kept, then the buffer at
   0x08A05818. */
SFA_FUNC(08815644, select_tiles_free_2) {
    gaddr list = *W(SELECT_TILES_2);
    for (uint32_t i = 0; i < *W(list + 4); i++)
        if ((uint32_t)*B(SELECT_KEEP) - 1u != i) { ARG(0) = *W(*W(list) + 12 * i + 8); f_089E0C24(c); }
    if (*W(SELECT_BUFFER_2) != 0) {
        ARG(0) = *W(SELECT_BUFFER_2); f_089E0540(c);
        *W(SELECT_BUFFER_2) = 0;
    }
}

void f_08815478(Cpu *c);   /* (): the select screen's palette buffer made */
void f_089E11C8(Cpu *c);   /* (to, from, bytes): colours copied */

#define PORTRAIT_PALETTE 0x092E0380u   /* palette line 0x50 */
#define PALETTES_CHANGED 0x092E0980u

/* With a portrait chosen (SELECT_KEEP above 0), its 0x100 colours (from (choice - 1) x 0x200 of the
   select screen's palette buffer, made first when there is none) into palette line 0x50, and the
   palettes marked changed. */
SFA_FUNC(088155C0, select_portrait_colours) {
    int32_t chosen = (int32_t)*B(SELECT_KEEP);
    if (chosen <= 0) return;
    uint32_t at = (((uint32_t)chosen << 8) - 0x100) & 0xFFFF;
    if (*W(SELECT_BUFFER_2) == 0) f_08815478(c);
    ARG(0) = PORTRAIT_PALETTE; ARG(1) = *W(SELECT_BUFFER_2) + 2 * at; ARG(2) = 0x100; f_089E11C8(c);
    *W(PALETTES_CHANGED) = 1;
}

#define SELECT_TILES_1   list_tiles_kept_at(35)
#define KEPT_PICTURES    (SLOT_NOTES + 4)    /* the buffers kept for list 13 */
#define KEPT_TILES       (SLOT_NOTES + 8)
#define KEPT_PALETTES    (SLOT_NOTES + 12)

/* The select screen's textures freed, between 0x088D7EA0 (1) and (0): each entry of list 35's tile list,
   then the kept picture, tile and palette buffers, with list 13's pictures, tiles and palettes
   cleared. */
SFA_FUNC(08815374, select_textures_free_1) {
    ARG(0) = 1; f_088D7EA0(c);
    gaddr list = *W(SELECT_TILES_1);
    for (uint32_t i = 0; i < *W(list + 4); i++) { ARG(0) = *W(*W(list) + 12 * i + 8); f_089E0C24(c); }
    if (*W(list_pictures_at(13)) != 0) {
        ARG(0) = *W(KEPT_PICTURES); f_089E0540(c);
        *W(list_pictures_at(13)) = 0;
        *W(KEPT_PICTURES) = 0;
    }
    if (*W(KEPT_TILES) != 0) {
        ARG(0) = *W(KEPT_TILES); f_089E0540(c);
        *W(list_tiles_at(13)) = 0;
        *W(KEPT_TILES) = 0;
    }
    if (*W(KEPT_PALETTES) != 0) {
        ARG(0) = *W(KEPT_PALETTES); f_089E0540(c);
        *W(list_palettes_at(13)) = 0;
        *W(KEPT_PALETTES) = 0;
    }
    ARG(0) = 0; f_088D7EA0(c);
}

/* ---- the select screen's buffers ------------------------------------------------------------------- */

void f_088054F0(Cpu *c);   /* (1): wait for the next frame */
void f_088075F8(Cpu *c);   /* (file, 0, 0) */
void f_088D7EA0(Cpu *c);   /* (on) */
void f_089E04EC(Cpu *c);   /* (bytes): an allocation */
void f_089E1234(Cpu *c);   /* (line, n): a palette line faded */

#define SELECT_LIST    39
#define TILE_SETS_WORK 0x08E75A18u   /* by list */
#define PALETTE_BUFFERS 0x08A0577Cu  /* by list (the loader's PALETTE_TABLE) */
#define SOUND_SLOT     0x08E76084u   /* u8: the current sound record */
#define SOUND_RECORDS  0x08E76088u   /* 216 bytes each */
#define LOAD_DONE      (0x08E76068u + 4)

/* The select screen's start (between 0x088D7EA0 (1) and (0)): list 39's kept tile set into the working
   table, its 0x1400-byte palette buffer made once, the current sound record's +202 .. +208 cleared,
   0x088075F8 (0x08A03140 +36, 0, 0), frames waited until the load is done, then palette lines 4 - 0xC
   faded (0x50). */
SFA_FUNC(08815478, select_screen_buffers) {
    uint32_t back = c->r[31];   /* it waits for frames: the caller's return address is kept */
    CALL1(f_088D7EA0, 1);
    *W(TILE_SETS_WORK + 4 * SELECT_LIST) = *W(list_tiles_kept_at(SELECT_LIST));
    if (*W(PALETTE_BUFFERS + 4 * SELECT_LIST) == 0) *W(PALETTE_BUFFERS + 4 * SELECT_LIST) = CALL1(f_089E04EC, 0x1400);
    gaddr record = 216u * *B(SOUND_SLOT) + SOUND_RECORDS;
    *B(record + 202) = 0; *B(record + 203) = 0; *H(record + 208) = 0; *B(record + 204) = 0;
    CALL3(f_088075F8, *W(0x08A03140u + 36), 0, 0);
    while (*B(LOAD_DONE) == 0) CALL1(f_088054F0, 1);
    for (uint32_t line = 4; line <= 0xC; line++) CALL2(f_089E1234, line, 0x50);
    CALL1(f_088D7EA0, 0);
    c->r[31] = back;
}

void f_088152B0(Cpu *c);
void f_089E0540(Cpu *c);   /* (block): freed */
void f_089E11C8(Cpu *c);   /* (to, from, n): colours copied */

#define SELECT_PAGE_LIST 34
#define PALETTES_DIRTY_AT 0x092E0980u

/* A select page's start (between 0x088D7EA0 (1) and (0)): list 34's kept tile set into the working
   table, 0x088152B0, its 0x200-byte colour buffer and the 0x1800-byte select buffer made once, the
   current sound record's +202 .. +208 cleared, 0x088075F8 (0x08A03140 +96, 0, 0), frames waited until
   the load is done, palette line 0x19 faded (0x60), the colours copied into line 0x60 and marked
   changed, and the colour buffer freed. */
SFA_FUNC(0881515C, select_page_buffers) {
    uint32_t back = c->r[31];   /* it waits for frames: the caller's return address is kept */
    CALL1(f_088D7EA0, 1);
    *W(TILE_SETS_WORK + 4 * SELECT_PAGE_LIST) = *W(list_tiles_kept_at(SELECT_PAGE_LIST));
    f_088152B0(c);
    gaddr colours = PALETTE_BUFFERS + 4 * SELECT_PAGE_LIST;
    if (*W(colours) == 0) *W(colours) = CALL1(f_089E04EC, 0x200);
    if (*W(SELECT_BUFFER) == 0) *W(SELECT_BUFFER) = CALL1(f_089E04EC, 0x1800);
    gaddr record = 216u * *B(SOUND_SLOT) + SOUND_RECORDS;
    *B(record + 202) = 0; *B(record + 203) = 0; *H(record + 208) = 0; *B(record + 204) = 0;
    CALL3(f_088075F8, *W(0x08A03140u + 96), 0, 0);
    while (*B(LOAD_DONE) == 0) CALL1(f_088054F0, 1);
    CALL2(f_089E1234, 0x19, 0x60);
    CALL3(f_089E11C8, 0x092E0580u, *W(colours), 0x10);
    *W(PALETTES_DIRTY_AT) = 1;
    if (*W(colours) != 0) { CALL1(f_089E0540, *W(colours)); *W(colours) = 0; }
    CALL1(f_088D7EA0, 0);
    c->r[31] = back;
}

/* ---- texture sets freed ---- */

#define TEXTURE_SET_A  0x08A054C0u
#define TEXTURE_SET_B  0x08A05048u
#define TEXTURE_SET_C  0x09358408u
#define SET_C_HELD     0x092E22E4u   /* u32 */
#define SET_C_OTHER    0x092E22E0u   /* u32 */

void f_089E157C(Cpu *c);   /* (set): freed */

/* (): two texture sets freed. */
SFA_FUNC(08813744, free_texture_sets_a) {
    ARG(0) = TEXTURE_SET_A; f_089E157C(c);
    ARG(0) = TEXTURE_SET_B; f_089E157C(c);
}

/* (): a third texture set freed when it is held; both its words cleared. */
SFA_FUNC(088AC618, free_texture_set_09358408) {
    if (*W(SET_C_HELD) != 0) { *W(SET_C_HELD) = 0; ARG(0) = TEXTURE_SET_C; f_089E157C(c); }
    *W(SET_C_OTHER) = 0;
}

/* ---- textures freed ---- */

/* (n): texture n freed; gives 0. */
SFA_FUNC(089E0C24, texture_free_answer) { f_089E06BC(c); RETURN(0); }

/* (set): each of its +4 textures (12-byte entries from +0, the texture at +8) freed; gives 0. */
SFA_FUNC(089E157C, texture_set_free) {
    gaddr set = ARG(0);
    for (uint32_t n = 0; n < *W(set + 4); n++) { ARG(0) = *W(*W(set) + 12 * n + 8); f_089E06BC(c); }
    RETURN(0);
}

void f_089E0540(Cpu *c);   /* (copy): let go */

/* (n): texture slot n freed: its copy (+0; or +4 when it is in the pool, +8 bit 0) let go, the slot
   cleared and the count of textures one less. */
SFA_FUNC(089E06BC, texture_free) {
    gaddr t = SLOTS + ARG(0) * 24;
    int pooled = (*W(t + S_FLAGS) & 1) != 0;
    uint32_t copy = *W(t + (pooled ? S_WAS : S_PIXELS));
    if (copy == 0) return;
    ARG(0) = copy; f_089E0540(c);
    *W(t + 4) = 0; *W(t) = 0; *W(t + 8) = 0; *W(t + 16) = 0;
    *W(0x08ACCD84u) -= 1;
}

/* ---- the slots given back, and a list's textures made ---- */

#define POOL_START     0x08D65C0Cu   /* u32: the texture pool's start */
#define POOL_BOUNDS    (0x08B20000u + 13140)   /* two words: the pool's start and end */

void f_089E49FC(Cpu *c); void f_089E08E4(Cpu *c); void f_089E0A58(Cpu *c);

/* The texture pool's start. */
SFA_FUNC(089E49FC, word_at_8d65c0c) { RETURN(*W(POOL_START)); }

/* The 1024 texture slots in the pool (+8 bit 0) go back to where they were (+4 to +0, the others
   cleared); the pool starts again at its start, 0x133400 bytes. */
SFA_FUNC(089E08E4, entries_give_back) {
    for (gaddr e = SLOTS; e < SLOTS + 1024 * 0x18; e += 0x18)
        if (*W(e + S_FLAGS) & 1) { *W(e) = *W(e + S_WAS); *W(e + S_WAS) = 0; *W(e + S_FLAGS) = 0; }
    f_089E49FC(c);
    *W(POOL_BOUNDS) = c->r[2];
    *W(POOL_BOUNDS + 4) = c->r[2] + 0x133400u;
}

/* (list, first): the slots given back when `first` is set; then each of the list's textures (+4 of
   them, 12 bytes each from +0) made from its +8 (0x089E0A58). */
SFA_FUNC(089E0A74, list_records_run) {
    gaddr list = ARG(0);
    if (ARG(1) != 0) f_089E08E4(c);
    for (uint32_t i = 0; i < *W(list + 4); i++) { ARG(0) = *W(*W(list) + i * 0xC + 8); f_089E0A58(c); }
}


void f_089E49FC(Cpu *c);

/* How far 0x089E49FC's answer is between the words at 0x08B23354 and 0x08B23358, out of 100 (0x10 frame). */
SFA_FUNC(089E0AE8, percent_of_49fc) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    f_089E49FC(c);
    ARG(0) = *W(0x08B23354u) - c->r[2];
    c->r[5] = 0x08B20000u;
    c->r[6] = ARG(0) << 5;
    ARG(0) += c->r[6];
    c->r[5] = *W(0x08B23358u);
    ARG(0) <<= 2;
    ARG(0) -= c->r[6];
    c->r[5] -= c->r[2];
    DIVU(c, ARG(0), c->r[5]);
    c->r[2] = c->lo;
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}



void f_089E04EC(Cpu *c);
void f_089E0540(Cpu *c);

/* A 0x20 frame with ra at +16 around one call. */
static void ra20_call(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a, n): 0x089E04EC (n, or 1 for 0). */
SFA_FUNC(089E4BC4, e04ec_at_least_1) {
    if (c->r[5] == 0) c->r[5] = 1;
    ARG(0) = c->r[5];
    ra20_call(c, f_089E04EC, 0x089E4BDCu);
}

/* (a, p): 0x089E0540 (p) for a nonzero p. */
SFA_FUNC(089E4BE8, e0540_if_set) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(1);
    if (ARG(1) != 0) { f_089E0540(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_089E4A08(Cpu *c);
void f_089E4A18(Cpu *c);
void f_089E4A08(Cpu *c); void f_089E4A18(Cpu *c);

/* (v): 1 when v fits sixteen bits. */
SFA_FUNC(089E4A08, fits_16_bits) {
    c->r[2] = (0xFFFFu < ARG(0)) ^ 1;
}

/* (place): the next character of the UTF-8 text the place points at, and the place moved past
   it. A byte that cannot start a character gives the word at 0x08AD7CE4; a character past
   sixteen bits gives 0xFF1F. A frame keeping s0, s1. */
SFA_FUNC(089E4A18, utf8_next) {
    gaddr place = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 20) = s1; c->r[17] = place;
    gaddr p = *W(place);
    *W(sp + 16) = s0;
    uint32_t ch = *B(p);
    *W(sp + 24) = ra;
    p++;
    if (ch < 0x80) *W(place) = p;
    else {
        if (ch < 0xC2 || !(ch < 0xF5)) ch = *W(0x08AD7CE4u);
        else {
            ch &= 0x3F;
            uint32_t limit = 0x800;
            for (;;) {
                ch = (ch << 6) | (*B(p) & 0x3F);
                p++;
                if (ch < limit) break;
                ch &= limit - 1;
                limit <<= 5;
            }
        }
        *W(place) = p;
    }
    c->r[16] = ch;
    c->r[17] = 0xFF1F;
    ARG(0) = ch; f_089E4A08(c);
    if (c->r[2] != 0) c->r[17] = ch & 0xFFFF;
    c->r[2] = c->r[17];
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}

/* (to, text): at most nine characters of the text as sixteen-bit words with a 0 after them; a
   longer one ends in 0x2026, and none at all (or no text) gives three of 0xFF1F. A 0x30 frame
   keeping s0..s3, with the text's place at sp + 16. */
SFA_FUNC(089E4AE4, name_to_words) {
    gaddr to = ARG(0);
    gaddr text = ARG(1);
    uint32_t sv[5];
    for (int i = 0; i < 4; i++) sv[i] = c->r[16 + i];
    sv[4] = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 24) = sv[1];
    *W(sp + 16) = text;
    c->r[17] = 0;
    *W(sp + 20) = sv[0]; *W(sp + 28) = sv[2]; *W(sp + 32) = sv[3]; *W(sp + 36) = sv[4];
    c->r[16] = to;
    uint32_t n = 0;
    if (text != 0) {
        c->r[19] = sp + 0x10; c->r[18] = 9;
        while (n != 9) {
            ARG(0) = sp + 0x10; f_089E4A18(c);
            if ((c->r[2] & 0xFFFF) == 0) break;
            *H(to) = (uint16_t)c->r[2];
            n++; to += 2;
            c->r[17] = n; c->r[16] = to;
        }
    }
    if (text != 0 && n == 9) {
        *H(to - 4) = 0x2026;
        *H(to - 2) = 0;
    } else if (n == 0) {
        *H(to) = 0xFF1F; *H(to + 2) = 0xFF1F; *H(to + 4) = 0xFF1F;
        *H(to + 6) = 0;
    } else *H(to) = 0;
    for (int i = 0; i < 4; i++) c->r[16 + i] = sv[i];
    c->r[31] = sv[4]; c->r[29] += 0x30;
}



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_089F3430(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot` (+16 in a 0x20
   frame, +0 in a 0x10 one), as the original wrappers do; the callee gets every argument register as
   it came in, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

SFA_FUNC(089E0DC4, call_089F3430) { WRAP20(0x089E0DD4u, f_089F3430); }

