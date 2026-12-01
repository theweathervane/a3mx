/* The game's object lists and the text pass that ends a screen's frame.
 *
 * Three fixed arrays of objects are run once a frame by the screens that use them: each active object's
 * routine, picked by its type from a table, is called with the object. The loop's counter is kept in
 * GAME + 66 (and read back after every call, as the original does, since a routine could change it).
 *
 *   list        objects at     count  size  active  type  routines
 *   0x08837690  0x09512770     0x20   0xC0  +0      +2    0x08A0FDC8
 *   0x088379B8  0x09514B70     0x10   0xC0  +0      +2    0x08A101F0
 *   0x08887AFC  0x092E2B88     0x20   0x94  +90     +91   0x08A25AA0
 *   0x0883771C  0x09515770     0x2A   0xC0  +0      +2    0x08A10040
 *   0x08854C10  0x09512170     8      0xC0  +0      +2    0x08A16D18
 *   0x08886E18  0x092E3E08     3      0x30  +0      +2    0x08A259F8
 */
#include "../decomp.h"

#define GAME      0x08E75910u
#define BATTLE    0x092E1228u
#define G_COUNTER 66     /* s8: the object loop's counter */

#include "../guest_mem.h"

void f_0880B7BC(Cpu *c); void f_0880EBF8(Cpu *c);   /* the text pass's two parts */
void f_088224DC(Cpu *c);   /* sprites: finish the frame (0) */
void f_088225EC(Cpu *c);   /* sprites: finish a halted frame */
void rt_call_indirect(Cpu *c, uint32_t addr);

typedef struct { gaddr first; uint8_t count; uint16_t size; uint8_t active, type; gaddr routines; } ObjectList;

static void run_list(Cpu *c, const ObjectList *l) {
    gaddr obj = l->first;
    *B(GAME + G_COUNTER) = l->count;
    for (;;) {
        if (*B(obj + l->active) != 0) {
            gaddr fn = W(l->routines)[*B(obj + l->type)];
            c->r[4] = obj; c->r[5] = fn;
            rt_call_indirect(c, fn);
        }
        int8_t left = (int8_t)(S8(GAME + G_COUNTER) - 1);
        *B(GAME + G_COUNTER) = (uint8_t)left;
        if (left == 0) break;
        obj += l->size;
    }
}

static const ObjectList LIST_1 = { 0x09512770u, 0x20, 0xC0, 0, 2, 0x08A0FDC8u };
static const ObjectList LIST_2 = { 0x09514B70u, 0x10, 0xC0, 0, 2, 0x08A101F0u };
static const ObjectList LIST_3 = { 0x092E2B88u, 0x20, 0x94, 90, 91, 0x08A25AA0u };
static const ObjectList LIST_4 = { 0x09515770u, 0x2A, 0xC0, 0, 2, 0x08A10040u };
static const ObjectList LIST_5 = { 0x09512170u, 8, 0xC0, 0, 2, 0x08A16D18u };
static const ObjectList LIST_6 = { 0x092E3E08u, 3, 0x30, 0, 2, 0x08A259F8u };

/* The text pass at a frame's end (unless the frame is skipped), then the sprites finished: the halted
   way while GAME + 0x59 halts the fight (and + 0x92 is clear). */
static void end_of_frame(Cpu *c) {
    if (S8(BATTLE + 23) == 0) {
        c->r[4] = 0;
        f_0880B7BC(c);
        f_0880EBF8(c);
    }
    if (S8(GAME + 146) != 0 || S8(GAME + 89) == 0) CALL1(f_088224DC, 0);
    else f_088225EC(c);
}

#define FRAME(size, call) do { c->r[29] -= (size); call; c->r[29] += (size); } while (0)
/* wrapped: on the boot screen's message steps the project's version is drawn (src/extensions/bootmsg.c) */
SFA_FUNC_WRAPPED(08837690, game_objects_1, bootmsg_objects) { FRAME(0x20, run_list(c, &LIST_1)); }
SFA_FUNC(088379B8, game_objects_2)    { FRAME(0x20, run_list(c, &LIST_2)); }
SFA_FUNC(08887AFC, game_objects_3)    { FRAME(0x20, run_list(c, &LIST_3)); }
SFA_FUNC(0883771C, game_objects_4)    { FRAME(0x20, run_list(c, &LIST_4)); }
SFA_FUNC(08854C10, game_objects_5)    { FRAME(0x20, run_list(c, &LIST_5)); }
SFA_FUNC(08886E18, game_objects_6)    { FRAME(0x20, run_list(c, &LIST_6)); }

/* Two small tables of callbacks, run once a frame unless BATTLE + 37 or + 52 stops them: each used
   entry's routine (kept in the entry itself) is called with the entry. */
typedef struct { gaddr first; int count; uint32_t size, routine; } CallbackTable;
static void run_callbacks(Cpu *c, const CallbackTable *t) {
    if ((S8(BATTLE + 37) | S8(BATTLE + 52)) != 0) return;
    gaddr e = t->first;
    for (int i = 0; i < t->count; i++, e += t->size) {
        if (S8(e) == 0) continue;
        gaddr fn = *W(e + t->routine);
        c->r[4] = e; c->r[5] = fn;
        rt_call_indirect(c, fn);
    }
}
static const CallbackTable CALLBACKS_8  = { 0x095177C8u, 8, 0x14, 16 };
static const CallbackTable CALLBACKS_12 = { 0x09517868u, 12, 0x18, 20 };
SFA_FUNC(08819BBC, game_callbacks_8)  { FRAME(0x20, run_callbacks(c, &CALLBACKS_8)); }
SFA_FUNC(0881EE84, game_callbacks_12) { FRAME(0x20, run_callbacks(c, &CALLBACKS_12)); }
SFA_FUNC(0880B6CC, game_end_of_frame) { FRAME(0x20, end_of_frame(c)); }

/* Empties the third list: every byte of its 32 objects, and its count of free ones (0x095176F9) back
   to 32. */
SFA_FUNC(08823304, game_objects_3_clear) {
    *B(0x095176F9u) = 0x20;
    for (uint32_t i = 0; i < 0x1280u; i++) *B(LIST_3.first + i) = 0;
}

/* ---- the second list's twelve objects run ---- */

#define LIST_2         0x09511090u   /* twelve of 0x168 bytes */
#define LIST_2_STEPS   0x08A10130u   /* by +2 */
#define G_LIST_COUNT   66

void f_088378F8(Cpu *c);   /* (object): its count down, or routine 3 */
void f_08837950(Cpu *c);   /* (object): +311 counted, then +260 */

/* (): the list's twelve objects: each in use counts down and, while not done, ticks and runs its step.
   The steps may read the table, GAME and the object from s0 - s2. */
SFA_FUNC(08837854, run_list_09511090) {
    uint32_t s[3] = { c->r[16], c->r[17], c->r[18] };
    c->r[16] = LIST_2_STEPS; c->r[17] = GAME;
    *B(GAME + G_LIST_COUNT) = 12;
    int8_t left;
    gaddr o = LIST_2;
    do {
        c->r[18] = o;
        if (*B(o) != 0) {
            ARG(0) = o; f_088378F8(c);
            if (c->r[2] == 0) {
                ARG(0) = o; f_08837950(c);
                gaddr step = *W(LIST_2_STEPS + (uint32_t)*B(o + 2) * 4);
                ARG(0) = o; ARG(1) = step;
                rt_call_indirect(c, step);
            }
        }
        left = (int8_t)(S8(GAME + G_LIST_COUNT) - 1);
        *B(GAME + G_LIST_COUNT) = (uint8_t)left;
        o += 0x168;
    } while (left != 0);
    ARG(0) = (uint32_t)(int32_t)left;
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2];
}

/* ---- the first list's twelve objects run, then the second's ---- */

#define LIST_1         0x0950FFB0u   /* twelve of 0x168 bytes */

/* (): the first list's twelve objects run as the second's are, then the second list. The steps may
   read the table, GAME and the object from s0 - s2. */
SFA_FUNC(088377A8, run_lists_0950ffb0) {
    uint32_t s[3] = { c->r[16], c->r[17], c->r[18] };
    c->r[16] = LIST_2_STEPS; c->r[17] = GAME;
    *B(GAME + G_LIST_COUNT) = 12;
    int8_t left;
    gaddr o = LIST_1;
    do {
        c->r[18] = o;
        if (*B(o) != 0) {
            ARG(0) = o; f_088378F8(c);
            if (c->r[2] == 0) {
                ARG(0) = o; f_08837950(c);
                gaddr step = *W(LIST_2_STEPS + (uint32_t)*B(o + 2) * 4);
                ARG(0) = o; ARG(1) = step;
                rt_call_indirect(c, step);
            }
        }
        left = (int8_t)(S8(GAME + G_LIST_COUNT) - 1);
        *B(GAME + G_LIST_COUNT) = (uint8_t)left;
        o += 0x168;
    } while (left != 0);
    c->r[18] = o;
    ARG(0) = (uint32_t)(int32_t)left;
    f_08837854(c);
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2];
}

/* ---- an object queued by its layer ---- */

#define LAYER_COUNTS_A 0x092E2898u   /* u8 by layer */
#define LAYER_LISTS_A  0x092E28A0u   /* 64 bytes a layer */
#define LAYER_COUNTS_B 0x092E2920u
#define LAYER_LISTS_B  0x092E2928u
#define B_HIDE_OBJECTS (0x092E1228u + 36)

/* (object): queued in its layer's two lists; not while the fight's objects are hidden, unless +72. */
SFA_FUNC(088218C4, object_queue_by_layer) {
    gaddr o = ARG(0);
    if (S8(B_HIDE_OBJECTS) != 0 && S8(o + 72) == 0) return;
    uint32_t layer = *B(o + 9), n = *B(LAYER_COUNTS_A + layer);
    *W(LAYER_LISTS_A + layer * 64 + n * 4) = o;
    *W(LAYER_LISTS_B + layer * 64 + n * 4) = o;
    *B(LAYER_COUNTS_A + layer) = (uint8_t)(n + 1);
    *B(LAYER_COUNTS_B + layer) = (uint8_t)(n + 1);
}

#include "../guest_mem.h"
#define GE 0x08E69300u /* the drawing state */

void f_088098CC(Cpu *c);
void f_0880A020(Cpu *c);
void f_089E0BF4(Cpu *c);
void f_089E0BFC(Cpu *c);
void f_089E3138(Cpu *c);
void f_089E4034(Cpu *c);
void f_089E403C(Cpu *c);
void f_089E73B8(Cpu *c);
void f_089EAB14(Cpu *c);
void f_089ECECC(Cpu *c);
void f_089ED51C(Cpu *c);
void f_089F3470(Cpu *c);
void hle_sceDisplaySetFrameBuf(Cpu *c);
void hle_sceDisplaySetMode(Cpu *c);
void hle_sceIoDevctl(Cpu *c);
void hle_sceKernelCreateCallback(Cpu *c);
void hle_sceKernelDeleteCallback(Cpu *c);
void hle_scePowerRegisterCallback(Cpu *c);
void f_088059E8(Cpu *c); void f_089E203C(Cpu *c); void f_089E3F00(Cpu *c); void f_089E732C(Cpu *c); void f_089EA1E8(Cpu *c); void f_089ED490(Cpu *c); void f_089F2898(Cpu *c);





/* The frame's start: the frame count at 0x08E75C58 and the one at 0x08A05908 (unless it is -1)
   move on; 0x0880A020 and 0x089E3138 run; a colour waiting at 0x08E75C5C goes to 0x089E0BF4 and
   one at 0x08E75A14 to 0x089E0BFC; then 0x088098CC, and the two calls that answer 0. A frame
   keeping s0, s1. */
SFA_FUNC(088059E8, frame_start) {
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 16) = s0; *W(sp + 20) = s1; *W(sp + 24) = ra;
    *W(0x08E75C58u) = *W(0x08E75C58u) + 1;
    uint32_t n = *W(0x08A058A0u + 104);
    ARG(0) = n; ARG(1) = 0x08A058A0u; ARG(2) = 0xFFFFFFFFu;
    c->r[17] = 0x08E70000u; c->r[16] = 0x08E70000u;
    if (n != 0xFFFFFFFFu) {
        ARG(0) = n + 1;
        *W(0x08A058A0u + 104) = n + 1;
    }
    f_0880A020(c);
    f_089E3138(c);
    if (*W(0x08E75C5Cu) != 0) {
        ARG(1) = *W(0x08E75C64u);
        ARG(0) = *W(0x08E75C60u); f_089E0BF4(c);
        *W(0x08E75C5Cu) = 0;
    }
    if (*W(0x08E75A14u) != 0) {
        ARG(0) = *W(0x08E75A10u); f_089E0BFC(c);
        *W(0x08E75A14u) = 0;
    }
    f_088098CC(c);
    f_089E4034(c);
    if (c->r[2] == 6 || c->r[2] == 0) f_089E403C(c);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}



/* Two ways out of a routine with s0..s5 kept in a 0x30 frame. */
static void tail_s0_s5_frame30(Cpu *c) {
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

SFA_FUNC(08805AFC, tail_s0_s5_a) { tail_s0_s5_frame30(c); }

SFA_FUNC(08805B14, tail_s0_s5_b) { tail_s0_s5_frame30(c); }

/* (a, b): the pointer pair kept at 0x08AD9284 / 0x08AD928C and its copies at 0x08AD9288 /
   0x08AD9290 set to a and b, the half-word at 0x08AD9294 cleared; 0 returned. */
SFA_FUNC(08805FF8, pointers_9284_set) {
    *W(0x08AD9284u) = ARG(0);
    *W(0x08AD928Cu) = ARG(1);
    *W(0x08AD9288u) = ARG(0);
    *W(0x08AD9290u) = ARG(1);
    *H(0x08AD9294u) = 0;
    c->r[2] = 0;
}

/* (float *x, float *y): the record at 0x08AD9284's +2 and +4 (signed half-words) as floats; 0
   returned (f12, f13 left holding them). */
SFA_FUNC(088061A0, pointer_9284_xy) {
    ARG(2) = *W(0x08AD9284u);
    ARG(3) = (uint32_t)S16(ARG(2) + 2);
    ARG(2) = (uint32_t)S16(ARG(2) + 4);
    c->r[2] = 0;
    FSET(c, 12, (float)(int32_t)ARG(3));
    FSET(c, 13, (float)(int32_t)ARG(2));
    *W(ARG(0)) = c->f[12];
    *W(ARG(1)) = c->f[13];
}

/* (float *x, float *y): the record at 0x08AD928C gets them, cut to whole numbers, at +2 and +4; 0
   returned (as 088061A0 the other way). */
SFA_FUNC(088061D0, pointer_928c_set_xy) {
    c->f[12] = *W(ARG(0));
    ARG(0) = 0x08AE0000u;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    ARG(2) = *W(0x08AD928Cu);
    c->r[2] = 0;
    ARG(3) = c->f[12];
    *H(ARG(2) + 2) = (uint16_t)ARG(3);
    c->f[13] = *W(ARG(1));
    ARG(0) = *W(0x08AD928Cu);
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    ARG(1) = c->f[13];
    *H(ARG(0) + 4) = (uint16_t)ARG(1);
}



/* (rec): for its entries 6 and 7 (the pointers at +0x78 + 4 i), a live one's (word +0 set) float at +72
 * loses 0.1, and the entry is ended (+0 cleared) once that is 0 or below. */
SFA_FUNC(08805E70, fade_entries_6_7) {
    c->f[12] = 0;
    ARG(2) = 0x3DCCCCCDu;
    ARG(1) = 6;
    c->f[13] = ARG(2);
    ARG(0) += 0x18;
    do {
        ARG(2) = *W(ARG(0) + 96);
        ARG(3) = *W(ARG(2));
        if (ARG(3) != 0) {
            c->f[14] = *W(ARG(2) + 72);
            FSET(c, 14, FS(c, 14) - FS(c, 13));
            c->fcc = FCMP(FS(c, 14), FS(c, 12), 14);
            *W(ARG(2) + 72) = c->f[14];
            if (c->fcc) *W(ARG(2)) = 0;
        }
        ARG(1) += 1;
        ARG(2) = (int32_t)ARG(1) < 8;
        ARG(0) += 4;
    } while (ARG(2) != 0);
}



/* (rec, i): +8 the half-word i at 0x08A02F82, +88 and +92 the words i at 0x08AD923C and 0x08AD9220, the
 * floats +36, +40, +44 = 1.0. */
SFA_FUNC(08805C64, set_up_by_i_2f82) {
    ARG(3) = 0x08A00000u;
    ARG(2) = ARG(1) + ARG(1);
    ARG(3) = 0x08A02F82u;
    ARG(2) = *H(ARG(2) + ARG(3));
    ARG(1) <<= 2;
    *W(ARG(0) + 8) = ARG(2);
    ARG(2) = *W(ARG(1) + 0x08AD923Cu);
    *W(ARG(0) + 88) = ARG(2);
    ARG(2) = 0x08AD9220u;
    ARG(1) = *W(ARG(1) + ARG(2));
    ARG(2) = 0x3F800000u;
    *W(ARG(0) + 92) = ARG(1);
    c->f[12] = ARG(2);
    *W(ARG(0) + 36) = c->f[12];
    *W(ARG(0) + 40) = c->f[12];
    *W(ARG(0) + 44) = c->f[12];
}



/* (the tail of an ADPCM encode step; the caller's a0 the sign, a1 the code byte, a2 the state, a3 the
 * high-nibble flag, t0 the step index, t1 the code bits, t2 the predictor, t3 and v0 the delta parts):
 * the predictor moved by the delta and clamped to a half, the step index moved by the word for the code
 * at 0x08A02F98 and kept in 0..0x58, the code put in the low or high nibble of the byte and the predictor
 * and index kept in the state (leaf). */
SFA_FUNC(088071E4, adpcm_step_tail) {
    c->r[9] |= 1;
    c->r[2] = c->r[11] + c->r[2];
    if (ARG(0) == 0) c->r[10] += c->r[2];
    else c->r[10] -= c->r[2];
    c->r[11] = c->r[10];
    c->r[2] = 0x7FFF;
    c->r[2] = (int32_t)c->r[2] < (int32_t)c->r[11];
    c->r[10] = (int32_t)c->r[10] < -32768;
    if (c->r[2] != 0) c->r[11] = 0x7FFF;
    else if (c->r[10] != 0) c->r[11] = 0xFFFF8000u;
    ARG(0) = c->r[9] | ARG(0);
    c->r[10] = 0x08A02F98u;
    c->r[9] = (ARG(0) << 2) + c->r[10];
    c->r[9] = *W(c->r[9]);
    c->r[8] += c->r[9];
    if ((int32_t)c->r[8] < 0) c->r[8] = 0;
    c->r[9] = (int32_t)c->r[8] < 89;
    if (c->r[9] == 0) c->r[8] = 0x58;
    if (ARG(3) != 0) {
        ARG(3) = (uint32_t)S8(ARG(1));
        ARG(0) &= 0xF;
        ARG(0) = ARG(3) | ARG(0);
    } else {
        ARG(0) = (ARG(0) << 4) & 0xF0;
    }
    *B(ARG(1)) = (uint8_t)ARG(0);
    *W(ARG(2)) = c->r[11];
    *B(ARG(2) + 4) = (uint8_t)c->r[8];
}



/* (emitter): its wait +33 one down; at zero the slot +32's particle (+120 table) is started when free
 * (+0 = 1, the source's (+108) position (+12) and speed (+0x30) words, +4 bit 11 and scale +72 = 1.0)
 * with +33 = 2 and +32 the other slot; when busy +33 = 1 to try again. */
SFA_FUNC(08805D98, emit_particle_by_slot) {
    ARG(1) = (uint32_t)S8(ARG(0) + 33) - 1;
    ARG(2) = ARG(1) << 24;
    *B(ARG(0) + 33) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24);
    if (ARG(1) != 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 32);
    ARG(2) = *W(ARG(0) + (ARG(1) << 2) + 120);
    ARG(3) = *W(ARG(2));
    int busy = ARG(3) != 0;
    ARG(3) = 2;
    if (busy) {
        ARG(1) = 1;
        *B(ARG(0) + 33) = 1;
        return;
    }
    c->r[8] = ARG(1) + 1;
    *B(ARG(0) + 33) = 2;
    ARG(1) = c->r[8] & 1;
    if ((int32_t)c->r[8] < 0) ARG(1) = 0 - ARG(1);
    ARG(3) = *W(ARG(0) + 108);
    *B(ARG(0) + 32) = (uint8_t)ARG(1);
    *W(ARG(2)) = 1;
    ARG(0) = ARG(3) + 0xC;
    c->f[12] = *W(ARG(0));
    c->f[13] = *W(ARG(0) + 4);
    ARG(1) = ARG(2) + 0xC;
    c->f[14] = *W(ARG(0) + 8);
    *W(ARG(1)) = c->f[12];
    *W(ARG(1) + 4) = c->f[13];
    *W(ARG(1) + 8) = c->f[14];
    ARG(0) = ARG(3) + 0x30;
    ARG(3) = *W(ARG(0));
    c->r[8] = *W(ARG(0) + 4);
    ARG(1) = ARG(2) + 0x30;
    ARG(0) = *W(ARG(0) + 8);
    *W(ARG(1)) = ARG(3);
    *W(ARG(1) + 4) = c->r[8];
    *W(ARG(1) + 8) = ARG(0);
    ARG(0) = *W(ARG(2) + 4) | 0x800;
    ARG(1) = 0x3F800000u;
    c->f[12] = ARG(1);
    *W(ARG(2) + 4) = ARG(0);
    *W(ARG(2) + 72) = c->f[12];
}



/* (bytes, out, state, high): one IMA ADPCM nibble (the high one with a3 clear) of the byte decoded by
 * the step for the state's index (+4) from 0x08A02FD8 into the predictor (+0), clamped to a half and
 * stored, and the index moved by the nibble's entry at 0x08A02F98 (kept in 0..88). */
SFA_FUNC(0880728C, adpcm_nibble_2fd8) {
    c->r[10] = ARG(3);
    ARG(3) = *B(ARG(2) + 4);
    c->r[9] = ARG(0);
    ARG(0) = *W(ARG(2));
    c->r[8] = *B(c->r[9]);
    if (c->r[10] == 0) c->r[8] = ((uint32_t)((int32_t)c->r[8] >> 4) & 0xF) & 0xFF;
    else c->r[8] = (c->r[8] & 0xF) & 0xFF;
    c->r[9] = ARG(3) << 2;
    c->r[10] = *W(c->r[9] + 0x08A02FD8u);
    c->r[11] = c->r[8] & 4;
    c->r[9] = (uint32_t)((int32_t)c->r[10] >> 3);
    if (c->r[11] != 0) c->r[9] = c->r[10] + c->r[9];
    c->r[11] = c->r[8] & 2;
    int two = c->r[11] != 0;
    c->r[11] = c->r[8] & 1;
    if (two) {
        c->r[11] = (uint32_t)((int32_t)c->r[10] >> 1);
        c->r[9] += c->r[11];
        c->r[11] = c->r[8] & 1;
    }
    int one = c->r[11] != 0;
    c->r[10] = (uint32_t)((int32_t)c->r[10] >> 2);
    if (one) c->r[9] += c->r[10];
    c->r[10] = c->r[8] & 8;
    if (c->r[10] != 0) c->r[9] = 0 - c->r[9];
    ARG(0) = c->r[9] + ARG(0);
    c->r[9] = (int32_t)0x7FFF < (int32_t)ARG(0);
    if (c->r[9] != 0) {
        c->r[9] = (int32_t)ARG(0) < -32768;
        ARG(0) = 0x7FFF;
    } else {
        c->r[9] = (int32_t)ARG(0) < -32768;
        if (c->r[9] != 0) ARG(0) = 0xFFFF8000u;
    }
    *H(ARG(1)) = (uint16_t)ARG(0);
    ARG(1) = 0x08A02F98u;
    c->r[8] <<= 2;
    ARG(1) = *W(c->r[8] + ARG(1));
    ARG(3) += ARG(1);
    int neg = (int32_t)ARG(3) < 0;
    ARG(1) = (int32_t)ARG(3) < 89;
    if (neg) ARG(3) = 0;
    else if (ARG(1) == 0) ARG(3) = 0x58;
    *B(ARG(2) + 4) = (uint8_t)ARG(3);
    *W(ARG(2)) = ARG(0);
}



#define SCR_CUR_A  0x08AD9284u
#define SCR_NEXT_A 0x08AD9288u
#define SCR_CUR_B  0x08AD928Cu
#define SCR_NEXT_B 0x08AD9290u
#define SCR_RUN    0x08AD9294u
#define SCR_COUNT  0x08AD9296u
#define SCR_LIMIT  0x08AD9298u

/* (): r2 the script step: both cursors move to their next; a new run skips a 0x17 (20 bytes) and an 8
 * (4) entry and takes the limit from a 0x41 entry, then counts on from 0; while the count is under the
 * limit it goes on (0); at the end of the limit the next half (0xFF: stop, -1) is the new limit (its
 * size) and both cursors step 2 more; -1 for an 0xFF entry. */
SFA_FUNC(08806028, script_step) {
    c->r[11] = 0x08AE0000u; c->r[10] = 0x08AE0000u;
    c->r[3] = 0x08AE0000u;
    c->r[9] = *W(SCR_NEXT_A);
    *W(SCR_CUR_A) = c->r[9];
    ARG(0) = *W(SCR_NEXT_B);
    *W(SCR_CUR_B) = ARG(0);
    ARG(0) = (uint32_t)S16(SCR_RUN);
    if (ARG(0) != 0) {
        ARG(2) = *W(SCR_CUR_B);
    } else {
        c->r[2] = (uint32_t)S16(c->r[9]);
        ARG(0) = c->r[2] & 0xFF;
        if (c->r[2] == 0xFF) { c->r[2] = 0xFFFFFFFFu; return; }
        ARG(1) = 0x17;
        if (ARG(0) == ARG(1)) {
            ARG(0) = *W(SCR_CUR_B);
            c->r[9] += 0x14;
            *W(SCR_CUR_A) = c->r[9];
            ARG(0) += 0x14;
            *W(SCR_CUR_B) = ARG(0);
            c->r[2] = (uint32_t)S16(c->r[9]);
            ARG(0) = c->r[2] & 0xFF;
        }
        ARG(1) = 8;
        if (ARG(0) == ARG(1)) {
            ARG(0) = *W(SCR_CUR_B);
            c->r[9] += 4;
            *W(SCR_CUR_A) = c->r[9];
            ARG(0) += 4;
            *W(SCR_CUR_B) = ARG(0);
        }
        ARG(1) = (uint32_t)S16(c->r[9]);
        c->r[9] += 2;
        ARG(1) &= 0xFF;
        ARG(2) = 0x41;
        *W(SCR_CUR_A) = c->r[9];
        if (ARG(1) == ARG(2)) {
            c->r[9] += 4;
            ARG(0) = (uint32_t)S16(c->r[9]);
            ARG(1) = 0x08AE0000u;
            ARG(2) = *W(SCR_CUR_B);
            c->r[9] += 2;
            *H(SCR_LIMIT) = (uint16_t)ARG(0);
            *W(SCR_CUR_A) = c->r[9];
            ARG(0) = ARG(2) + 8;
            *W(SCR_CUR_B) = ARG(0);
        }
        *H(SCR_RUN) = 1;
        ARG(0) = 0x08AE0000u;
        *H(SCR_COUNT) = 0;
        ARG(2) = *W(SCR_CUR_B);
    }
    ARG(0) = c->r[9] + 6;
    ARG(1) = ARG(2) + 6;
    *W(SCR_NEXT_A) = ARG(0);
    *W(SCR_NEXT_B) = ARG(1);
    c->r[2] = (uint32_t)S16(SCR_COUNT);
    ARG(1) = 0x08AE0000u;
    c->r[12] = (uint32_t)S16(SCR_LIMIT);
    c->r[12] = (int32_t)c->r[2] < (int32_t)c->r[12];
    if (c->r[12] != 0) {
        ARG(1) = c->r[2] + 1;
        *H(SCR_COUNT) = (uint16_t)ARG(1);
        c->r[2] = 0;
        return;
    }
    c->r[2] = (uint32_t)S16(c->r[9]);
    c->r[12] = 0xFF;
    if (c->r[2] == c->r[12]) { *H(SCR_RUN) = 0; c->r[2] = 0xFFFFFFFFu; return; }
    if ((int32_t)c->r[2] < 0) c->r[2] = 0 - c->r[2];
    c->r[9] += 2;
    *H(SCR_LIMIT) = (uint16_t)c->r[2];
    ARG(1) = ARG(2) + 2;
    *W(SCR_CUR_A) = c->r[9];
    ARG(2) = c->r[9] + 6;
    *W(SCR_CUR_B) = ARG(1);
    ARG(1) += 6;
    *W(SCR_NEXT_A) = ARG(2);
    *W(SCR_NEXT_B) = ARG(1);
    *H(SCR_COUNT) = 1;
    c->r[2] = 0;
}



void f_08806FF0(Cpu *c);

/* (rec): 0x08806FF0 (clear the record's two words) for a record, nothing for none. */
SFA_FUNC(08806FE8, rec_clear_if_any) {
    if (ARG(0) == 0) return;
    f_08806FF0(c);
}



void f_08805FF8(Cpu *c);
void f_08806028(Cpu *c);
void f_088061A0(Cpu *c);
void f_088061D0(Cpu *c);

/* (obj): 0x08805FF8 with the +116 and +96 owners' entries; +28 less 1/15 (0x3D888889); then until
 * 0x08806028 is set, 0x088061A0 and the 0x08AD929C/0x08AD92A0 pair each moved on by +28 for
 * 0x088061D0. */
SFA_FUNC(08805CC0, scroll_pair_loop) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 116);
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) = *W(ARG(0) + 92);
    c->r[5] = *W(c->r[5] + 92);
    ARG(0) = *W(ARG(0) + 4);
    c->r[5] = *W(c->r[5] + 4);
    ARG(0) = *W(ARG(0) + 4);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    c->r[5] = *W(c->r[5] + 4); f_08805FF8(c);
    ARG(0) = 0x3D888889u;
    c->f[12] = *W(c->r[16] + 28);
    c->f[13] = ARG(0);
    FSET(c, 12, FS(c, 12) - FS(c, 13));
    c->r[20] = 0x08AE0000u;
    c->r[18] = 0x08AE0000u;
    c->r[19] = 0x08AD929Cu;
    c->r[17] = 0x08AD92A0u;
    *W(c->r[16] + 28) = c->f[12];
    for (;;) {
        f_08806028(c);
        ARG(0) = c->r[19];
        if (c->r[2] != 0) break;
        c->r[5] = c->r[17]; f_088061A0(c);
        c->f[12] = *W(c->r[16] + 28);
        c->f[13] = *W(c->r[20] - 28004);
        c->f[14] = *W(c->r[18] - 28000);
        FSET(c, 12, FS(c, 13) + FS(c, 12));
        ARG(0) = c->r[19];
        c->r[5] = c->r[17];
        *W(c->r[20] - 28004) = c->f[12];
        c->f[12] = *W(c->r[16] + 28);
        FSET(c, 12, FS(c, 14) + FS(c, 12));
        *W(c->r[18] - 28000) = c->f[12];
        f_088061D0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_089E0B64(Cpu *c);
void f_089E0CA4(Cpu *c);
void f_089E0CAC(Cpu *c);
void f_089E0CC4(Cpu *c);
void f_089E0CCC(Cpu *c);
void f_089E0CD4(Cpu *c);
void f_089E0CDC(Cpu *c);
void f_089E0CE4(Cpu *c);
void f_089E0CEC(Cpu *c);
void f_089E0CF4(Cpu *c);
void f_089E0D4C(Cpu *c);
void f_089E0DBC(Cpu *c);

/* (): the 0x08E75FA8 scene: its camera (0x089E0CCC/0x089E0CD4) and each of its 8 models present
 * drawn (0x089E0CDC, 0x089E0CC4, 0x089E0CA4 0x810, 0x089E0CAC, 0x089E0CE4, position, rotation,
 * scale, 0x089E0CF4, 0x089E0D4C); then 0x089E0DBC (count) and 0x089E0B64 (0x08AD9258 words). */
SFA_FUNC(08805ECC, draw_scene_models) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[17] = 0x08E75FA8u; f_089E0CC4(c);
    c->f[12] = *W(c->r[17] + 36);
    c->f[13] = *W(c->r[17] + 40);
    c->f[14] = *W(c->r[17] + 44);
    ARG(0) = 0; f_089E0CCC(c);
    c->r[5] = *W(c->r[17] + 72);
    c->r[6] = *W(c->r[17] + 76);
    c->r[7] = *W(c->r[17] + 80);
    ARG(0) = 0; f_089E0CD4(c);
    c->r[19] = 0;
    c->r[18] = 0;
    do {
        c->r[16] = *W(c->r[17] + 96);
        ARG(0) = *W(c->r[16]);
        if (ARG(0) != 0) {
            ARG(0) = 0; f_089E0CDC(c);
            f_089E0CC4(c);
            ARG(0) = 0x810; f_089E0CA4(c);
            c->r[5] = *W(c->r[16] + 4);
            ARG(0) = 0xFFFFFFFFu; f_089E0CAC(c);
            ARG(0) = c->r[16] + 0x48; f_089E0CE4(c);
            c->f[12] = *W(c->r[16] + 12);
            c->f[13] = *W(c->r[16] + 16);
            c->f[14] = *W(c->r[16] + 20);
            ARG(0) = 0; f_089E0CCC(c);
            c->r[5] = *W(c->r[16] + 48);
            c->r[6] = *W(c->r[16] + 52);
            c->r[7] = *W(c->r[16] + 56);
            ARG(0) = 0; f_089E0CD4(c);
            c->f[12] = *W(c->r[16] + 36);
            c->f[13] = *W(c->r[16] + 40);
            c->f[14] = *W(c->r[16] + 44);
            ARG(0) = 0; f_089E0CEC(c);
            ARG(0) = *W(c->r[16] + 88); f_089E0CF4(c);
            ARG(0) = *W(c->r[16] + 92); f_089E0D4C(c);
            c->r[19] += 1;
        }
        c->r[18] += 1;
        ARG(0) = (int32_t)c->r[18] < 8;
        c->r[17] += 4;
    } while (ARG(0) != 0);
    ARG(0) = c->r[19]; f_089E0DBC(c);
    c->r[5] = 0x08AD9258u;
    ARG(0) = *W(0x08AD9258u);
    c->r[6] = *W(c->r[5] + 8);
    c->r[5] = *W(c->r[5] + 4); f_089E0B64(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

