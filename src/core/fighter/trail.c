/* The trail a fighter leaves (the after-images): where it was, frame by frame.
 *
 * A trail buffer holds four arrays indexed by frame: the animation entry (u32 at +0), the position
 * (s16 x at +512, y at +768) and the facing (u8 at +1024).
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"

#define F_FACING    11
#define F_X         18
#define F_Y         22
#define F_ANIMATION 28

/* Records the fighter as it is now in the trail's entry `index`. */
SFA_FUNC(0882D95C, fighter_record_trail) {
    gaddr f = ARG(0), trail = ARG(1);
    uint32_t index = ARG(2) & 0xFFFF;
    *(uint32_t *)guest_ptr(trail + index * 4u) = *(uint32_t *)guest_ptr(f + F_ANIMATION);
    *(uint8_t *)guest_ptr(trail + index + 1024) = *(uint8_t *)guest_ptr(f + F_FACING);
    *(int16_t *)guest_ptr(trail + index * 2u + 512) = *(int16_t *)guest_ptr(f + F_X);
    *(int16_t *)guest_ptr(trail + index * 2u + 768) = *(int16_t *)guest_ptr(f + F_Y);
}

#define FIGHTER_1 0x092E3EA0u
#define FIGHTER_SIZE 0x498u
#define F_TRAIL_OFF 237          /* s8 */
#define F_FLAG_549  549          /* s8 */
#define TRAIL_FRAME_1 0x09523CA0u   /* u16: fighter 1's place in its trail, 0 - 127 */
#define TRAIL_FRAME_2 0x09523C9Eu   /* u16: fighter 2's */

void f_0882D95C(Cpu *c);   /* fighter_record_trail, above */

/* One frame of fighter `n`'s trail: the next of its 128 entries is recorded, unless another fighter has
   +237 set while this one has not, and its +549 is set. */
static void trail_step(Cpu *c, int n, gaddr place, gaddr trail) {
    gaddr f = FIGHTER_1 + (uint32_t)n * FIGHTER_SIZE;
    const int8_t *off = guest_ptr(FIGHTER_1 + F_TRAIL_OFF);
    if (off[n * (int)FIGHTER_SIZE] == 0) {
        int others = 0;
        for (int i = 0; i < 4; i++) if (i != n) others |= off[i * (int)FIGHTER_SIZE];
        if (others != 0 && *(int8_t *)guest_ptr(f + F_FLAG_549) != 0) return;
    }
    uint16_t *frame = guest_ptr(place);
    *frame = (uint16_t)((*frame + 1) & 0x7F);
    ARG(0) = f; ARG(1) = trail; ARG(2) = *frame; ARG(3) = *frame;
    f_0882D95C(c);
}
SFA_FUNC(0882D6FC, fighter_1_trail_step) { c->r[29] -= 0x20; trail_step(c, 0, TRAIL_FRAME_1, ARG(0)); c->r[29] += 0x20; }
SFA_FUNC(0882D794, fighter_2_trail_step) { c->r[29] -= 0x20; trail_step(c, 1, TRAIL_FRAME_2, ARG(0)); c->r[29] += 0x20; }

/* ---- the trails of fighters 3 and 4 ---- */

#include "../select/slot_tables.h"
void f_0882D95C(Cpu *c);   /* fighter_record_trail */

/* (value): fighter 3's (or 4's) trail recorded with its counter (0x09523C9C / 9A, round 128), unless
   another fighter's +237 is set while its own +237 is clear and +549 set. */
static void trail_for(Cpu *c, gaddr f, gaddr o1, gaddr o2, gaddr o3, gaddr counter) {
    uint32_t v = ARG(0);
    ARG(1) = f; ARG(2) = v;
    int go = 1;
    if (S8(f + 237) == 0 && (S8(o1 + 237) | S8(o2 + 237) | S8(o3 + 237)) != 0) {
        ARG(2) = (uint32_t)(int32_t)S8(f + 549);
        if (ARG(2) != 0) go = 0; else ARG(2) = v;
    }
    if (go) {
        uint16_t n = (uint16_t)((*H(counter) + 1) & 0x7F);
        *H(counter) = n;
        ARG(0) = f; ARG(1) = v; ARG(2) = n; ARG(3) = n;
        f_0882D95C(c);
    }
}

SFA_FUNC(0882D82C, trail_fighter_3) { trail_for(c, fighter_at(2), fighter_at(0), fighter_at(1), fighter_at(3), 0x09523C9Cu); }

SFA_FUNC(0882D8C4, trail_fighter_4) { trail_for(c, fighter_at(3), fighter_at(0), fighter_at(1), fighter_at(2), 0x09523C9Au); }

/* ---- the trails recorded in turn ---- */

#define TRAILS_T       0x09523CA8u   /* the fighters' trail records, 0x480 apart */
void f_0882D6FC(Cpu *c);   /* fighter_1_trail_step */
void f_0882D794(Cpu *c);   /* fighter_2_trail_step */
void f_0882D82C(Cpu *c);   /* trail_fighter_3 */
void f_0882D8C4(Cpu *c);   /* trail_fighter_4 */

/* (): the trails of fighter 1, 3 and 4 recorded in turn. */
SFA_FUNC(0882D648, trails_1_3_4) {
    ARG(0) = TRAILS_T; f_0882D6FC(c);
    ARG(0) = TRAILS_T + 0x480; f_0882D82C(c);
    ARG(0) = TRAILS_T + 0x900; f_0882D8C4(c);
}

/* (): the trails of fighter 1, 2 and 3 recorded in turn. */
SFA_FUNC(0882D6C0, trails_1_2_3) {
    ARG(0) = TRAILS_T; f_0882D6FC(c);
    ARG(0) = TRAILS_T + 0x480; f_0882D794(c);
    ARG(0) = TRAILS_T + 0x900; f_0882D82C(c);
}

/* ---- three trail objects started on their owner ---- */

#define TRAIL_OBJECTS  0x08A22DFCu   /* three pointers to the objects' pointers */
#define TRAIL_TIMES    0x08A22E08u   /* s16 each */
#define TRAIL_COLOURS  0x08A22E0Eu   /* s16 each: added to the colour */
#define F_OFF_80       80            /* s8 */

void f_0887CAD0(Cpu *c);   /* (side): the halfword its pointer names */
void f_0887CB3C(Cpu *c);   /* (): the trails may start */
void f_0887CC00(Cpu *c);   /* (owner, object, 2): started on the owner */

/* (owner, w): unless the owner's +80, and when the trails may start: the three trail objects started
   on the owner as kind 0xB, with the owner's side's value at +96, its +14, their own time and colour
   step, and w at +100. */
SFA_FUNC(0887CF24, three_trails) {
    gaddr owner = ARG(0);
    uint32_t w = ARG(1);
    if (S8(owner + F_OFF_80) != 0) return;
    ARG(0) = (uint32_t)(int32_t)S8(owner + 337); f_0887CAD0(c);
    uint32_t side_value = RESULT;
    f_0887CB3C(c);
    if (RESULT == 0) return;
    for (uint32_t i = 0; i < 3; i++) {
        gaddr p = *W(*W(TRAIL_OBJECTS + i * 4));
        ARG(0) = owner; ARG(1) = p; ARG(2) = 2; f_0887CC00(c);
        *B(p + 2) = 0xB;
        *W(p + 96) = side_value;
        *B(p + 14) = *B(owner + 14);
        uint8_t colour = *B(p + 13);
        *H(p + 82) = *H(TRAIL_TIMES + i * 2);
        *B(p + 13) = (uint8_t)(colour + S16(TRAIL_COLOURS + i * 2));
        *W(p + 100) = w;
    }
}


void f_0882D794(Cpu *c);
void f_0882D82C(Cpu *c);
void f_0882D8C4(Cpu *c);

/* The three lists at 0x09523CA8, +0x480 and +0x900 each set up by its own routine (0x20 frame, s0
   the first). */
SFA_FUNC(0882D684, lists_3ca8_reset) {
    c->r[29] -= 0x20;
    ARG(0) = 0x09520000u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x09523CA8u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    call(c, f_0882D794, 0x0882D6A0u);
    ARG(0) = c->r[16] + 0x480;
    call(c, f_0882D82C, 0x0882D6A8u);
    ARG(0) = c->r[16] + 0x900;
    call(c, f_0882D8C4, 0x0882D6B0u);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

