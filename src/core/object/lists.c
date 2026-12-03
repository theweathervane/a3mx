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
#include "../frames.h"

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
            ARG(0) = obj; ARG(1) = fn;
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
        ARG(0) = 0;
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
        ARG(0) = e; ARG(1) = fn;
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
            if (RESULT == 0) {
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
            if (RESULT == 0) {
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
    gaddr sp = frame_alloc(c, 0x20);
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
    if (RESULT == 6 || RESULT == 0) f_089E403C(c);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x20);
}



/* Two ways out of a routine with s0..s5 kept in a 0x30 frame. */
static void tail_s0_s5_frame30(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28); c->r[20] = *W(c->r[29] + 32); c->r[21] = *W(c->r[29] + 36);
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
    RETURN(0);
}

/* (float *x, float *y): the record at 0x08AD9284's +2 and +4 (signed half-words) as floats; 0
   returned (f12, f13 left holding them). */
SFA_FUNC(088061A0, pointer_9284_xy) {
    ARG(2) = *W(0x08AD9284u);
    ARG(3) = (uint32_t)S16(ARG(2) + 2);
    ARG(2) = (uint32_t)S16(ARG(2) + 4);
    RETURN(0);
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
    RETURN(0);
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
    RETURN(c->r[11] + RESULT);
    if (ARG(0) == 0) c->r[10] += RESULT;
    else c->r[10] -= RESULT;
    c->r[11] = c->r[10];
    RETURN(0x7FFF);
    RETURN((int32_t)RESULT < (int32_t)c->r[11]);
    c->r[10] = (int32_t)c->r[10] < -32768;
    if (RESULT != 0) c->r[11] = 0x7FFF;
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
    uint32_t t0 = get_reg(c, R_T0);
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
    t0 = set_reg(c, R_T0, ARG(1) + 1);
    *B(ARG(0) + 33) = 2;
    ARG(1) = t0 & 1;
    if ((int32_t)t0 < 0) ARG(1) = 0 - ARG(1);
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
    t0 = set_reg(c, R_T0, *W(ARG(0) + 4));
    ARG(1) = ARG(2) + 0x30;
    ARG(0) = *W(ARG(0) + 8);
    *W(ARG(1)) = ARG(3);
    *W(ARG(1) + 4) = t0;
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
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    t2 = set_reg(c, R_T2, ARG(3));
    ARG(3) = *B(ARG(2) + 4);
    t1 = set_reg(c, R_T1, ARG(0));
    ARG(0) = *W(ARG(2));
    t0 = set_reg(c, R_T0, *B(t1));
    if (t2 == 0) t0 = set_reg(c, R_T0, ((uint32_t)((int32_t)t0 >> 4) & 0xF) & 0xFF);
    else t0 = set_reg(c, R_T0, (t0 & 0xF) & 0xFF);
    t1 = set_reg(c, R_T1, ARG(3) << 2);
    t2 = set_reg(c, R_T2, *W(t1 + 0x08A02FD8u));
    t3 = set_reg(c, R_T3, t0 & 4);
    t1 = set_reg(c, R_T1, (uint32_t)((int32_t)t2 >> 3));
    if (t3 != 0) t1 = set_reg(c, R_T1, t2 + t1);
    t3 = set_reg(c, R_T3, t0 & 2);
    int two = t3 != 0;
    t3 = set_reg(c, R_T3, t0 & 1);
    if (two) {
        t3 = set_reg(c, R_T3, (uint32_t)((int32_t)t2 >> 1));
        t1 = set_reg(c, R_T1, t1 + (t3));
        t3 = set_reg(c, R_T3, t0 & 1);
    }
    int one = t3 != 0;
    t2 = set_reg(c, R_T2, (uint32_t)((int32_t)t2 >> 2));
    if (one) t1 = set_reg(c, R_T1, t1 + (t2));
    t2 = set_reg(c, R_T2, t0 & 8);
    if (t2 != 0) t1 = set_reg(c, R_T1, 0 - t1);
    ARG(0) = t1 + ARG(0);
    t1 = set_reg(c, R_T1, (int32_t)0x7FFF < (int32_t)ARG(0));
    if (t1 != 0) {
        t1 = set_reg(c, R_T1, (int32_t)ARG(0) < -32768);
        ARG(0) = 0x7FFF;
    } else {
        t1 = set_reg(c, R_T1, (int32_t)ARG(0) < -32768);
        if (t1 != 0) ARG(0) = 0xFFFF8000u;
    }
    *H(ARG(1)) = (uint16_t)ARG(0);
    ARG(1) = 0x08A02F98u;
    t0 = set_reg(c, R_T0, t0 << 2);
    ARG(1) = *W(t0 + ARG(1));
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
    uint32_t t1 = get_reg(c, R_T1), t4 = get_reg(c, R_T4);
    set_reg(c, R_T3, 0x08AE0000u); set_reg(c, R_T2, 0x08AE0000u);
    set_reg(c, R_V1, 0x08AE0000u);
    t1 = set_reg(c, R_T1, *W(SCR_NEXT_A));
    *W(SCR_CUR_A) = t1;
    ARG(0) = *W(SCR_NEXT_B);
    *W(SCR_CUR_B) = ARG(0);
    ARG(0) = (uint32_t)S16(SCR_RUN);
    if (ARG(0) != 0) {
        ARG(2) = *W(SCR_CUR_B);
    } else {
        RETURN((uint32_t)S16(t1));
        ARG(0) = RESULT & 0xFF;
        if (RESULT == 0xFF) { RETURN(0xFFFFFFFFu); return; }
        ARG(1) = 0x17;
        if (ARG(0) == ARG(1)) {
            ARG(0) = *W(SCR_CUR_B);
            t1 = set_reg(c, R_T1, t1 + 0x14);
            *W(SCR_CUR_A) = t1;
            ARG(0) += 0x14;
            *W(SCR_CUR_B) = ARG(0);
            RETURN((uint32_t)S16(t1));
            ARG(0) = RESULT & 0xFF;
        }
        ARG(1) = 8;
        if (ARG(0) == ARG(1)) {
            ARG(0) = *W(SCR_CUR_B);
            t1 = set_reg(c, R_T1, t1 + 4);
            *W(SCR_CUR_A) = t1;
            ARG(0) += 4;
            *W(SCR_CUR_B) = ARG(0);
        }
        ARG(1) = (uint32_t)S16(t1);
        t1 = set_reg(c, R_T1, t1 + 2);
        ARG(1) &= 0xFF;
        ARG(2) = 0x41;
        *W(SCR_CUR_A) = t1;
        if (ARG(1) == ARG(2)) {
            t1 = set_reg(c, R_T1, t1 + 4);
            ARG(0) = (uint32_t)S16(t1);
            ARG(1) = 0x08AE0000u;
            ARG(2) = *W(SCR_CUR_B);
            t1 = set_reg(c, R_T1, t1 + 2);
            *H(SCR_LIMIT) = (uint16_t)ARG(0);
            *W(SCR_CUR_A) = t1;
            ARG(0) = ARG(2) + 8;
            *W(SCR_CUR_B) = ARG(0);
        }
        *H(SCR_RUN) = 1;
        ARG(0) = 0x08AE0000u;
        *H(SCR_COUNT) = 0;
        ARG(2) = *W(SCR_CUR_B);
    }
    ARG(0) = t1 + 6;
    ARG(1) = ARG(2) + 6;
    *W(SCR_NEXT_A) = ARG(0);
    *W(SCR_NEXT_B) = ARG(1);
    RETURN((uint32_t)S16(SCR_COUNT));
    ARG(1) = 0x08AE0000u;
    t4 = set_reg(c, R_T4, (uint32_t)S16(SCR_LIMIT));
    t4 = set_reg(c, R_T4, (int32_t)RESULT < (int32_t)t4);
    if (t4 != 0) {
        ARG(1) = RESULT + 1;
        *H(SCR_COUNT) = (uint16_t)ARG(1);
        RETURN(0);
        return;
    }
    RETURN((uint32_t)S16(t1));
    t4 = set_reg(c, R_T4, 0xFF);
    if (RESULT == t4) { *H(SCR_RUN) = 0; RETURN(0xFFFFFFFFu); return; }
    if ((int32_t)RESULT < 0) RETURN(0 - RESULT);
    t1 = set_reg(c, R_T1, t1 + 2);
    *H(SCR_LIMIT) = (uint16_t)RESULT;
    ARG(1) = ARG(2) + 2;
    *W(SCR_CUR_A) = t1;
    ARG(2) = t1 + 6;
    *W(SCR_CUR_B) = ARG(1);
    ARG(1) += 6;
    *W(SCR_NEXT_A) = ARG(2);
    *W(SCR_NEXT_B) = ARG(1);
    *H(SCR_COUNT) = 1;
    RETURN(0);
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
    frame_alloc(c, 0x30);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = *W(s0 + 116);
    ARG(1) = *W(s0 + 96);
    ARG(0) = *W(ARG(0) + 92);
    ARG(1) = *W(ARG(1) + 92);
    ARG(0) = *W(ARG(0) + 4);
    ARG(1) = *W(ARG(1) + 4);
    ARG(0) = *W(ARG(0) + 4);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 32, 4);
    frame_keep_ra(c, 36);
    ARG(1) = *W(ARG(1) + 4); call(c, f_08805FF8, 0x08805D04u);
    ARG(0) = 0x3D888889u;
    c->f[12] = *W(s0 + 28);
    c->f[13] = ARG(0);
    FSET(c, 12, FS(c, 12) - FS(c, 13));
    gaddr s4 = set_s(c, 4, 0x08AE0000u);
    gaddr s2 = set_s(c, 2, 0x08AE0000u);
    gaddr s3 = set_s(c, 3, 0x08AD929Cu);
    gaddr s1 = set_s(c, 1, 0x08AD92A0u);
    *W(s0 + 28) = c->f[12];
    for (;;) {
        call(c, f_08806028, 0x08805D34u);
        ARG(0) = s3;
        if (RESULT != 0) break;
        ARG(1) = s1; call(c, f_088061A0, 0x08805D44u);
        c->f[12] = *W(s0 + 28);
        c->f[13] = *W(s4 - 28004);
        c->f[14] = *W(s2 - 28000);
        FSET(c, 12, FS(c, 13) + FS(c, 12));
        ARG(0) = s3;
        ARG(1) = s1;
        *W(s4 - 28004) = c->f[12];
        c->f[12] = *W(s0 + 28);
        FSET(c, 12, FS(c, 14) + FS(c, 12));
        *W(s2 - 28000) = c->f[12];
        call(c, f_088061D0, 0x08805D70u);
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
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
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    frame_keep_ra(c, 32);
    s1 = set_s(c, 1, 0x08E75FA8u); call(c, f_089E0CC4, 0x08805EF0u);
    c->f[12] = *W(s1 + 36);
    c->f[13] = *W(s1 + 40);
    c->f[14] = *W(s1 + 44);
    ARG(0) = 0; call(c, f_089E0CCC, 0x08805F04u);
    ARG(1) = *W(s1 + 72);
    ARG(2) = *W(s1 + 76);
    ARG(3) = *W(s1 + 80);
    ARG(0) = 0; call(c, f_089E0CD4, 0x08805F18u);
    s3 = set_s(c, 3, 0);
    s2 = set_s(c, 2, 0);
    do {
        s0 = set_s(c, 0, *W(s1 + 96));
        ARG(0) = *W(s0);
        if (ARG(0) != 0) {
            ARG(0) = 0; call(c, f_089E0CDC, 0x08805F38u);
            call(c, f_089E0CC4, 0x08805F40u);
            ARG(0) = 0x810; call(c, f_089E0CA4, 0x08805F48u);
            ARG(1) = *W(s0 + 4);
            ARG(0) = 0xFFFFFFFFu; call(c, f_089E0CAC, 0x08805F54u);
            ARG(0) = s0 + 0x48; call(c, f_089E0CE4, 0x08805F5Cu);
            c->f[12] = *W(s0 + 12);
            c->f[13] = *W(s0 + 16);
            c->f[14] = *W(s0 + 20);
            ARG(0) = 0; call(c, f_089E0CCC, 0x08805F70u);
            ARG(1) = *W(s0 + 48);
            ARG(2) = *W(s0 + 52);
            ARG(3) = *W(s0 + 56);
            ARG(0) = 0; call(c, f_089E0CD4, 0x08805F84u);
            c->f[12] = *W(s0 + 36);
            c->f[13] = *W(s0 + 40);
            c->f[14] = *W(s0 + 44);
            ARG(0) = 0; call(c, f_089E0CEC, 0x08805F98u);
            ARG(0) = *W(s0 + 88); call(c, f_089E0CF4, 0x08805FA0u);
            ARG(0) = *W(s0 + 92); call(c, f_089E0D4C, 0x08805FA8u);
            s3 = set_s(c, 3, s3 + (1));
        }
        s2 = set_s(c, 2, s2 + (1));
        ARG(0) = (int32_t)s2 < 8;
        s1 = set_s(c, 1, s1 + (4));
    } while (ARG(0) != 0);
    ARG(0) = s3; call(c, f_089E0DBC, 0x08805FC4u);
    ARG(1) = 0x08AD9258u;
    ARG(0) = *W(0x08AD9258u);
    ARG(2) = *W(ARG(1) + 8);
    ARG(1) = *W(ARG(1) + 4); call(c, f_089E0B64, 0x08805FDCu);
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}



void f_089E0540(Cpu *c);
void f_089E0B64(Cpu *c);
void f_089E0C24(Cpu *c);
void f_089E0C44(Cpu *c);
void f_089E0C4C(Cpu *c);

/* Tail of a mode's end (s0 the mode, s1 the 0x08E70000 state): the four 0x089E0C24 releases,
 * the loaded buffers freed (0x089E0540: the 0x08AD9220 / 0x08AD923C tables' words, 0x08AD9048 /
 * 0x08AD904C), the seven 0x089E0C44 handles at 0x08AD9268..0x08AD9280 released, the mode count
 * +22800 on and +2 cleared, 0x089E0C4C (0) and the 0x089E0B64 fade to black; s0..s5 and ra
 * restored, the 0x30 frame popped. */
SFA_FUNC(08805B1C, mode_end_release) {
    for (uint32_t k = 1; k <= 4; k++) { ARG(0) = k; call(c, f_089E0C24, 0x08805B24u + 8 * (k - 1)); }
    c->r[18] = 0x08AE0000u;
    c->r[19] = 0x08AD9220u;
    c->r[20] = 0x08AE0000u;
    c->r[21] = 0x08AD923Cu;
    static const struct { uint8_t tab, off; } fr[] = {
        { 0, 24 }, { 1, 24 }, { 0, 20 }, { 1, 20 }, { 0, 16 }, { 0, 12 }, { 1, 12 }, { 0, 8 }, { 0, 4 }, { 1, 4 },
        { 0, 0 }, { 1, 0 },
    };
    for (int i = 0; i < 12; i++) {
        ARG(0) = *W((fr[i].tab ? 0x08AD923Cu : 0x08AD9220u) + fr[i].off);
        c->r[31] = i == 0 ? 0x08805B4Cu : 0x08805B5Cu + 8 * (i - 1);
        f_089E0540(c);
    }
    for (int i = 0; i < 7; i++) {
        ARG(0) = *W(0x08AD9280u - 4 * i);
        c->r[31] = 0x08805BB8u + 0xC * i;
        f_089E0C44(c);
    }
    ARG(0) = *W(0x08AD9048u); call(c, f_089E0540, 0x08805C18u);
    ARG(0) = *W(0x08AD904Cu); f_089E0540(c);
    uint32_t n = *H(c->r[17] + 22800);
    *H(c->r[16] + 2) = 0;
    *H(c->r[17] + 22800) = (uint16_t)(n + 1);
    ARG(0) = 0; call(c, f_089E0C4C, 0x08805C30u);
    ARG(0) = 0xFF000000u; ARG(1) = 0xFF000000u; ARG(2) = 0xFF000000u;
    call(c, f_089E0B64, 0x08805C40u);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_088071E4(Cpu *c);

/* (sample, out, state, odd): one ADPCM encode step. The difference of the 16-bit sample from the
 * state's prediction (+0) is quantised against the step size of the state's index (+4, table
 * 0x08A02FD8) into the code bits 8 (sign), 4, 2 and 1; the 1 bit and the rest of the step are the
 * tail 0x088071E4. Here the 1 bit is clear: the prediction moves by the accumulated step and is
 * clamped to 16 bits, the index moves by the 0x08A02F98 table (0..88), and the code goes into the
 * low nibble of *out (odd) or the high one. */
SFA_FUNC(08807164, adpcm_encode_step) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3), t4 = get_reg(c, R_T4), t5 = get_reg(c, R_T5);
    uint32_t st = ARG(2);
    t0 = set_reg(c, R_T0, *B(st + 4));
    t2 = set_reg(c, R_T2, *W(st));
    t4 = set_reg(c, R_T4, *W(0x08A02FD8u + (t0 << 2)));
    t1 = set_reg(c, R_T1, (t0 << 2));
    int32_t diff = S16(ARG(0)) - (int32_t)t2;
    ARG(0) = 0;
    t3 = set_reg(c, R_T3, (uint32_t)((int32_t)t4 >> 1));
    if (diff < 0) { ARG(0) = 8; diff = -diff; }
    t1 = set_reg(c, R_T1, 0);
    RETURN((uint32_t)((int32_t)t4 >> 3));
    t5 = set_reg(c, R_T5, diff < (int32_t)t4);
    if (t5 == 0) {
        t1 = set_reg(c, R_T1, 4);
        diff -= (int32_t)t4;
        c->r[2] += t4;
    }
    t4 = set_reg(c, R_T4, t3);
    t5 = set_reg(c, R_T5, diff < (int32_t)t4);
    t3 = set_reg(c, R_T3, (uint32_t)((int32_t)t4 >> 1));
    if (t5 == 0) {
        t1 = set_reg(c, R_T1, t1 | 2);
        diff -= (int32_t)t4;
        c->r[2] += t4;
    }
    v1 = set_reg(c, R_V1, diff < (int32_t)t3);
    if (v1 == 0) { f_088071E4(c); return; }
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);

    if (ARG(0) == 0) t2 = set_reg(c, R_T2, t2 + RESULT);
    else t2 = set_reg(c, R_T2, t2 - RESULT);
    t3 = set_reg(c, R_T3, t2);
    RETURN(0x7FFF < (int32_t)t3);
    t2 = set_reg(c, R_T2, (int32_t)t2 < -32768);
    if (RESULT != 0) t3 = set_reg(c, R_T3, 0x7FFF);
    else if (t2 != 0) t3 = set_reg(c, R_T3, 0xFFFF8000u);
    uint32_t code = t1 | ARG(0);
    ARG(0) = code;
    t2 = set_reg(c, R_T2, 0x08A02F98u);
    t1 = set_reg(c, R_T1, *W(0x08A02F98u + (code << 2)));
    int32_t idx = (int32_t)t0 + (int32_t)t1;
    if (idx < 0) idx = 0;
    if (idx >= 89) idx = 0x58;
    t0 = set_reg(c, R_T0, (uint32_t)idx);
    if (ARG(3) != 0) {
        ARG(3) = (uint32_t)S8(ARG(1));
        ARG(0) = ARG(3) | (code & 0xF);
    } else ARG(0) = (code << 4) & 0xF0;
    *B(ARG(1)) = (uint8_t)ARG(0);
    *W(st) = t3;
    *B(st + 4) = (uint8_t)t0;
}



void f_08805B14(Cpu *c);
void f_08805B1C(Cpu *c);
void f_08806860(Cpu *c);
void f_08805B0C(Cpu *c);

/* 0x08806860, then on at 0x08805B14. */
SFA_FUNC(08805B0C, boot_call_6860) {
    call(c, f_08806860, 0x08805B14u);
    f_08805B14(c);
}

/* a0 == a1 goes to the 0x08806860 step (0x08805B0C), else on at 0x08805B1C. */
SFA_FUNC(08805B04, boot_compare_step) {
    if (ARG(0) != ARG(1)) { f_08805B1C(c); return; }
    f_08805B0C(c);
}



void f_08805AFC(Cpu *c);
void f_08805B04(Cpu *c);
void f_08806204(Cpu *c);

/* The main loop's first step (0x08E75910 +2 0 runs the boot set-up 0x08806204 first), in the
 * loop's 0x30 frame (s0..s5). */
SFA_FUNC(08805AC0, main_loop_enter) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[17];
    c->r[17] = 0x08E70000u;
    *W(sp + 16) = c->r[16];
    c->r[16] = 0x08E75910u;
    ARG(0) = *H(0x08E75910u + 2);
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[19];
    *W(sp + 32) = c->r[20];
    *W(sp + 36) = c->r[21];
    *W(sp + 40) = c->r[31];
    ARG(1) = 1;
    if (ARG(0) != 0) { f_08805B04(c); return; }
    call(c, f_08806204, 0x08805AFCu);
    f_08805AFC(c);
}



/* An ADPCM block encoder (src, dst, count, state; the step table 0x08A02FD8 and the index
 * table 0x08A02F98) in a 0x10 frame keeping s0 / s1. Each sample: the difference of the next
 * 16-bit sample from the prediction (t1, the state's +0) quantised against the step v0 into
 * the code bits (8 sign, 4, 2, 1, the accumulated step t8); the prediction moves and is
 * clamped (t5 = 0x7FFF); the index t0 (+4) moves by the table (0..88) and the next step comes
 * from the step table; codes go in pairs into dst (a0 the half). At the end the last half
 * byte and the state are stored. 0x088070A8 enters where a sample's code takes its 1 bit. */
static void adpcm_block_run(Cpu *c, int entry) {
    if (entry) goto bit1;
    c->r[29] -= 0x10;
    {
        uint32_t st = ARG(3);
        c->r[8] = *B(st + 4);
        c->r[11] = ARG(1);
        ARG(1) = 0x08A02FD8u;
        RETURN(c->r[8] << 2);
        c->r[10] = ARG(0);
        c->r[9] = *W(st);
        ARG(0) = RESULT + ARG(1);
        RETURN(*W(ARG(0)));
        *W(c->r[29]) = c->r[16];
        *W(c->r[29] + 4) = c->r[17];
        ARG(0) = 1;
        if ((int32_t)ARG(2) <= 0) goto done;
        c->r[12] = 0x08A02F98u;
        c->r[13] = 0x7FFF;
    }
    for (;;) {
        c->r[16] = (uint32_t)S16(c->r[10]);
        c->r[10] += 2;
        c->r[16] -= c->r[9];
        c->r[15] = 0;
        if ((int32_t)c->r[16] < 0) { c->r[15] = 8; c->r[16] = 0 - c->r[16]; }
        c->r[14] = 0;
        c->r[25] = (int32_t)c->r[16] < (int32_t)RESULT;
        c->r[24] = (uint32_t)((int32_t)RESULT >> 3);
        if (c->r[25] == 0) { c->r[14] = 4; c->r[16] -= RESULT; c->r[24] += RESULT; }
        RETURN((uint32_t)((int32_t)RESULT >> 1));
        c->r[17] = (int32_t)c->r[16] < (int32_t)RESULT;
        c->r[25] = (uint32_t)((int32_t)RESULT >> 1);
        if (c->r[17] == 0) { c->r[14] |= 2; c->r[16] -= RESULT; c->r[24] += RESULT; }
        RETURN((int32_t)c->r[16] < (int32_t)c->r[25]);
        if (RESULT == 0) {
bit1:
            c->r[14] |= 1;
            c->r[24] += c->r[25];
        }
        RETURN(c->r[15] == 0 ? c->r[9] + c->r[24] : c->r[9] - c->r[24]);
        c->r[9] = RESULT;
        c->r[24] = (int32_t)c->r[13] < (int32_t)c->r[9];
        RETURN((int32_t)RESULT < -32768);
        if (c->r[24] != 0) c->r[9] = c->r[13];
        else if (RESULT != 0) c->r[9] = 0xFFFF8000u;
        c->r[15] = c->r[14] | c->r[15];
        RETURN(*W(c->r[12] + (c->r[15] << 2)));
        c->r[8] += RESULT;
        if ((int32_t)c->r[8] < 0) c->r[8] = 0;
        RETURN((int32_t)c->r[8] < 89);
        if (RESULT == 0) c->r[8] = 0x58;
        RETURN(*W((c->r[8] << 2) + ARG(1)));
        if (ARG(0) != 0) c->r[3] = (c->r[15] << 4) & 0xF0;
        else {
            c->r[14] = (c->r[15] & 0xF) | c->r[3];
            *B(c->r[11]) = (uint8_t)c->r[14];
            c->r[11]++;
        }
        ARG(2)--;
        ARG(0) = ARG(0) < 1;
        if ((int32_t)ARG(2) <= 0) break;
    }
done:
    if (ARG(0) == 0) *B(c->r[11]) = (uint8_t)c->r[3];
    *W(ARG(3)) = c->r[9];
    *B(ARG(3) + 4) = (uint8_t)c->r[8];
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

SFA_FUNC(08807000, adpcm_encode_samples) { adpcm_block_run(c, 0); }

SFA_FUNC(088070A8, adpcm_encode_block) { adpcm_block_run(c, 1); }



#define SC 0x08E75FA8u   /* the scene: +0 its step, +12 / +16 timers, +96..+112 its four objects */

void f_08805C64(Cpu *c);
void f_08805CC0(Cpu *c);
void f_08805D98(Cpu *c);
void f_08805E70(Cpu *c);
void f_08805ECC(Cpu *c);
void f_089E0CB4(Cpu *c);
void f_089E0CBC(Cpu *c);

/* f[n] = the float with these bits */
static void fbits(Cpu *c, int n, uint32_t bits) { c->f[n] = bits; }

/* the word at a as f[n] */
static void fload(Cpu *c, int n, uint32_t a) { c->f[n] = *W(a); }

/* f[n] into the word at a */
static void fstore(Cpu *c, int n, uint32_t a) { *W(a) = c->f[n]; }

/* the scene's timer +12 one less (left in a0): 1 when it has run out */
static int scene_timer(Cpu *c) {
    ARG(0) = *W(SC + 12) - 1;
    *W(SC + 12) = ARG(0);
    return ARG(0) == 0;
}

/* An object shown: +0 1, +4 bit 0x800 on and 0x00200000 off. */
static void obj_show(Cpu *c, uint32_t slot) {
    ARG(0) = *W(SC + slot);
    ARG(1) = *W(ARG(0) + 4) | 0x800;
    *W(ARG(0) + 4) = ARG(1);
    ARG(0) = *W(SC + slot);
    ARG(1) = 0xFFDFFFFFu;
    ARG(2) = *W(ARG(0) + 4);
    ARG(1) = ARG(2) & ARG(1);
    *W(ARG(0) + 4) = ARG(1);
}

/* The boot logo scene's step (the 0x089FD180 table by +0): 0 the logo (+96) starts moving
 * in (from -19.5 at 19.55 / 0, scale 1, 20 frames); 1 moves on by its speed, then -1638.4;
 * 2 sways by sin / cos (0x089E0CB4 / 0x089E0CBC) of its angle (+52), held at 500, then its
 * speed to come back in 30 frames; 3 the way back, then the second object (+104) shows and
 * the logo goes to the 0x08A02EDC place; 4 the logo fades out as the second fades in
 * (0.05 a frame); 5 the third (+108) drops in; 6 it bounces by the 0x08A02F6C table; 7 a
 * wait; 8 the third slides off as the fourth (+100) and the fifth (+112) come in; 9 their
 * fade by the 0x08AD9258 colour ramp (0x111111 a frame, then 0x08805C64), the fifth fading
 * out after +16, the fourth's +44 down to 0; 10 the frame counter 0x08E75912. Each step
 * ends in 0x08805ECC (and 1..3 in 0x08805CC0). A 0x30 frame keeping s0 / s1 / f20..f24. */
SFA_FUNC(08806860, logo_scene_step) {
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 28) = get_s(c, 0);
    set_s(c, 0, SC);
    uint32_t step = *B(SC);
    ARG(0) = step;
    *W(sp + 16) = c->f[20];
    ARG(1) = step < 11;
    *W(sp + 20) = c->f[22];
    *W(sp + 24) = c->f[24];
    *W(sp + 32) = get_s(c, 1);
    *W(sp + 36) = return_address(c);
    if (ARG(1) == 0) goto tail;
    set_reg(c, R_AT, *W(0x089FD180u + (step << 2)));    /* the original's jump table */
    switch (step) {
    case 0: {
        ARG(0) = step + 1;
        *B(SC) = (uint8_t)ARG(0);
        ARG(1) = 0x14;
        uint32_t a = *W(SC + 96);
        ARG(0) = a;
        *W(SC + 12) = 0x14;
        ARG(1) = *W(a + 4);
        ARG(2) = 1;
        c->f[12] = 0;
        ARG(3) = 0x200000;
        *W(a) = 1;
        ARG(2) = ARG(3) + 0x2800;
        ARG(1) |= ARG(2);
        *W(a + 4) = ARG(1);
        ARG(1) = 0xC19C0000u;
        fbits(c, 13, ARG(1));
        ARG(1) = 0x419C0000u;
        fstore(c, 13, a + 24);
        ARG(1) |= 0x6666;
        fstore(c, 12, a + 28);
        fbits(c, 12, ARG(1));
        fstore(c, 12, a + 32);
        ARG(1) = 0x3F800000u;
        fbits(c, 12, ARG(1));
        fstore(c, 12, a + 72);
        break;
    }
    case 1: {
        set_s(c, 1, *W(SC + 96));
        uint32_t a = get_s(c, 1);
        fload(c, 12, a + 12);
        fload(c, 13, a + 24);
        fload(c, 14, a + 16);
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        fload(c, 15, a + 28);
        fload(c, 16, a + 20);
        fload(c, 17, a + 32);
        FSET(c, 14, FS(c, 14) + FS(c, 15));
        fstore(c, 12, a + 12);
        FSET(c, 12, FS(c, 16) + FS(c, 17));
        fstore(c, 14, a + 16);
        fstore(c, 12, a + 20);
        if (scene_timer(c)) {
            ARG(0) = (uint32_t)*B(SC) + 1;
            ARG(1) = 0xA;
            *B(SC) = (uint8_t)ARG(0);
            ARG(0) = 0xC4CCCCCDu;
            *W(SC + 12) = 0xA;
            fbits(c, 12, ARG(0));
            fstore(c, 12, a + 64);
        }
        ARG(0) = SC; call(c, f_08805CC0, 0x08806980u);
        break;
    }
    case 2: {
        set_s(c, 1, *W(SC + 96));
        uint32_t a = get_s(c, 1);
        ARG(0) = *W(a + 52);
        fload(c, 12, a + 64);
        fbits(c, 13, ARG(0));
        FSET(c, 13, (float)(int32_t)c->f[13]);
        fload(c, 20, a + 12);
        FSET(c, 12, FS(c, 13) + FS(c, 12));
        c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
        ARG(0) = c->f[12];
        *W(a + 52) = ARG(0);
        ARG(0) += 0xFFFFC000u;
        call(c, f_089E0CB4, 0x088069B8u);
        ARG(0) = 0x41200000u;
        fbits(c, 22, ARG(0));
        FSET(c, 13, FS(c, 0) * FS(c, 22));
        ARG(0) = *W(a + 52);
        fload(c, 24, a + 20);
        ARG(0) += 0xFFFFC000u;
        FSET(c, 12, FS(c, 20) + FS(c, 13));
        fstore(c, 12, a + 12);
        call(c, f_089E0CBC, 0x088069DCu);
        FSET(c, 14, FS(c, 0) * FS(c, 22));
        ARG(0) = 0x43FA0000u;
        fbits(c, 12, ARG(0));
        FSET(c, 14, FS(c, 24) + FS(c, 14));
        fstore(c, 14, a + 20);
        c->fcc = FCMP(FS(c, 14), FS(c, 12), 12);
        if (!c->fcc) fstore(c, 12, a + 20);
        if (scene_timer(c)) {
            ARG(0) = (uint32_t)*B(SC) + 1;
            ARG(1) = 0x1E;
            *B(SC) = (uint8_t)ARG(0);
            *W(SC + 12) = 0x1E;
            ARG(0) = 0xC1F00000u;
            fload(c, 12, a + 12);
            fbits(c, 13, ARG(0));
            FSET(c, 12, FS(c, 12) / FS(c, 13));
            fload(c, 14, a + 20);
            ARG(0) = 0xC4EEEEEFu;
            FSET(c, 13, FS(c, 14) / FS(c, 13));
            fstore(c, 12, a + 24);
            c->f[12] = 0;
            fstore(c, 12, a + 28);
            fbits(c, 12, ARG(0));
            fstore(c, 12, a + 64);
            fstore(c, 13, a + 32);
        }
        ARG(0) = SC; call(c, f_08805CC0, 0x08806A64u);
        break;
    }
    case 3: {
        set_s(c, 1, *W(SC + 96));
        uint32_t a = get_s(c, 1);
        ARG(0) = *W(a + 52);
        fload(c, 12, a + 12);
        fload(c, 13, a + 24);
        fbits(c, 14, ARG(0));
        FSET(c, 14, (float)(int32_t)c->f[14]);
        fload(c, 15, a + 16);
        fload(c, 16, a + 28);
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        fload(c, 17, a + 64);
        fload(c, 18, a + 20);
        FSET(c, 15, FS(c, 15) + FS(c, 16));
        FSET(c, 14, FS(c, 14) + FS(c, 17));
        fload(c, 19, a + 32);
        fstore(c, 12, a + 12);
        FSET(c, 12, FS(c, 18) + FS(c, 19));
        fstore(c, 15, a + 16);
        c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
        fstore(c, 12, a + 20);
        ARG(0) = c->f[13];
        *W(a + 52) = ARG(0);
        if (scene_timer(c)) {
            ARG(0) = *W(a + 4) | 0x800;
            *W(a + 4) = ARG(0);
            ARG(0) = (uint32_t)*B(SC) + 1;
            ARG(1) = *W(SC + 104);
            *B(SC) = (uint8_t)ARG(0);
            ARG(0) = 1;
            *W(ARG(1)) = 1;
            c->f[12] = 0;
            obj_show(c, 104);
            ARG(0) = *W(SC + 104);
            fstore(c, 12, ARG(0) + 72);
            ARG(0) = *W(SC + 104);
            ARG(1) = 0x3F800000u;
            fstore(c, 12, ARG(0) + 76);
            fbits(c, 13, ARG(1));
            ARG(0) = *W(SC + 104);
            ARG(1) = 0x14;
            fstore(c, 12, ARG(0) + 80);
            ARG(0) = *W(SC + 104);
            fstore(c, 13, ARG(0) + 84);
            *W(SC + 12) = 0x14;
            /* the logo to its place: 0x08A02EDC (+12..+20) and 0x08A02EE8 (+48..+56) */
            ARG(1) = 0x08A00000u;
            fload(c, 13, 0x08A02EDCu);
            ARG(1) = 0x08A02EDCu;
            fload(c, 14, ARG(1) + 4);
            ARG(2) = c->f[13];
            ARG(0) = a + 0xC;
            fload(c, 15, ARG(1) + 8);
            ARG(1) = c->f[14];
            *W(ARG(0)) = ARG(2);
            ARG(2) = c->f[15];
            *W(ARG(0) + 4) = ARG(1);
            *W(ARG(0) + 8) = ARG(2);
            ARG(1) = 0x08A00000u;
            fstore(c, 12, a + 20);
            ARG(2) = 0x08A02EE8u;
            ARG(1) = *W(0x08A02EE8u);
            ARG(3) = *W(ARG(2) + 4);
            ARG(0) = a + 0x30;
            ARG(2) = *W(ARG(2) + 8);
            *W(ARG(0)) = ARG(1);
            *W(ARG(0) + 4) = ARG(3);
            *W(ARG(0) + 8) = ARG(2);
        }
        ARG(0) = SC; call(c, f_08805CC0, 0x08806BB0u);
        break;
    }
    case 4: {
        /* the logo fades out, the second object in */
        ARG(0) = *W(SC + 96);
        ARG(1) = 0x3D4CCCCDu;
        fload(c, 12, ARG(0) + 72);
        fbits(c, 13, ARG(1));
        FSET(c, 12, FS(c, 12) - FS(c, 13));
        fstore(c, 12, ARG(0) + 72);
        for (uint32_t off = 76; off <= 84; off += 4) {
            ARG(0) = *W(SC + 96);
            fload(c, 12, ARG(0) + off);
            FSET(c, 12, FS(c, 12) - FS(c, 13));
            fstore(c, 12, ARG(0) + off);
        }
        ARG(0) = *W(SC + 104);
        fload(c, 12, ARG(0) + 72);
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        fstore(c, 12, ARG(0) + 72);
        if (!scene_timer(c)) break;
        ARG(0) = *B(SC);
        ARG(1) = *W(SC + 96);
        ARG(0) += 1;
        *B(SC) = (uint8_t)ARG(0);
        *W(ARG(1)) = 0;
        ARG(0) = *W(SC + 104);
        ARG(1) = 0x3F800000u;
        fbits(c, 12, ARG(1));
        ARG(2) = 0xC1A00000u;
        fstore(c, 12, ARG(0) + 72);
        ARG(0) = *W(SC + 108);
        fbits(c, 12, ARG(2));
        ARG(1) = 1;
        *W(ARG(0)) = 1;
        ARG(0) = *W(SC + 108);
        ARG(1) = 0xA;
        fstore(c, 12, ARG(0) + 28);
        *W(SC + 12) = 0xA;
        break;
    }
    case 5:
        set_s(c, 1, *W(SC + 108));
        fload(c, 12, get_s(c, 1) + 16);
        fload(c, 13, get_s(c, 1) + 28);
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        fstore(c, 12, get_s(c, 1) + 16);
        if (!scene_timer(c)) break;
        ARG(0) = *B(SC);
        c->f[12] = 0;
        ARG(0) += 1;
        *B(SC) = (uint8_t)ARG(0);
        fstore(c, 12, get_s(c, 1) + 16);
        *W(SC + 12) = 0;
        break;
    case 6:
        /* the bounce: the 0x08A02F6C table by the timer, until a 0 */
        ARG(0) = (uint32_t)S8(*W(SC + 12) + 0x08A02F6Cu);
        ARG(1) = *W(SC + 104);
        fbits(c, 12, ARG(0));
        FSET(c, 12, (float)(int32_t)c->f[12]);
        fload(c, 13, ARG(1) + 16);
        ARG(0) = 0x40000000u;
        fbits(c, 14, ARG(0));
        FSET(c, 13, FS(c, 13) - FS(c, 12));
        FSET(c, 14, FS(c, 12) * FS(c, 14));
        c->f[20] = 0;
        fstore(c, 13, ARG(1) + 16);
        ARG(0) = *W(SC + 108);
        c->fcc = FCMP(FS(c, 12), FS(c, 20), 2);
        fload(c, 13, ARG(0) + 16);
        FSET(c, 13, FS(c, 13) + FS(c, 14));
        fstore(c, 13, ARG(0) + 16);
        ARG(0) = *W(SC + 12) + 1;
        *W(SC + 12) = ARG(0);
        if (!c->fcc) break;
        ARG(0) = *B(SC);
        ARG(1) = *W(SC + 104);
        ARG(0) += 1;
        *B(SC) = (uint8_t)ARG(0);
        fstore(c, 20, ARG(1) + 16);
        ARG(0) = *W(SC + 108);
        ARG(1) = 0xC2470000u;
        fstore(c, 20, ARG(0) + 16);
        ARG(0) = ARG(1) | 0x999A;
        ARG(1) = *W(SC + 108);
        fbits(c, 12, ARG(0));
        ARG(0) = 0xA;
        fstore(c, 12, ARG(1) + 32);
        *W(SC + 12) = 0xA;
        break;
    case 7:
        ARG(1) = *W(SC + 12) - 1;
        *W(SC + 12) = ARG(1);
        if (ARG(1) != 0) break;
        ARG(0) = step + 1;
        ARG(1) = 0xA;
        *B(SC) = (uint8_t)ARG(0);
        *W(SC + 12) = 0xA;
        break;
    case 8:
        set_s(c, 1, *W(SC + 108));
        fload(c, 12, get_s(c, 1) + 20);
        fload(c, 13, get_s(c, 1) + 32);
        ARG(0) = SC;
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        fstore(c, 12, get_s(c, 1) + 20);
        call(c, f_08805D98, 0x08806D8Cu);
        ARG(0) = SC; call(c, f_08805E70, 0x08806D94u);
        if (!scene_timer(c)) break;
        ARG(0) = *B(SC);
        ARG(1) = 0x3DCC0000u;
        ARG(0) += 1;
        *B(SC) = (uint8_t)ARG(0);
        ARG(0) = ARG(1) | 0xCCCD;
        fbits(c, 12, ARG(0));
        ARG(2) = 0x3F800000u;
        fstore(c, 12, get_s(c, 1) + 20);
        ARG(1) = *W(SC + 100);
        fbits(c, 12, ARG(2));
        ARG(0) = 1;
        *W(ARG(1)) = 1;
        ARG(1) = *W(SC + 100);
        ARG(2) = 0xBC880000u;
        fstore(c, 12, ARG(1) + 44);
        ARG(1) = ARG(2) | 0x8889;
        ARG(2) = *W(SC + 100);
        fbits(c, 13, ARG(1));
        fstore(c, 13, ARG(2) + 32);
        ARG(1) = *W(SC + 100);
        c->f[13] = 0;
        ARG(2) = *W(ARG(1) + 4) | 0x800;
        *W(ARG(1) + 4) = ARG(2);
        ARG(1) = *W(SC + 100);
        ARG(2) = 0x42240000u;
        fstore(c, 13, ARG(1) + 72);
        ARG(1) = *W(SC + 100);
        fbits(c, 13, ARG(2));
        fstore(c, 13, ARG(1) + 20);
        ARG(1) = *W(SC + 112);
        *W(ARG(1)) = ARG(0);
        obj_show(c, 112);
        ARG(0) = *W(SC + 112);
        ARG(1) = 0x28;
        fstore(c, 12, ARG(0) + 72);
        ARG(0) = *W(SC + 108);
        *W(SC + 16) = 0x28;
        *W(ARG(0)) = 0;
        break;
    case 9:
        ARG(0) = SC; call(c, f_08805E70, 0x08806E70u);
        ARG(2) = 0x08AE0000u;
        c->f[20] = 0;
        ARG(1) = *W(0x08AD9258u);
        ARG(3) = 0x3F800000u;
        ARG(0) = 0xFFFFFFFFu;
        fbits(c, 22, ARG(3));
        if (ARG(1) != ARG(0)) {
            /* the colour ramp: three words up by 0x111111 a frame until the first is white */
            ARG(3) = 0x111111;
            set_reg(c, R_T0, 0x08AD9258u);
            ARG(1) += ARG(3);
            set_reg(c, R_T1, *W(get_reg(c, R_T0) + 4));
            *W(0x08AD9258u) = ARG(1);
            ARG(2) = *W(get_reg(c, R_T0) + 8);
            set_reg(c, R_T1, get_reg(c, R_T1) + (ARG(3)));
            *W(get_reg(c, R_T0) + 4) = get_reg(c, R_T1);
            ARG(2) += ARG(3);
            *W(get_reg(c, R_T0) + 8) = ARG(2);
            if (ARG(1) == ARG(0)) {
                ARG(0) = *W(SC + 108);
                ARG(1) = 1;
                *W(ARG(0)) = 1;
                ARG(0) = *W(SC + 108);
                ARG(1) = 6;
                call(c, f_08805C64, 0x08806ED4u);
                ARG(0) = *W(SC + 104);
                *W(ARG(0)) = 0;
            }
        }
        /* the fourth object's +72 up to 1 */
        ARG(0) = *W(SC + 100);
        fload(c, 12, ARG(0) + 72);
        c->fcc = FCMP(FS(c, 12), FS(c, 22), 2);
        ARG(1) = 0x3D800000u;
        if (!c->fcc) {
            fbits(c, 13, ARG(1));
            FSET(c, 12, FS(c, 12) + FS(c, 13));
            c->fcc = FCMP(FS(c, 12), FS(c, 22), 12);
            fstore(c, 12, ARG(0) + 72);
            if (!c->fcc) {
                ARG(0) = *W(SC + 100);
                fstore(c, 22, ARG(0) + 72);
            }
        }
        /* the fifth's +72 down to 0 after +16 frames */
        {
            uint32_t t = *W(SC + 16);
            ARG(0) = t - 1;
            if (t != 0) *W(SC + 16) = ARG(0);
            else {
                ARG(0) = *W(SC + 112);
                fload(c, 12, ARG(0) + 72);
                c->fcc = FCMP(FS(c, 12), FS(c, 20), 14);
                ARG(1) = 0x3D800000u;
                if (!c->fcc) {
                    fbits(c, 13, ARG(1));
                    FSET(c, 12, FS(c, 12) - FS(c, 13));
                    c->fcc = FCMP(FS(c, 12), FS(c, 20), 14);
                    fstore(c, 12, ARG(0) + 72);
                    if (c->fcc) {
                        ARG(0) = *W(SC + 112);
                        fstore(c, 20, ARG(0) + 72);
                    }
                }
            }
        }
        /* the fourth's +44 by its +32, the step on at 0 */
        set_s(c, 1, *W(SC + 100));
        fload(c, 12, get_s(c, 1) + 44);
        fload(c, 13, get_s(c, 1) + 32);
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        c->fcc = FCMP(FS(c, 12), FS(c, 20), 14);
        fstore(c, 12, get_s(c, 1) + 44);
        if (!c->fcc) break;
        ARG(0) = (uint32_t)*B(SC) + 1;
        *B(SC) = (uint8_t)ARG(0);
        *W(get_s(c, 1)) = 0;
        break;
    default: /* 10 */
        ARG(0) = 0x08E75910u;
        ARG(1) = (uint32_t)*H(ARG(0) + 2) + 1;
        *H(ARG(0) + 2) = (uint16_t)ARG(1);
        break;
    }
tail:
    call(c, f_08805ECC, 0x08806FB0u);
    c->f[20] = *W(sp + 16);
    c->f[22] = *W(sp + 20);
    c->f[24] = *W(sp + 24);
    set_s(c, 0, *W(sp + 28));
    set_s(c, 1, *W(sp + 32));
    set_return_address(c, *W(sp + 36));
    frame_free(c, 0x30);
}


#define LK(off) (0x08AE0000u - (off))

void f_08805C64(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_089E04EC(Cpu *c);
void f_089E0B64(Cpu *c);
void f_089E0C54(Cpu *c);
void f_089E0C5C(Cpu *c);
void f_089E0C64(Cpu *c);
void f_089E0C6C(Cpu *c);
void f_089E0C74(Cpu *c);
void f_089E0C7C(Cpu *c);
void f_089E0C84(Cpu *c);
void f_089E0C8C(Cpu *c);
void f_089E0C94(Cpu *c);
void f_089E0C9C(Cpu *c);
void f_089E0CA4(Cpu *c);
void f_089E0CAC(Cpu *c);
void f_089E0D54(Cpu *c);
void f_089E4054(Cpu *c);

/* the half of a 16-bit screen size, rounded toward zero, as the original works it */
static uint32_t half_of(Cpu *c, uint32_t v) {
    ARG(0) = v;
    ARG(1) = (uint32_t)((int32_t)ARG(0) >> 1) >> 31;
    ARG(0) += ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
    return ARG(0);
}

/* (f12) the int bits in f[12] made a float and stored at a */
static void store_float_of(Cpu *c, uint32_t v, uint32_t a) {
    c->f[12] = v;
    FSET(c, 12, (float)(int32_t)c->f[12]);
    *W(a) = c->f[12];
}

/* One scene object's set-up (r[slot] + 96 the object): 0x08805C64 (its kind), +0 0, +4 the
 * flags (s5), its place (+12..+20) from r[pos] and its turn (+48..+56) from r[src], scales
 * +72..+84 f20, +96 / +100 f22. */
static void obj_setup(Cpu *c, int slot, int pos, int src, uint32_t kind, uint32_t back) {
    ARG(0) = *W(c->r[slot] + 96); ARG(1) = kind;
    c->r[31] = back; f_08805C64(c);
    ARG(0) = *W(c->r[slot] + 96);
    *W(ARG(0)) = 0;
    ARG(0) = *W(c->r[slot] + 96);
    *W(ARG(0) + 4) = c->r[21];
    ARG(0) = *W(c->r[slot] + 96);
    c->f[12] = *W(c->r[pos]);
    c->f[13] = *W(c->r[pos] + 4);
    ARG(0) += 0xC;
    ARG(1) = c->f[12];
    c->f[14] = *W(c->r[pos] + 8);
    ARG(2) = c->f[13];
    *W(ARG(0)) = ARG(1);
    ARG(1) = c->f[14];
    *W(ARG(0) + 4) = ARG(2);
    *W(ARG(0) + 8) = ARG(1);
    ARG(0) = *W(c->r[slot] + 96);
    ARG(1) = *W(c->r[src]);
    ARG(2) = *W(c->r[src] + 4);
    ARG(0) += 0x30;
    ARG(3) = *W(c->r[src] + 8);
    *W(ARG(0)) = ARG(1);
    *W(ARG(0) + 4) = ARG(2);
    *W(ARG(0) + 8) = ARG(3);
    ARG(0) = *W(c->r[slot] + 96);
    ARG(1) = *W(c->r[slot] + 96);
    *W(ARG(0) + 84) = c->f[20];
    ARG(0) = *W(c->r[slot] + 96);
    *W(ARG(1) + 80) = c->f[20];
    ARG(1) = *W(c->r[slot] + 96);
    *W(ARG(0) + 76) = c->f[20];
    *W(ARG(1) + 72) = c->f[20];
    ARG(0) = *W(c->r[slot] + 96);
    ARG(1) = *W(c->r[slot] + 96);
    *W(ARG(0) + 100) = c->f[22];
}

/* A model (0x089E0C9C, with sp + 36 / sp + 40 for its out values) from the loaded file at
 * LK(file), its handle stored at a. */
static void model_of(Cpu *c, uint32_t file_reg_val, uint32_t file_off, uint32_t back, uint32_t a) {
    ARG(0) = *W(file_reg_val - file_off);
    ARG(1) = c->r[20]; ARG(2) = c->r[19];
    c->r[31] = back; f_089E0C9C(c);
    *W(a) = RESULT;
}

/* The boot logo scene's set-up: its two work areas (0x089E04EC: 0x3200 and 0x137800 bytes,
 * kept at 0x08AD9048 / 0x08AD904C), the clear colour and the 0x08AD9258 ramp black, the
 * display (0x089E0B64, 0x089E0C54 for a 240-line screen, 0x089E0C5C..0x089E0C7C, the camera
 * at 600 with the screen's size and centre, 0x089E0C84 / 0x089E0C8C), the scene's seven
 * files (0x089E0C94 from 0x089FD108..0x089FD168, 0x089E4054 around them) and their models
 * into the 0x08AD9220 / 0x08AD923C tables (0x089E0C9C, 0x089E0D54), the scene block
 * 0x08E75FA8 and its objects 0x08E75C68 cleared, the eight objects' places / turns
 * (0x08A02EF4 / 0x08A02F30) and kinds (0..5, then 3), +33 1, the frame counter 1 and the music
 * 0x133 (0x0887C6E4). A 0x80 frame keeping s0..s7, fp, ra and f20..f24. */
SFA_FUNC(08806204, logo_scene_start) {
    gaddr sp = frame_alloc(c, 0x80);
    *W(sp + 64) = c->f[20];
    *W(sp + 68) = c->f[22];
    *W(sp + 72) = c->f[24];
    *W(sp + 76) = get_s(c, 0);
    *W(sp + 80) = get_s(c, 1);
    *W(sp + 84) = get_s(c, 2);
    *W(sp + 88) = get_s(c, 3);
    *W(sp + 92) = get_s(c, 4);
    *W(sp + 96) = get_s(c, 5);
    *W(sp + 100) = get_s(c, 6);
    *W(sp + 104) = get_s(c, 7);
    *W(sp + 108) = get_reg(c, R_S8);
    *W(sp + 112) = return_address(c);
    ARG(0) = 0x3200; call(c, f_089E04EC, 0x08806244u);
    set_s(c, 0, 0x08AE0000u);
    *W(LK(28600)) = RESULT;
    ARG(0) = 0x137800; call(c, f_089E04EC, 0x08806258u);
    set_s(c, 1, 0x08AE0000u);
    *W(LK(28596)) = RESULT;
    /* the colour ramp black */
    ARG(0) = 0xFF000000u;
    ARG(1) = 0x08AE0000u;
    ARG(2) = LK(28072);
    *W(ARG(2) + 12) = ARG(0);
    *W(ARG(2) + 8) = ARG(0);
    *W(ARG(2) + 4) = ARG(0);
    *W(LK(28072)) = ARG(0);
    ARG(1) = ARG(0); ARG(2) = ARG(0);
    call(c, f_089E0B64, 0x0880628Cu);
    set_s(c, 2, 0x08E70000u);
    ARG(0) = (uint32_t)S16(0x08E759FCu);
    ARG(1) = 0xF0;
    ARG(2) = 0x3F800000u;
    c->f[20] = ARG(2);                          /* 1.0 */
    set_s(c, 3, 0x08E75FA8u);
    set_s(c, 4, 0x08E75C68u);
    set_s(c, 5, 0x00202000u);
    set_s(c, 6, 0x08A02EF4u);
    set_s(c, 7, 0x08A02F30u);
    c->f[22] = 0;
    if (ARG(0) == ARG(1)) {
        /* a 240-line screen */
        ARG(0) = 0x3EE66666u;
        c->f[12] = c->f[20];
        c->f[13] = ARG(0);
        call(c, f_089E0C54, 0x088062E4u);
    }
    *W(sp + 60) = get_s(c, 3);
    *W(sp + 56) = get_s(c, 4);
    *W(sp + 52) = get_s(c, 5);
    *W(sp + 48) = get_s(c, 6);
    *W(sp + 44) = get_s(c, 7);
    ARG(0) = *W(get_s(c, 0) - 28600); ARG(1) = 0xC8; ARG(2) = 1;
    call(c, f_089E0C5C, 0x08806308u);
    ARG(0) = *W(get_s(c, 1) - 28596); ARG(1) = 0x4E20;
    call(c, f_089E0C64, 0x08806314u);
    ARG(0) = LK(28472); ARG(1) = 0x10;
    call(c, f_089E0C6C, 0x08806324u);
    set_s(c, 0, LK(28592));
    ARG(0) = get_s(c, 0); call(c, f_089E0C74, 0x08806334u);
    ARG(0) = 0x44160000u;
    c->f[24] = ARG(0);                           /* 600.0 */
    *W(get_s(c, 0) + 72) = c->f[24];
    ARG(0) = get_s(c, 0); call(c, f_089E0C7C, 0x08806348u);
    /* the view: 500, the screen's size and its centre, as floats at sp + 16.. */
    ARG(0) = 0x43FA0000u;
    c->f[12] = ARG(0);
    *W(sp + 16) = c->f[12];
    ARG(0) = 0x08E70000u;
    ARG(1) = (uint32_t)S16(0x08E759FAu);
    store_float_of(c, ARG(1), sp + 20);
    ARG(1) = (uint32_t)S16(0x08E759FCu);
    store_float_of(c, ARG(1), sp + 24);
    store_float_of(c, half_of(c, (uint32_t)S16(0x08E759FAu)), sp + 28);
    store_float_of(c, half_of(c, (uint32_t)S16(0x08E759FCu)), sp + 32);
    ARG(0) = sp + 0x10; call(c, f_089E0C84, 0x088063C0u);
    c->f[12] = c->f[24]; call(c, f_089E0C8C, 0x088063C8u);
    ARG(0) = 0x089FD100u; call(c, f_089E4054, 0x088063D4u);
    /* the seven files */
    {
        static const struct { uint32_t name, back, slot; int reg; } F[7] = {
            { 0x089FD108u, 0x088063E0u, 28056, 16 }, { 0x089FD118u, 0x088063F4u, 28052, 17 },
            { 0x089FD128u, 0x08806408u, 28048, 18 }, { 0x089FD138u, 0x0880641Cu, 28044, 30 },
            { 0x089FD148u, 0x08806430u, 28040, 23 }, { 0x089FD158u, 0x08806444u, 28036, 22 },
            { 0x089FD168u, 0x08806458u, 28032, 21 },
        };
        for (int i = 0; i < 7; i++) {
            ARG(0) = F[i].name; call(c, f_089E0C94, F[i].back);
            set_reg(c, F[i].reg, 0x08AE0000u);
            *W(LK(F[i].slot)) = RESULT;
        }
    }
    /* the models: the first file's two, then one or two of each of the others */
    *W(sp + 36) = 0;
    set_s(c, 4, sp + 0x24);
    set_s(c, 3, sp + 0x28);
    model_of(c, get_s(c, 0), 28056, 0x0880647Cu, LK(28100));
    set_s(c, 5, 0x08AE0000u);
    model_of(c, get_s(c, 0), 28056, 0x08806494u, LK(28128));
    set_s(c, 0, 0x08AE0000u);
    *W(sp + 36) = 0;
    ARG(0) = *W(get_s(c, 1) - 28052); ARG(1) = get_s(c, 4); ARG(2) = get_s(c, 3);
    call(c, f_089E0C9C, 0x088064B0u);
    set_s(c, 5, LK(28100));
    *W(get_s(c, 5) + 4) = RESULT;
    *W(get_s(c, 5) + 8) = RESULT;
    ARG(0) = *W(get_s(c, 1) - 28052); ARG(1) = get_s(c, 4); ARG(2) = get_s(c, 3);
    call(c, f_089E0C9C, 0x088064CCu);
    set_s(c, 0, LK(28128));
    *W(get_s(c, 0) + 4) = RESULT;
    *W(sp + 36) = 0;
    model_of(c, get_s(c, 2), 28048, 0x088064E8u, get_s(c, 0) + 8);
    *W(sp + 36) = 0;
    ARG(0) = *W(get_reg(c, R_S8) - 28044); ARG(1) = get_s(c, 4); ARG(2) = get_s(c, 3);
    call(c, f_089E0C9C, 0x08806500u);
    *W(get_s(c, 5) + 12) = RESULT;
    *W(get_s(c, 5) + 16) = RESULT;
    model_of(c, get_reg(c, R_S8), 28044, 0x08806518u, get_s(c, 0) + 12);
    *W(sp + 36) = 0;
    model_of(c, get_s(c, 7), 28040, 0x08806530u, get_s(c, 0) + 16);
    *W(sp + 36) = 0;
    model_of(c, get_s(c, 6), 28036, 0x08806548u, get_s(c, 5) + 20);
    model_of(c, get_s(c, 6), 28036, 0x0880655Cu, get_s(c, 0) + 20);
    *W(sp + 36) = 0;
    set_s(c, 1, 0x08AE0000u);
    model_of(c, get_s(c, 1), 28032, 0x08806578u, get_s(c, 5) + 24);
    model_of(c, get_s(c, 1), 28032, 0x0880658Cu, get_s(c, 0) + 24);
    ARG(0) = *W(LK(28100)); call(c, f_089E0D54, 0x0880659Cu);
    ARG(0) = *W(get_s(c, 5) + 4); call(c, f_089E0D54, 0x088065A4u);
    ARG(0) = *W(get_s(c, 5) + 12); call(c, f_089E0D54, 0x088065ACu);
    ARG(0) = *W(get_s(c, 5) + 24); call(c, f_089E0D54, 0x088065B4u);
    ARG(0) = 0x089FD178u; call(c, f_089E4054, 0x088065C0u);
    ARG(0) = 0x800; call(c, f_089E0CA4, 0x088065C8u);
    ARG(1) = 0x01202000u;
    ARG(0) = 0xFFFFFFFFu; call(c, f_089E0CAC, 0x088065D8u);
    /* the scene block and its objects cleared (ra the pointer, as the original has it) */
    set_s(c, 3, *W(sp + 60));
    set_return_address(c, get_s(c, 3));
    set_s(c, 0, 0);
    set_s(c, 7, *W(sp + 44));
    set_s(c, 6, *W(sp + 48));
    set_s(c, 5, *W(sp + 52));
    set_s(c, 4, *W(sp + 56));
    do {
        *B(return_address(c)) = 0;
        set_s(c, 0, get_s(c, 0) + 1);
        ARG(0) = get_s(c, 0) < 0x80;
        set_return_address(c, return_address(c) + 1);
    } while (ARG(0) != 0);
    ARG(0) = get_s(c, 4);
    ARG(1) = 0;
    do {
        *B(ARG(0)) = 0;
        ARG(1)++;
        ARG(2) = ARG(1) < 0x340;
        ARG(0)++;
    } while (ARG(2) != 0);
    /* the eight object pointers, 0x68 apart */
    ARG(0) = 0;
    set_s(c, 4, 0 + get_s(c, 4));
    ARG(1) = 0;
    ARG(0) = get_s(c, 3);
    do {
        *W(ARG(0) + 96) = get_s(c, 4);
        ARG(1)++;
        set_s(c, 4, get_s(c, 4) + (0x68));
        ARG(2) = (int32_t)ARG(1) < 8;
        ARG(0) += 4;
    } while (ARG(2) != 0);
    /* the scene's place from 0x08A02ED0 */
    c->f[12] = *W(0x08A02ED0u);
    ARG(0) = 0x08A02ED0u;
    c->f[13] = *W(ARG(0) + 4);
    ARG(1) = c->f[12];
    c->f[14] = *W(ARG(0) + 8);
    ARG(0) = c->f[13];
    *W(get_s(c, 3) + 36) = ARG(1);
    set_s(c, 0, 0);
    ARG(1) = c->f[14];
    *W(get_s(c, 3) + 40) = ARG(0);
    set_s(c, 1, get_s(c, 0) + get_s(c, 6));
    *W(get_s(c, 3) + 44) = ARG(1);
    set_s(c, 4, 0);
    set_s(c, 2, get_s(c, 3));
    set_s(c, 0, get_s(c, 0) + (get_s(c, 7)));
    /* objects 0..5, of kinds 0..5 */
    do {
        obj_setup(c, 18, 17, 16, get_s(c, 4), 0x08806698u);
        set_s(c, 4, get_s(c, 4) + 1);
        *W(ARG(1) + 96) = c->f[22];
        set_s(c, 2, get_s(c, 2) + (4));
        set_s(c, 1, get_s(c, 1) + (0xC));
        ARG(0) = (int32_t)get_s(c, 4) < 6;
        set_s(c, 0, get_s(c, 0) + (0xC));
    } while (ARG(0) != 0);
    /* objects 6 and 7, of kind 3 */
    set_s(c, 2, 0x48);
    set_s(c, 6, get_s(c, 2) + get_s(c, 6));
    set_s(c, 0, 6);
    set_s(c, 1, get_s(c, 3) + 0x18);
    set_s(c, 2, get_s(c, 2) + get_s(c, 7));
    do {
        obj_setup(c, 17, 22, 18, 3, 0x0880675Cu);
        set_s(c, 0, get_s(c, 0) + 1);
        *W(ARG(1) + 96) = c->f[22];
        set_s(c, 1, get_s(c, 1) + (4));
        set_s(c, 6, get_s(c, 6) + (0xC));
        ARG(0) = (int32_t)get_s(c, 0) < 8;
        set_s(c, 2, get_s(c, 2) + (0xC));
    } while (ARG(0) != 0);
    ARG(0) = 1;
    *B(get_s(c, 3) + 33) = 1;
    ARG(1) = 0x08E70000u;
    *W(get_s(c, 3) + 28) = c->f[22];
    ARG(1) = 0x08E75910u;
    *H(ARG(1) + 2) = 1;
    ARG(0) = 0x133; call(c, f_0887C6E4, 0x08806824u);
    c->f[20] = *W(sp + 64);
    c->f[22] = *W(sp + 68);
    c->f[24] = *W(sp + 72);
    set_s(c, 0, *W(sp + 76));
    set_s(c, 1, *W(sp + 80));
    set_s(c, 2, *W(sp + 84));
    set_s(c, 3, *W(sp + 88));
    set_s(c, 4, *W(sp + 92));
    set_s(c, 5, *W(sp + 96));
    set_s(c, 6, *W(sp + 100));
    set_s(c, 7, *W(sp + 104));
    set_reg(c, R_S8, *W(sp + 108));
    set_return_address(c, *W(sp + 112));
    frame_free(c, 0x80);
}


void f_088054F0(Cpu *c);
void f_08805564(Cpu *c);
void f_0880A39C(Cpu *c);
void f_08820C94(Cpu *c);
void f_088235C0(Cpu *c);
void f_08837AFC(Cpu *c);
void f_08838688(Cpu *c);
void f_088859C8(Cpu *c);

/* What both of the link play's loops clear before they begin. */
static void loop_begin(Cpu *c, uint32_t s0, uint32_t s1, uint32_t ra, uint32_t back) {
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 20) = s1;
    c->r[17] = GAME;
    *B(GAME + 89) = 0;
    *B(GAME + 138) = 0;
    *W(sp + 16) = s0;
    *B(GAME + 135) = 0;
    *W(sp + 24) = ra;
    c->r[16] = BATTLE;
    c->r[31] = back; f_0880A39C(c);
}

/* One of the link play's main loops (it never returns): after the set-up, each frame the game's
   count (+32) goes up and the frame's routines run with the course's object, again in the same
   frame for as long as the battle's +23 is set; then the frame ends. A 0x20 frame. */
SFA_FUNC(08837A44, link_loop_a) {
    loop_begin(c, c->r[16], c->r[17], c->r[31], 0x08837A74u);
    f_08838688(c);
    *B(GAME + 82) = 0; *B(GAME + 81) = 0; *B(GAME + 93) = 0; *B(GAME + 92) = 0;
    ARG(0) = 3; f_08805564(c);
    ARG(0) = 0xFFFFFFFFu;
    *B(GAME + 54) = 0xFF;
    ARG(0) = 1; f_088054F0(c);
    for (;;) {
        *B(GAME + 36) = 0xFF;
        do {
            *B(GAME + 32) = (uint8_t)(*B(GAME + 32) + 1);
            ARG(0) = GAME; ARG(1) = BATTLE; f_088235C0(c);
            f_08820C94(c);
            f_088859C8(c);
            ARG(0) = GAME; ARG(1) = BATTLE; f_08837AFC(c);
        } while (S8(BATTLE + 23) != 0);
        ARG(0) = 1; f_088054F0(c);
    }
}



/* (object): while +0 is 1 and +260 is set, +311 counts down; at 0 it reloads from +312 and +260 counts
   down, stopping at 1. */
SFA_FUNC(08837950, count_311_then_260) {
    gaddr o = ARG(0);
    if (*B(o) != 1) return;
    int32_t a = S8(o + 260);
    if (a == 0) return;
    int32_t b = S8(o + 311);
    if (b != 0) {
        *B(o + 311) = (uint8_t)(b - 1);
        if ((int8_t)(b - 1) != 0) return;
        *B(o + 311) = (uint8_t)S8(o + 312);
    }
    *B(o + 260) = (uint8_t)(a - 1);
    if ((int8_t)(a - 1) == 0) *B(o + 260) = 1;
}



/* (object): +280 counts down while it is set: 1 then. When the owner's (+88) +539 is set instead,
   the object goes to routine 3 (+4 = 3, +5 - +7 = 0). 0 otherwise. */
SFA_FUNC(088378F8, count_280_or_routine_3) {
    gaddr o = ARG(0);
    int8_t n = S8(o + 280);
    RETURN(0);
    if (n == 0) return;
    gaddr w = *W(o + 88);
    if (w != 0 && S8(w + 539) != 0) {
        *B(o + 4) = 3; *B(o + 7) = 0; *B(o + 6) = 0; *B(o + 5) = 0;
        return;
    }
    *B(o + 280) = (uint8_t)(n - 1);
    RETURN(1);
}

