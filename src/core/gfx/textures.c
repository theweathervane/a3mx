/* The 2D library's texture copies: textures that get a copy of their pixels of their own, kept in
 * a slot, and the fast pool a slot's copy can move into.
 *
 * A texture's picture starts with a header (GBIX or PVRT); its size and format are read from there
 * the first time they are needed.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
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
