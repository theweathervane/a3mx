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
    c->r[16] = ARG(0);
    ARG(0) = step;
    *B(c->r[16] + 7) = (uint8_t)step;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = arg;
    c->r[31] = back; f1(c);
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f2(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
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
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = step;
        *B(c->r[16] + 7) = (uint8_t)step;
        ARG(0) = c->r[16]; ARG(1) = n;
        c->r[31] = back; f_0886B144(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0890467C, if_77_step_3_b144_91) { if_77_step_b144_then_go(c, 3, 0x91, 0x089046A8u); }



void f_08861848(Cpu *c);
void f_08864888(Cpu *c);
void f_089049E4(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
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



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0887C614(Cpu *c);
void f_089049E4(Cpu *c);

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x089049E4; when it answers below zero and the fighter is down to its floor (+132), step 4,
 * 0x0887C614, it stands on the floor, +73 cleared and 0x088616EC (fighter, 5); otherwise, when its +77
 * is set, step 3 and 0x0886B144 (fighter, 0x92), and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08904870, f49e4_land_16ec_5_or_b144_92) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089049E4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int above = ARG(0) != 0;
        ARG(0) = 4;
        if (!above) {
            *B(c->r[16] + 7) = 4;
            ARG(0) = c->r[16]; f_0887C614(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 5; f_088616EC(c);
            frame_s0_out_tails461(c);
            return;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int none = ARG(0) == 0;
    ARG(0) = 3;
    if (!none) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 0x92; f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails461(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);

static void frame_s0_out_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): until bit 7 of +75 is set 0x08861848; then +7 = 2 and with 0x0886A6D4 (fighter, 0x91)
 * failing +7 = 3 and the move 1; else it turns (+11) when +373 is set and it is left of the layer
 * 0x092E88A0's x + 0xC0 (from facing right), or by bit 0 of +754, and the move 3 (s0 kept, 0x20 frame). */
static void special_91_turn_754_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out_tails470(c);
        return;
    }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 0x91; c->r[31] = b[1]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails470(c);
        return;
    }
    uint32_t ra;
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        int left = (int32_t)S16(c->r[16] + 18) < (int32_t)c->r[5];
        if (left) { *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1); ra = b[3]; }
        else ra = b[4];
    } else {
        if (*H(c->r[16] + 754) & 1) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
        ra = b[5];
    }
    ARG(0) = c->r[16];
    c->r[5] = 3; c->r[31] = ra; f_088616EC(c);
    frame_s0_out_tails470(c);
}

/* (fighter): the special 0x91 with the turn by +754. */
SFA_FUNC(0890458C, special_91_turn_754) {
    static const uint32_t b[6] = { 0x0890466Cu, 0x089045B8u, 0x089045D0u, 0x08904630u, 0x08904610u, 0x0890465Cu };
    special_91_turn_754_at(c, b);
}



void f_088616EC(Cpu *c);
void f_08864888(Cpu *c);
void f_0886AE04(Cpu *c);
void f_089049E4(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 1 and the special 0x0886AE04 (fighter, 0x92): holding, it turns (+11) when +373 is set
 * and it is left of the layer 0x092E88A0's x + 0xC0 (from facing right), or by bit 0 of +754, +82 = 0xC
 * and the move 4; else falling onto the floor +132 (0x089049E4 negative) 0x08864888, and otherwise +7 two
 * up and the move 2 (s0 kept, 0x20 frame). */
SFA_FUNC(08904744, special_92_turn_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x92; f_0886AE04(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 373);
        ARG(0) = 0xC;
        int turn;
        if (c->r[5] != 0) {
            *B(c->r[16] + 11) = 0;
            c->r[6] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
            c->r[5] = (int32_t)S16(c->r[16] + 18) < (int32_t)c->r[6];
            turn = c->r[5] != 0;
        } else {
            c->r[5] = *H(c->r[16] + 754) & 1;
            turn = c->r[5] != 0;
        }
        if (turn) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
        *H(c->r[16] + 82) = 0xC;
        ARG(0) = c->r[16];
        c->r[5] = 4; f_088616EC(c);
        frame_s0_out_tails472(c);
        return;
    }
    ARG(0) = c->r[16]; f_089049E4(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = ARG(0) == 0;
    }
    if (land) {
        ARG(0) = c->r[16]; f_08864888(c);
        frame_s0_out_tails472(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7) + 2;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 2; f_088616EC(c);
    frame_s0_out_tails472(c);
}



void f_08904520(Cpu *c);
void f_089046FC(Cpu *c);

/* By the fighter's +192: 2 runs on2, anything else other (a2 left 2). */
static void by_192_is_2(Cpu *c, void (*on2)(Cpu *), uint32_t b1, void (*other)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[6]) { c->r[31] = b1; on2(c); }
    else { c->r[31] = b2; other(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x089046FC when +192 is 2, else 0x08904520. */
SFA_FUNC(089044E0, by_192_46fc_4520) { by_192_is_2(c, f_089046FC, 0x08904500u, f_08904520, 0x08904514u); }



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_0886D440(Cpu *c);

/* A fighter's step that runs 0x0886D440 and 0x088370D8 and then move 0x2B (0x2F with +73). */
static void move_2b_or_2f(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, int mask) {
    c->r[31] = b1; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 73);
    ARG(0) = c->r[5] != 0 ? 0x2F : 0x2B;
    c->r[5] = mask ? ARG(0) & 0xFFFF : ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b3; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 1 (+7), then move 0x2B / 0x2F (a second kind). */
SFA_FUNC(089043AC, state1_move_2b_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    move_2b_or_2f(c, 0x089043CCu, 0x089043D4u, 0x089043F0u, 1);
}



void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_08904B1C(Cpu *c);

/* With +76 set: state 2 (+7), out of play (+237 -1), +82 30, 0x088823E0 (fighter, dx, look) by +73
 * (clear / set pairs) and fn; then 0x08861848. */
static void out_by_76(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t dx1, uint32_t lk1,
                      void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2; c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if (c->r[5] != 0) { c->r[5] = dx1; ARG(0) = lk1; }
        else { c->r[5] = dx0; ARG(0) = lk0; }
        c->r[6] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b1; f_088823E0(c);
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): out on +76, then 0x08904B1C. */
SFA_FUNC(08904400, out_by_76_4b1c) { out_by_76(c, 0xFFFFFFF9u, 0x47, 0xFFFFFFFDu, 0x50, f_08904B1C, 0x08904458u, 0x08904460u, 0x08904468u); }



void f_08861848(Cpu *c);
void f_0886DC78(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The landing step: with +73 set the step bytes +4..+7 become 1, 0, 3, 1. */
static void land_steps(uint32_t x) {
    if (S8(x + 73) == 0) return;
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 3;
    *B(x + 7) = 1;
}

/* (x): the +82 timer down; at 0 the landing steps and 0x0886DC78, else 0x08861848. */
static void timer82_land(Cpu *c, uint32_t ra_land, uint32_t ra_run) {
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    int done = c->r[5] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        land_steps(ARG(0));
        if (c->r[5] != 0) { c->r[5] = 1; c->r[6] = 3; } else c->r[5] = 1;
    }
    ra20_pick(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}

SFA_FUNC(08904478, timer82_land_d) { timer82_land(c, 0x089044C0u, 0x089044D4u); }


#include "step.h"

SFA_FUNC(08904378, step_08904378) { run_step(c, *B(ARG(0) + 7), 0x08A5167Cu, 5, 0x089043A0u); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_08820B7C(Cpu *c);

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

/* (n): 0x08820B7C with n's low half-word. */
SFA_FUNC(0882134C, call_08820B7C_u16) { ARG(0) &= 0xFFFF; WRAP20(0x0882135Cu, f_08820B7C); }

