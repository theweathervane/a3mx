/* The stage's three camera layers placed straight from a set of scroll records (three records, 0x30
 * apart), without following the fighters.
 *
 * A scroll record: +0 / +4 the x / y (16.16), +16 / +18 offsets (s16). The layers are the camera
 * layers of stage/camera_frame.c (0x092E8800 + 0xA0 n).
 */
#include "../decomp.h"
#include "../guest_mem.h"

#define LAYER_0       0x092E8800u
#define LAYER_SIZE    0xA0
#define RECORD_SIZE   0x30
#define RECORDS_A     0x08B027B0u
#define RECORDS_B     0x08B027C8u

/* Layer 0 keeps its drawn x with the offset and its y twice (the second with the offset); layers 1
   and 2 their whole pixels, and where they are drawn with the offsets. */
static void layers_place(gaddr record) {
    gaddr layer = LAYER_0;
    *H(layer + 18) = (uint16_t)((*W(record) >> 16) + (uint32_t)S16(record + 16));
    uint32_t y = *W(record + 4) >> 16;
    *H(layer + 22) = (uint16_t)y;
    *H(layer + 98) = (uint16_t)(y + (uint32_t)S16(record + 18));
    for (int n = 1; n < 3; n++) {
        record += RECORD_SIZE; layer += LAYER_SIZE;
        uint32_t x = *W(record) >> 16;
        *H(layer + 18) = (uint16_t)x;
        *W(layer + 16) = (x + (uint32_t)S16(record + 16)) << 16;
        y = *W(record + 4) >> 16;
        *H(layer + 22) = (uint16_t)y;
        *W(layer + 96) = (y + (uint32_t)S16(record + 18)) << 16;
    }
}

/* (): from the first set of records. */
SFA_FUNC(088A9794, layers_place_first) { (void)c; layers_place(RECORDS_A); }

/* (): from the second. */
SFA_FUNC(088A9880, layers_place_second) { (void)c; layers_place(RECORDS_B); }
