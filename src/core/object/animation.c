/* Animations of the 0xC0-byte objects (0x09512770 on: docs/PSP_PROGRAM_MAP.md). */
#include "../decomp.h"

#define O_ANIMATION 28     /* u32: the animation's current entry */
#define O_FRAME     74     /* 4 bytes copied from the entry: u8, then three s8 */
#define O_TIMER     152    /* u32: 1 when the picture has just changed; cleared when an animation starts */

/* Starts an animation: the object points at its first entry and takes the entry's first four bytes. */
SFA_FUNC(0882196C, object_set_animation) {
    gaddr obj = ARG(0), entry = ARG(1);
    const uint8_t *e = guest_ptr(entry);
    uint8_t *o = guest_ptr(obj);
    *(uint32_t *)(o + O_ANIMATION) = entry;
    o[O_FRAME] = e[0]; o[O_FRAME + 1] = e[1]; o[O_FRAME + 2] = e[2]; o[O_FRAME + 3] = e[3];
    *(uint32_t *)(o + O_TIMER) = 0;
}

/* An animation entry is 8 bytes: +0 how many frames it shows, +1 flags (0x40: the animation ends here),
   +2, +3 two more bytes the object copies, +4 u16 the picture, +6 s16 how many entries on the next is. */
#define E_FLAGS 1
#define E_END   0x40
#define E_PICTURE 4
#define E_NEXT  6

/* One frame of an object's animation. When the entry's time is up it moves to the next one (+152 says
   whether the picture changed); an entry that ends the animation sets +75 to -1 on its last frame and
   stays. */
SFA_FUNC(088219B0, object_animate) {
    gaddr obj = ARG(0), entry = *(uint32_t *)guest_ptr(obj + O_ANIMATION);
    int8_t *o = guest_ptr(obj);
    const int8_t *e = guest_ptr(entry);
    int8_t left = (int8_t)(o[O_FRAME] - 1);
    o[O_FRAME] = left;
    if (left != 0) {
        if (left == 1 && (e[E_FLAGS] & E_END)) o[O_FRAME + 1] = -1;
        return;
    }
    if (e[E_FLAGS] & E_END) { o[O_FRAME + 1] = -1; return; }
    gaddr next = entry + (uint32_t)((int32_t)*(int16_t *)guest_ptr(entry + E_NEXT) << 3);
    const uint8_t *n = guest_ptr(next);
    *(uint32_t *)guest_ptr(obj + O_TIMER) = *(uint16_t *)guest_ptr(entry + E_PICTURE) != *(uint16_t *)guest_ptr(next + E_PICTURE);
    *(uint32_t *)guest_ptr(obj + O_ANIMATION) = next;
    o[O_FRAME] = (int8_t)n[0]; o[O_FRAME + 1] = (int8_t)n[1]; o[O_FRAME + 2] = (int8_t)n[2]; o[O_FRAME + 3] = (int8_t)n[3];
}

/* The routine table 0x08A0E05C's entry for the object's +14. */
SFA_FUNC(08821330, object_routine_by_14) {
    RETURN(*(uint32_t *)guest_ptr(0x08A0E05Cu + *(uint8_t *)guest_ptr(ARG(0) + 14) * 4u));
}

/* ---- an object's next frame ---- */

#include "../guest_mem.h"

#define O_FRAME_ENDED  75            /* s8: -1 once the animation is over */
#define FRAME_LAST     0x40          /* the entry's flag: the last frame */

/* (object): its frame's time counts down; at 0 the next entry (+6 entries of ten bytes on; +152 set
   when its picture changes) or, on the last frame, the animation over; at 1 on the last frame too. */
SFA_FUNC(08821AA8, object_next_frame) {
    gaddr o = ARG(0), entry = *W(o + O_ANIMATION);
    int8_t left = (int8_t)(S8(o + O_FRAME) - 1);
    *B(o + O_FRAME) = (uint8_t)left;
    if (left != 0) {
        if (S8(o + O_FRAME) == 1 && (S8(entry + 1) & FRAME_LAST)) *B(o + O_FRAME_ENDED) = 0xFF;
        return;
    }
    if (S8(entry + 1) & FRAME_LAST) { *B(o + O_FRAME_ENDED) = 0xFF; return; }
    gaddr next = entry + (uint32_t)(S16(entry + 6) * 10);
    *W(o + O_TIMER) = *H(entry + 4) != *H(next + 4) ? 1 : 0;
    *W(o + O_ANIMATION) = next;
    *B(o + O_FRAME) = *B(next);
    *B(o + 75) = (uint8_t)S8(next + 1);
    *B(o + 76) = (uint8_t)S8(next + 2);
    *B(o + 77) = (uint8_t)S8(next + 3);
}

/* ---- an animation's jump ---- */

void f_0886175C(Cpu *c);   /* (fighter): its animation step applied */

/* (fighter): a step with +1 bit 6 ends the animation (+75 = -1); else the animation jumps by +6 steps
   (10 bytes each) and the new step is applied. */
SFA_FUNC(08904248, fighter_anim_jump) {
    gaddr o = ARG(0), st = *W(o + 28);
    if (S8(st + 1) & 0x40) { *B(o + 75) = 0xFF; return; }
    *W(o + 28) = st + (uint32_t)(S16(st + 6) * 10);
    f_0886175C(c);
}


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);

/* (fighter): its +7 = step, then f1 (fighter, arg) and f2 (fighter) (0x20 frame, s0 the fighter). */
static void set_step_then_two(Cpu *c, uint32_t step, GuestFn f1, uint32_t arg, GuestFn f2, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = step;
    *B(c->r[16] + 7) = (uint8_t)step;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = arg;
    c->r[31] = back; f1(c);
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f2(c);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +7 becomes 1, then 0x088616EC on (obj, 0), in a 0x20 frame. */
SFA_FUNC(08904568, set_7_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 7) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down; at zero its +7 becomes 2 (a1 left 2 either way). */
SFA_FUNC(08904848, count_82_down_then_7) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    int left = ARG(1) != 0;
    if (!left) *B(ARG(0) + 7) = 2;
}

SFA_FUNC(0890496C, step_5_b144_93_then_61848) { set_step_then_two(c, 5, f_0886B144, 0x93, f_08861848, 0x08904990u); }



void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);

/* (fighter): with its +77 set, +7 = step and 0x0886B144 (fighter, n); then 0x08861848 (0x20 frame,
   s0). Two copies. */
static void if_77_step_b144_then_go(Cpu *c, uint32_t step, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = step;
        *B(c->r[16] + 7) = (uint8_t)step;
        ARG(0) = c->r[16]; ARG(1) = n;
        c->r[31] = back; f_0886B144(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f_08861848(c);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0890467C, if_77_step_3_b144_91) { if_77_step_b144_then_go(c, 3, 0x91, 0x089046A8u); }



void f_08861848(Cpu *c);
void f_08864888(Cpu *c);
void f_089049E4(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08864888 when 0x089049E4 answers below zero and it is on or below its floor (+132 not
 * below y +22); else 0x08861848 (0x20 frame). */
SFA_FUNC(0890490C, f49e4_then_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089049E4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08864888(c); frame_s0_out(c); return; }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): at +7 = 0, +262 and +7 = 1, its count at +254 one down unless +80 is set, and 0x088616EC
 * (fighter, 8); else 0x0886469C when bit 7 of its +75 is set, or 0x08861848 (0x20 frame). */
SFA_FUNC(089042B8, start_count_254_or_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int started = ARG(1) != 0;
    ARG(1) = 1;
    if (!started) {
        *B(ARG(0) + 262) = 1;
        ARG(2) = (uint32_t)S8(ARG(0) + 80);
        *B(ARG(0) + 7) = 1;
        if (ARG(2) == 0) {
            ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
            *B(ARG(0) + 254) = (uint8_t)ARG(1);
        }
        ARG(1) = 8; f_088616EC(c);
        frame_out(c);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); }
    else { f_08861848(c); }
    frame_out(c);
}

