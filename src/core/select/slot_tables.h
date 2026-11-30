/* The per-character slot tables: where the game keeps what it has loaded for each character.
 *
 * The game loads at most THREE characters at once (select slots and fighter heaps 0-2), and several of
 * these tables are packed back to back for exactly three, so a fourth entry would land on the next
 * table. Every reader goes through the names here, so a later change to more slots (2X DRAMATIC's
 * 8-slot plan) is made in this one file. With SELECT_SLOTS at 3 every name gives the same address
 * the PSP code uses, so parity is unchanged.
 *
 * Source: C:\_Notes\2x_slot_tables.md (the 2X DRAMATIC thread's list, every reader with its line).
 * Readers are moved over as their files are rewritten in the readable pass.
 */
#ifndef A3MX_SELECT_SLOT_TABLES_H
#define A3MX_SELECT_SLOT_TABLES_H

#include <stdint.h>

#define SELECT_SLOTS          3              /* characters loaded at once */

/* ---- the fighter heaps (loader) -------------------------------------------------------------- */
#define FIGHTER_HEAPS         0x08E87940u    /* SELECT_SLOTS heaps packed, ends at 0x092D9D40 */
#define FIGHTER_HEAP_SIZE     0x170C00u
#define FIGHTER_HEAP_USED_AT  0x08E87880u    /* u32: the offset of the load in progress */
static inline uint32_t fighter_heap(uint32_t heap) { return FIGHTER_HEAPS + heap * FIGHTER_HEAP_SIZE; }

/* The loader's rows by heap (16 bytes each, a word per heap): the picture list, tile set and
   palettes of the character in heap k. */
static inline uint32_t heap_pictures_at(uint32_t heap) { return 0x092D9EC0u + 4 * heap; }
static inline uint32_t heap_tiles_at(uint32_t heap)    { return 0x092D9ED0u + 4 * heap; }
static inline uint32_t heap_palettes_at(uint32_t heap) { return 0x092D9EE0u + 4 * heap; }

/* ---- by sprite list: a word each, indexed by a sprite's +86 (fighters 0-3, select slots
   SELECT_LIST_FIRST + slot, and the common lists) --------------------------------------------- */
#define SELECT_LIST_FIRST     0x1E           /* the select slots' lists are 0x1E + slot */
static inline uint32_t list_pictures_at(uint32_t list) { return 0x08E75AD8u + 4 * list; }
static inline uint32_t list_tiles_at(uint32_t list)    { return 0x092D9D40u + 4 * list; }
static inline uint32_t list_palettes_at(uint32_t list) { return 0x092D9E00u + 4 * list; }
/* The kept copies of the same, by list. */
static inline uint32_t list_pictures_kept_at(uint32_t list) { return 0x08A0562Cu + 4 * list; }
static inline uint32_t list_tiles_kept_at(uint32_t list)    { return 0x08A050B0u + 4 * list; }
static inline uint32_t list_palettes_kept_at(uint32_t list) { return 0x08A0577Cu + 4 * list; }
/* The tile set a list has loaded, by list (0 while it has none). */
static inline uint32_t list_tile_sets_at(uint32_t list) { return 0x08E75A18u + 4 * list; }

/* ---- by fighter side -------------------------------------------------------------------------- */
#define FIGHTER_RECORDS       0x092E3EA0u    /* the four fighters (two players, two partners) */
#define FIGHTER_RECORD_SIZE   0x498u
static inline uint32_t fighter_at(uint32_t side) { return FIGHTER_RECORDS + FIGHTER_RECORD_SIZE * side; }
static inline uint32_t side_heap_row_at(uint32_t side) { return 0x092E89E8u + 4 * side; }   /* the loader row it took */

/* ---- by select slot --------------------------------------------------------------------------- */
static inline uint32_t slot_character_at(uint32_t slot)      { return 0x092E89DCu + 2 * slot; }   /* s16 */
static inline uint32_t slot_character_live_at(uint32_t slot) { return 0x08E75C48u + 2 * slot; }   /* s16, -1 while loading */
#define SLOT_NOTES            0x08A055DCu    /* +4 x slot; +52 the tile areas, +68 the picture copies */
static inline uint32_t slot_note_at(uint32_t slot)        { return SLOT_NOTES + 4 * slot; }
static inline uint32_t slot_tile_area_note_at(uint32_t slot) { return SLOT_NOTES + 52 + 4 * slot; }
static inline uint32_t slot_picture_note_at(uint32_t slot)   { return SLOT_NOTES + 68 + 4 * slot; }
static inline uint32_t slot_list_note_at(uint32_t slot)      { return SLOT_NOTES + 40 + 4 * slot; }   /* its list's pictures */
static inline uint32_t slot_tile_area(uint32_t slot)      { return 0x092DB240u + 0x800 * slot; }   /* 2 KB a slot */
#define SLOT_PICTURE_TEXTURE  0x60           /* a slot's pictures use texture 0x60 + slot */

/* ---- by pad ------------------------------------------------------------------------------------ */
#define PAD_SLOTS             3              /* pads the game reads (4P PRIORITY would add a fourth) */
#define PAD_RECORD_SIZE       0x2C           /* +4 held, +12 pressed */
static inline uint32_t pad_at(uint32_t pad)       { return 0x08E75BA0u + PAD_RECORD_SIZE * pad; }
static inline uint32_t pad_input_at(uint32_t pad) { return 0x08E75C28u + 8 * pad; }   /* 8-byte input records, packed */

#endif
