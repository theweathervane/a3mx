/* A disc image to read the disc's 2048-byte sectors from: a plain .iso, or a .chd (MAME's compressed
 * hunks of data, through libchdr: third_party/libchdr, cmake/libchdr.cmake), so a player can keep their
 * own disc as either (0.334.0, GitHub issue 28).
 *
 * Whichever the file, the bytes read are the ISO's: offset 0 is sector 0 of the disc's data and the size
 * is the ISO's size. A CHD made with chdman createdvd holds exactly those bytes (PPSSPP's and PCSX2's
 * kind); one made with createcd holds CD frames, and the data track's 2048 bytes of each are given
 * (MODE1, MODE1_RAW, MODE2_FORM1, MODE2_RAW: the first track only, the one ISO 9660 lives on).
 * Every hunk read from a CHD has its CRC checked by libchdr, so a damaged file is an error, not wrong data.
 *
 * Used by the launcher's disc check (src/launcher/disc_check.cpp) and by a3mx-chd (tools/a3mx_chd.c,
 * which the Python tools read CHDs through: tools/disc_image.py). Never by the game. */
#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct DiscImage DiscImage;

/* PATH (UTF-8) as a disc image, or NULL with the reason in ERR */
DiscImage *disc_image_open(const char *path, char *err, size_t errn);
void disc_image_close(DiscImage *d);
/* the disc data's size in bytes (the ISO's size) */
uint64_t disc_image_size(const DiscImage *d);
/* N bytes at OFFSET into OUT: 0, or -1 (past the end, or a read / CRC error: disc_image_error says which) */
int disc_image_read(DiscImage *d, uint64_t offset, void *out, size_t n);
const char *disc_image_error(const DiscImage *d);
/* "ISO", "CHD (DVD)" or "CHD (CD, MODE1)" ... for messages */
const char *disc_image_kind(const DiscImage *d);
int disc_image_is_chd(const DiscImage *d);
/* a DVD CHD's header: the SHA-1 chdman recorded for the data it compressed, which is the ISO's own SHA-1,
 * as 40 hex digits; "" for an ISO or a CD CHD (whose recorded SHA-1 is of whole frames) */
const char *disc_image_chd_sha1(const DiscImage *d);
/* a CHD's codecs, e.g. "zstd" or "lzma, zlib, huff, flac"; "" for an ISO */
const char *disc_image_chd_codecs(const DiscImage *d);

#ifdef __cplusplus
}
#endif
