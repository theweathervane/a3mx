/* The ending (the task 0x089DE0E8 starts after Arcade's last fight, fight.c): its steps and the layers
 * its scenes are drawn from.
 *
 *   0x089DE2C0  the ending's step, once a frame: the frame count (+6), the scene script (0x089DF82C) and
 *               what it asked for (0x089DF624), the layers' places (0x089DE444), the timed sounds and
 *               the fade-out (0x089DE7C0), the timed lines (0x089DE8A4), the object lists, the camera
 *               layers (0x089DE52C), the screen and the layers drawn (0x0881A2C8); a button press moves
 *               the task on (with a sound unless +53)
 *   0x089DE390  a step that only draws, until GAME + 93 is cleared (0x0880AA74 first)
 *   0x089DE444  the three layers' places and scrolls set from the ending's records at +0xAA, +0xBC and
 *               +0xCE (when their +0 is set) into the camera layers 0x0951F950 + 0, 0x98, 0x130
 *   0x089DE4B4  one of them (0x089DE444)
 *   0x089DE7C0  three things once the frame count passes them: an object of kind 0 made (+50, a
 *               fade-out over the screen, 0x180 x 0x30), 0x0887C708 (+54) and the sound 0xB4 (+56)
 *   0x0881A2C8  the layers drawn: the fight's three layer records (0x092E8800, 0x092E88A0, 0x092E8940),
 *               each turned on (+7) the first frame and drawn while its camera layer (0x0951F950 +0,
 *               +0x98, +0x130) is set, by the ending's kind (0x09358BE0 + 308): 0 a stage's (a picture,
 *               the rippling sky and a 16-pixel layer, a 32-pixel layer), 1 (two 16-pixel layers, a
 *               32-pixel layer), 2 the 24-tile-wide map of the endings' scenes (0x0881B7C8, layer 2
 *               only); maps from 0x08A07918 (12 bytes by kind: layer 1's, layer 0's, layer 2's)
 *
 * The ending object (a2 of 0x089DE2C0; offsets used here): +0 a kind, +6 the frame count, +49 / +52 / +53
 * done flags and +50 / +54 / +56 their frames, +0xAA / +0xBC / +0xCE the layer place records (18 bytes:
 * +0 set, +1 with scrolls, +2 x, +4 y, +6, +8, +10 - +16 the scroll parts).
 *
 * WIDE NATIVE: extensions/widescreen.c is told each frame an ending draws (widescreen_ending_frame,
 * wrapping 0x089DE2C0 and 0x089DE390), which the drawers ask (widescreen_in_ending).
 */
#include "../decomp.h"

#include "../guest_mem.h"

#define GAME          0x08E75910u
#define BATTLE        0x092E1228u
#define CAMERA_LAYERS 0x0951F950u   /* three records of 0x98: +0 set (the layer is drawn) */
#define ENDING_KIND   (0x09358BE0u + 308)   /* u32: 0, 1 or 2 */
#define LAYER_MAPS    0x08A07918u   /* 12 bytes by kind: layer 1's map, layer 0's, layer 2's */
#define LAYER_0       0x092E8800u
#define LAYER_1       0x092E88A0u
#define LAYER_2       0x092E8940u
#define SCROLL        0x092E5F78u

void f_089DF82C(Cpu *c);   /* the scene script's step (small_steps.c) */
void f_089DF624(Cpu *c);   /* what the script asked for (still translated) */
void f_089DE8A4(Cpu *c);   /* timed lines (batch_mid8.c) */
void f_08837690(Cpu *c); void f_088379B8(Cpu *c); void f_0883771C(Cpu *c);   /* object lists (lists.c) */
void f_08886E18(Cpu *c); void f_08887AFC(Cpu *c); void f_0880B6CC(Cpu *c);
void f_089DE52C(Cpu *c);   /* camera layers (batch_mid11.c) */
void f_089E04B0(Cpu *c);   /* a button pressed */
void f_08809BE4(Cpu *c);   /* a sound */
void f_08822F8C(Cpu *c);   /* an object made */
void f_0887C708(Cpu *c);
void f_0880AA74(Cpu *c);
void f_088054F0(Cpu *c);   /* task.c: wait for frames */
void f_089E0CF4(Cpu *c);   /* a texture list made the one in use */
void f_0881C0C8(Cpu *c);   /* the rippling sky (background.c) */
void f_0881A8E0(Cpu *c);   /* a 16-pixel layer (background.c) */
void f_08819300(Cpu *c);   /* a 16-pixel layer, 64 rows (background.c) */
void f_08819498(Cpu *c);   /* a picture layer (background.c) */
void f_0881AB28(Cpu *c);   /* a 32-pixel layer (tiles.c) */
void f_0881B7C8(Cpu *c);   /* the endings' 24-tile-wide map (tiles.c) */
void f_089DE444(Cpu *c);
void f_089DE4B4(Cpu *c);
void f_089DE7C0(Cpu *c);
void f_0881A2C8(Cpu *c);

/* ---- 0x089DE2C0: the ending's step (a0 the task, a2 the ending object) ---- */
static void step(Cpu *c, gaddr task, gaddr o) {
    *H(o + 6) = (uint16_t)(S16(o + 6) + 1);
    CALL1(f_089DF82C, o);
    CALL1(f_089DF624, o);
    CALL1(f_089DE444, o);
    CALL1(f_089DE7C0, o);
    CALL1(f_089DE8A4, o);
    f_08837690(c);
    f_088379B8(c);
    f_0883771C(c);
    f_08886E18(c);
    f_08887AFC(c);
    CALL1(f_089DE52C, o);
    f_0880B6CC(c);
    f_0881A2C8(c);
    if (CALL1(f_089E04B0, task) == 0) return;
    if (S8(o + 53) == 0) CALL1(f_08809BE4, 0x3C);
    *H(task + 2) = (uint16_t)(*H(task + 2) + 1);
}
SFA_FUNC_WRAPPED(089DE2C0, ending_step, widescreen_ending_frame) {
    gaddr task = ARG(0), o = ARG(2), s16 = c->r[16], s17 = c->r[17];
    c->r[29] -= 0x20;
    c->r[16] = o; c->r[17] = task;
    step(c, task, o);
    c->r[29] += 0x20;
    c->r[16] = s16; c->r[17] = s17;
}

/* ---- 0x089DE390: draws until GAME + 93 is cleared ----
   Its loop runs many frames in one call (the fade out after a button press), so WIDE NATIVE is told of
   each of them (widescreen_ending_more), not only of the call. */
void widescreen_ending_more(void);   /* extensions/widescreen.c */
SFA_FUNC_WRAPPED(089DE390, ending_draw_wait, widescreen_ending_frame) {
    gaddr task = ARG(0), s16 = c->r[16];
    c->r[29] -= 0x20;
    *H(task + 2) = (uint16_t)(*H(task + 2) + 1);
    c->r[16] = GAME;
    *B(GAME + 93) = 0;
    f_0880AA74(c);
    do {
        widescreen_ending_more();
        f_08837690(c);
        f_0880B6CC(c);
        f_0881A2C8(c);
        CALL1(f_088054F0, 1);
    } while (S8(GAME + 93) != 0);
    c->r[29] += 0x20;
    c->r[16] = s16;
}

/* ---- 0x089DE444 / 0x089DE4B4: the layers' places ---- */
static void layer_place(gaddr rec, gaddr l) {
    *H(l + 10) = *H(rec + 2);
    if (S8(rec + 1) == 0) {
        *H(l + 12) = 0;
        *H(l + 14) = *H(rec + 4);
        *H(l + 8) = 0;
        return;
    }
    *H(l + 14) = *H(rec + 4);
    *H(l + 8) = *H(rec + 6);
    *H(l + 12) = *H(rec + 8);
    *W(l + 16) = (uint32_t)S16(rec + 10) << 16;
    *W(l + 20) = (uint32_t)S16(rec + 12) << 16;
    *W(l + 16) = ((uint32_t)S16(rec + 10) << 16) | (uint32_t)(int32_t)S16(rec + 14);
    *W(l + 20) = ((uint32_t)S16(rec + 12) << 16) | (uint32_t)(int32_t)S16(rec + 16);
}
SFA_FUNC(089DE4B4, ending_layer_place) { layer_place(ARG(0), ARG(1)); }

SFA_FUNC(089DE444, ending_layers_place) {
    gaddr o = ARG(0), s16 = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = o;
    static const uint32_t rec[3] = { 0xAA, 0xBC, 0xCE }, layer[3] = { 0, 0x98, 0x130 };
    for (int i = 0; i < 3; i++) {
        c->r[4] = o + rec[i];
        c->r[5] = (uint32_t)(int32_t)S8(o + rec[i]);
        if (c->r[5] == 0) { c->r[5] = 0x09520000u; continue; }
        c->r[5] = CAMERA_LAYERS + layer[i];
        f_089DE4B4(c);
    }
    c->r[29] += 0x20;
    c->r[16] = s16;
}

/* ---- 0x089DE7C0: the timed fade-out object, 0x0887C708 and a sound ---- */
SFA_FUNC(089DE7C0, ending_timed) {
    gaddr o = ARG(0), s16 = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = o;
    if (S8(o + 49) == 0 && S16(o + 50) < S16(o + 6)) {
        gaddr ob = CALL2(f_08822F8C, 0, 0);
        *H(ob + 26) = 0x180;
        *H(ob + 30) = 0x30;
        *W(ob + 20) = 0xA000;   /* the same for every kind (the original tests for 2 and 0x11 both ways) */
        *B(o + 49) = 0xFF;
    }
    if (S8(o + 52) == 0 && S16(o + 54) < S16(o + 6)) {
        f_0887C708(c);
        *B(o + 52) = 0xFF;
    }
    if (S8(o + 53) == 0 && S16(o + 56) < S16(o + 6)) {
        CALL1(f_08809BE4, 0xB4);
        *B(o + 53) = 0xFF;
    }
    c->r[29] += 0x20;
    c->r[16] = s16;
}

/* ---- 0x0881A2C8: the ending's layers drawn ----
   WIDE NATIVE, an ending's frame (extensions/widescreen.c): with the scaled endings off its layers are
   cut at the 4:3 picture's sides (tiles.c, tiles_ending_mode 1). With them on (scaled_endings.c) the
   scene is drawn 1.25 times larger (mode 2, its pictures too) when a layer stands still on one of its
   map's 4:3 pictures (the ones beside it are other scenes'), or when no layer has art of its own past
   both 4:3 sides (a tile in at least half the columns past each, counted first: tiles_counting); a scene
   that scrolls across art wider than the screen is drawn as it is, wider. */
extern int tiles_ending_mode, tiles_counting;   /* tiles.c */
extern int tiles_ending_shift;
int scaled_endings_stage_view(uint32_t map, int *shift);   /* extensions/scaled_endings_stages.c */
extern int32_t tiles_count_in, tiles_count_in_art, tiles_count_out[2], tiles_count_out_art[2];
int widescreen_in_ending(void);                 /* extensions/widescreen.c */
int scaled_endings_on(void);                    /* extensions/scaled_endings.c */
void scaled_endings_scene(int scaled);
void scaled_endings_bare(int bare);
extern int rt_widescreen;
void inner_f_0881AB28(Cpu *c);

/* a tile layer with art of its own past both 4:3 sides: at least half the columns past each have a tile */
static int layer_wide(Cpu *c, GuestFunc draw, gaddr layer, gaddr map) {
    tiles_count_in = tiles_count_in_art = 0;
    for (int i = 0; i < 2; i++) tiles_count_out[i] = tiles_count_out_art[i] = 0;
    tiles_counting = 1;
    CALL2(draw, layer, map);
    tiles_counting = 0;
    for (int i = 0; i < 2; i++) if (tiles_count_out[i] == 0 || tiles_count_out_art[i] * 2 < tiles_count_out[i]) return 0;
    return 1;
}
/* a layer standing still on a picture's place: its scroll across a multiple of 384 (a picture's width:
   the ending's maps keep their 4:3 pictures side by side), as the frame before or just cut to */
static int32_t last_h[3] = { -10000, -10000, -10000 };
static int still(gaddr layer, int i) {
    int32_t h = S16(layer + 18), dh = h - last_h[i];
    return (h % 384 + 384) % 384 == 0 && (dh == 0 || dh > 64 || dh < -64);
}
/* a layer not moving across, as the frame before or just cut to */
static int held(gaddr layer, int i) {
    int32_t dh = S16(layer + 18) - last_h[i];
    return dh == 0 || dh > 64 || dh < -64;
}
/* 0 drawn as it is; 1 scaled, standing on a picture's place (or a picture held there); 2 scaled, no layer
   with art past both 4:3 sides */
static int scene_scaled(Cpu *c, uint32_t kind, gaddr maps) {
    int l0 = *B(LAYER_0 + 7) && *B(CAMERA_LAYERS), l1 = *B(LAYER_1 + 7) && *B(CAMERA_LAYERS + 0x98);
    int shift;   /* a stage's scene drawn as it is, the stage's art past its sides (E. Honda's dojo) */
    if (l1 && kind != 0 && scaled_endings_stage_view(*W(maps + 4), &shift)) return 0;
    int l2 = *B(LAYER_2 + 7) && *B(CAMERA_LAYERS + 0x130);
    if ((l2 && still(LAYER_2, 2)) || (l1 && kind != 0 && still(LAYER_1, 1)) || (l0 && kind != 0 && still(LAYER_0, 0))) return 1;
    /* the endings' own map (kind 2): a picture standing still anywhere on it with nothing past its 4:3 sides
       (Charlie's cockpit, at x 128 in Ken's ending), whatever scrolls behind it: scaled, as where it stands
       on a picture's place (Chun-Li's) */
    if (kind == 2 && l1 && held(LAYER_1, 1) && !layer_wide(c, f_08819300, LAYER_1, *W(maps + 4))) return 1;
    if (l2 && layer_wide(c, kind == 2 ? f_0881B7C8 : inner_f_0881AB28, LAYER_2, *W(maps + 8))) return 0;
    if (l1 && layer_wide(c, kind != 0 ? f_08819300 : f_0881A8E0, LAYER_1, *W(maps + 4))) return 0;
    if (l0 && kind != 0 && layer_wide(c, f_0881A8E0, LAYER_0, *W(maps))) return 0;
    return 2;   /* no layer with art past both sides */
}

/* The decision is the scene's, made when it is cut to: while its camera pans, a scaled scene stays scaled.
   E. Honda's dojo stands still at h 448 with bare columns past its right side (scaled), then pans to h 320,
   where its art would have reached both sides from h 424 on (drawn as it is): the scene jumped mid-pan and
   ended with 16 bare pixels at the left. Kept scaled, it shows only its 4:3 picture's columns, which have
   art all the way. Only a scene scaled for its bare columns is kept so; a scene drawn as it is still turns
   scaled when bare columns come in (Ryu's sunset). A cut: the ending's kind or its shown layers change, a
   layer jumps (more than 64), or the ending wasn't drawn for a while. */
static int kept_scaled = -1;
static uint32_t kept_kind, kept_layers;
static long kept_frame = -10;
uint64_t rt_vblank_count(void);
static int scene_kept(uint32_t kind, int scaled) {
    long now = (long)rt_vblank_count();
    if (now - kept_frame > 2) kept_scaled = -1;   /* a new ending (or a gap): decided afresh */
    kept_frame = now;
    uint32_t layers = (uint32_t)(*B(LAYER_0 + 7) && *B(CAMERA_LAYERS)) | (uint32_t)(*B(LAYER_1 + 7) && *B(CAMERA_LAYERS + 0x98)) << 1
                    | (uint32_t)(*B(LAYER_2 + 7) && *B(CAMERA_LAYERS + 0x130)) << 2;
    int cut = kept_scaled < 0 || kind != kept_kind || layers != kept_layers;
    static const gaddr layer[3] = { LAYER_0, LAYER_1, LAYER_2 };
    for (int i = 0; i < 3 && !cut; i++) {
        if (!(layers >> i & 1)) continue;
        int32_t dh = S16(layer[i] + 18) - last_h[i];
        if (dh > 64 || dh < -64) cut = 1;
    }
    /* kept only when scaled for bare columns at the cut; scaled as it stood on a picture's place, a scene
       that then scrolls is decided frame by frame (the clouds under Chun-Li's jet); and mid-pan it can
       still turn scaled when bare columns come in (Ryu's sunset) */
    if (cut || kept_scaled != 2 || scaled) kept_scaled = scaled;
    kept_kind = kind; kept_layers = layers;
    return kept_scaled != 0;
}

static void layer_scroll_word(gaddr l) { *W(l + 96) = (uint32_t)(-(int32_t)*W(l + 20)) - ((uint32_t)*H(l + 90) << 16); }

static void ending_layers(Cpu *c) {
    if (S8(BATTLE + 23) != 0) return;
    *W(0x08B014DCu) = 0x08B014ECu;
    *W(0x08B014E0u) = 0x08B014FCu;
    *W(0x08B014E4u) = 0x08B0150Cu;
    *W(0x08B014E8u) = 4;
    int32_t g = S16(0x08E75C44u);
    uint32_t grey = (uint32_t)(g + (g << 8) + (g << 16)) - 0x1000000u;
    *W(0x08B01508u) = grey; *W(0x08B01504u) = grey; *W(0x08B01500u) = grey; *W(0x08B014FCu) = grey;
    CALL1(f_089E0CF4, 0x08A053CCu);
    layer_scroll_word(LAYER_0);
    layer_scroll_word(LAYER_1);
    layer_scroll_word(LAYER_2);
    *W(SCROLL + 112) = 0;
    uint32_t kind = *W(ENDING_KIND);
    gaddr maps = LAYER_MAPS + kind * 12u;
    tiles_ending_shift = 0;
    if (rt_widescreen && widescreen_in_ending()) {
        int scaled = scaled_endings_on() ? scene_scaled(c, kind, maps) : 0;
        if (scaled_endings_on()) scaled = scene_kept(kind, scaled);
        tiles_ending_mode = !scaled_endings_on() ? 1 : scaled ? 2 : 0;
        int shift = 0;   /* its view moved right (scaled_endings_stages.c) */
        if (tiles_ending_mode == 0 && kind != 0 && *B(LAYER_1 + 7) && *B(CAMERA_LAYERS + 0x98)) scaled_endings_stage_view(*W(maps + 4), &shift);
        tiles_ending_shift = shift;
        scaled_endings_scene(scaled);
        scaled_endings_bare(!(*B(LAYER_0 + 7) && *B(CAMERA_LAYERS)) && !(*B(LAYER_1 + 7) && *B(CAMERA_LAYERS + 0x98))
                            && !(*B(LAYER_2 + 7) && *B(CAMERA_LAYERS + 0x130)));
        last_h[0] = S16(LAYER_0 + 18); last_h[1] = S16(LAYER_1 + 18); last_h[2] = S16(LAYER_2 + 18);
    }

    if (*B(LAYER_1 + 7) == 0) {
        *W(LAYER_1 + 60) = 0;
        *B(LAYER_1 + 7) = 1;
    } else if (*B(CAMERA_LAYERS + 0x98) != 0) {
        if (kind == 0) {
            *B(LAYER_1 + 3) = 0xAA;
            *W(LAYER_1 + 60) = (*W(LAYER_1 + 60) + 0x4000) & 0xFFFFFFu;
            CALL1(f_0881C0C8, LAYER_1);
            CALL2(f_0881A8E0, LAYER_1, *W(maps + 4));
        } else {
            *B(LAYER_1 + 3) = 0xFF;
            CALL2(f_08819300, LAYER_1, *W(maps + 4));
        }
    }

    if (*B(LAYER_0 + 7) == 0) {
        *W(LAYER_0 + 60) = 8;
        *B(LAYER_0 + 131) = 0;
        *B(LAYER_0 + 7) = 1;
    } else if (*B(CAMERA_LAYERS) != 0) {
        if (kind == 0) {
            *B(LAYER_0 + 3) = 0x7A;
            CALL1(f_08819498, LAYER_0);
        } else {
            *B(LAYER_0 + 3) = 0xFF;
            CALL2(f_0881A8E0, LAYER_0, *W(maps));
        }
    }

    if (*B(LAYER_2 + 7) == 0) {
        *W(LAYER_2 + 60) = 6;
        *B(LAYER_2 + 131) = 0;
        *B(LAYER_2 + 7) = 1;
        return;
    }
    if (*B(CAMERA_LAYERS + 0x130) == 0) return;
    if (kind == 2) {
        *B(LAYER_2 + 3) = 0xFF;
        CALL2(f_0881B7C8, LAYER_2, *W(maps + 8));
        return;
    }
    *B(LAYER_2 + 3) = kind == 0 ? 0xDA : 0xFF;
    CALL2(f_0881AB28, LAYER_2, *W(maps + 8));
}
SFA_FUNC(0881A2C8, ending_layers_draw) {
    uint32_t s[5]; for (int i = 0; i < 5; i++) s[i] = c->r[16 + i];
    c->r[29] -= 0x30;
    ending_layers(c);
    tiles_ending_mode = 0;
    c->r[29] += 0x30;
    for (int i = 0; i < 5; i++) c->r[16 + i] = s[i];
}

/* ---- the ending task ---- */

#define ENDING         0x09358BE0u
#define ENDING_STARTED 0x09525E00u
#define G_FRAME_E      32
#define ENDING_STEPS   0x08AB7680u   /* by GAME + 0 */

void f_08821F58(Cpu *c);   /* (): the short fight reset */

/* The ending task: the short fight reset, the started flag and GAME + 0 - + 22's steps cleared; then
   every frame GAME + 32 counts and the step GAME + 0 picks runs with (GAME, BATTLE, the ending). The
   steps may read the task's s0 - s2, so they are set as the PSP code sets them. */
SFA_FUNC(089DE0E8, ending_task) {
    c->r[29] -= 0x20;
    c->r[18] = GAME; c->r[17] = BATTLE; c->r[16] = ENDING;
    f_08821F58(c);
    *B(ENDING_STARTED) = 0;
    for (int at = 22; at >= 0; at -= 2) *H(GAME + (uint32_t)at) = 0;
    for (;;) {
        *B(GAME + G_FRAME_E) = (uint8_t)(*B(GAME + G_FRAME_E) + 1);
        gaddr step = *W(ENDING_STEPS + (uint32_t)*H(GAME) * 4);
        ARG(0) = GAME; ARG(1) = BATTLE; ARG(2) = ENDING; ARG(3) = step;
        rt_call_indirect(c, step);
        ARG(0) = 1; f_088054F0(c);
    }
}

/* ---- the camera layers from their records, and the ending's panels ---- */

#define CAMERA_SIZE    152
#define E_SCROLL_Y     160           /* s16: how far the layers scroll this frame */
#define PANEL_COLOURS_E 0x08AB6F20u  /* three s16 by type */

void f_089DE61C(Cpu *c);   /* (ending): the camera records' steps */
void f_089DDB68(Cpu *c);   /* (panel): turned, or freed with its parent */

/* (ending): the three camera records' steps, their y moved by +160 (a negative +160 also sets their
   high bytes), and copied to the layers (x, y, +122); +160 cleared. */
SFA_FUNC(089DE52C, camera_layers_from_tables) {
    gaddr ending = ARG(0);
    f_089DE61C(c);
    int16_t by = S16(ending + E_SCROLL_Y);
    static const gaddr LAYERS[3] = { LAYER_0, LAYER_1, LAYER_2 };
    for (int i = 0; i < 3; i++) {
        gaddr camera = CAMERA_LAYERS + (uint32_t)i * CAMERA_SIZE;
        if (by != 0) {
            *H(camera + 14) = (uint16_t)(S16(camera + 14) + by);
            if (by < 0) *H(camera + 14) = (uint16_t)(S16(camera + 14) | 0xFF00);
        }
    }
    for (int i = 0; i < 3; i++) {
        gaddr camera = CAMERA_LAYERS + (uint32_t)i * CAMERA_SIZE;
        *H(LAYERS[i] + 18) = (uint16_t)S16(camera + 10);
        *H(LAYERS[i] + 22) = (uint16_t)S16(camera + 14);
        *B(LAYERS[i] + 122) = *B(camera + 28);
    }
    *H(ending + E_SCROLL_Y) = 0;
}

/* (panel): its next step (+128); shown with blend 7 / 6 (types 2 and 6 at alpha 0x80, type 3 with 3 /
   3, type 5 blend 2) in its type's colour; then turned, or freed with its parent. */
SFA_FUNC(089DDA68, panel_by_type_6f20) {
    gaddr panel = ARG(0);
    *B(panel + 128) = (uint8_t)(*B(panel + 128) + 1);
    *B(panel + 93) = 1; *B(panel + 2) = 0; *B(panel + 55) = 7; *B(panel + 56) = 6;
    uint32_t type = *B(panel + 92);
    if (type == 2 || type == 6) *B(panel + 136) = 0x80;
    if (type == 3) { *B(panel + 55) = 3; *B(panel + 56) = 3; }
    if (type == 5) *B(panel + 56) = 2;
    *B(panel + 3) = 0; *H(panel + 12) = 0; *H(panel + 24) = 0;
    gaddr colour = PANEL_COLOURS_E + type * 6;
    for (int i = 0; i < 4; i++) {
        *B(panel + 36 + i) = (uint8_t)S16(colour);
        *B(panel + 42 + i) = (uint8_t)S16(colour + 2);
        *B(panel + 48 + i) = (uint8_t)S16(colour + 4);
    }
    ARG(1) = (uint32_t)(int32_t)S16(colour + 4); ARG(2) = panel;
    f_089DDB68(c);
}

/* ---- the camera lines' starts, and a count before the fade-out ---- */

#define CAMERA_FLAG    2             /* set: the line is not started */

void f_089E0178(Cpu *c);   /* (line, stage): a camera line started */
void f_0880AA74(Cpu *c);   /* (): the fade-out started */
void f_089DEBE8(Cpu *c);   /* (object): the backdrop's three texts */

/* Camera line `line` started for the stage unless its record's flag is set; `layer` (lines 0 and 1)
   then put at the record's place. The PSP code keeps the record in s0. */
static void camera_line(Cpu *c, uint32_t line, gaddr layer) {
    gaddr camera = CAMERA_LAYERS + line * CAMERA_SIZE;
    uint32_t s0 = c->r[16];
    c->r[16] = camera;
    if (*B(camera + CAMERA_FLAG) != 0) { ARG(0) = 0x092E0000u; c->r[16] = s0; return; }
    ARG(1) = (uint32_t)(int32_t)S16(BATTLE);
    ARG(0) = line;
    f_089E0178(c);
    if (layer != 0) {
        uint32_t x = (uint32_t)(int32_t)S16(camera + 10), y = (uint32_t)(int32_t)S16(camera + 14);
        *H(layer + 10) = (uint16_t)x; *H(layer + 18) = (uint16_t)x;
        *H(layer + 14) = (uint16_t)y; *H(layer + 22) = (uint16_t)y;
        ARG(0) = x; ARG(1) = layer; ARG(2) = y;
    }
    c->r[16] = s0;
}
SFA_FUNC(089E0054, camera_line_0) { camera_line(c, 0, LAYER_0); }
SFA_FUNC(089E00CC, camera_line_1) { camera_line(c, 1, LAYER_1); }
SFA_FUNC(089E0144, camera_line_2) { camera_line(c, 2, 0); }

/* (object): unless +93, +18 counts down and past 0 the fade-out starts with the next step (+4); then the
   backdrop's three texts. */
SFA_FUNC(089DEC88, count_then_fade_out) {
    gaddr o = ARG(0);
    uint32_t back = c->r[31];
    c->r[29] -= 0x10;
    ARG(1) = (uint32_t)(int32_t)S8(o + 93);
    if (ARG(1) == 0) {
        uint32_t left = (uint32_t)(int32_t)S16(o + 18) - 1;
        ARG(2) = left << 16;
        *H(o + 18) = (uint16_t)left;
        ARG(1) = (uint32_t)(int32_t)(int16_t)left;
        if ((int32_t)ARG(1) < 0) {
            *H(o + 18) = 0;
            ARG(1) = (uint32_t)*H(o + 4) + 1;
            *H(o + 4) = (uint16_t)ARG(1);
            f_0880AA74(c);
        }
    }
    f_089DEBE8(c);
    c->r[29] += 0x10;
    c->r[31] = back;
}

/* ---- the backdrop's texts and a line of the ending's text ---- */

#define E_LINES        (ENDING + 304)   /* a word: the ending's lines, 128 bytes each */
#define B_82_E         82

void f_0881CFD0(Cpu *c);   /* (x, y): the backdrop picture */
void f_0880A6CC(Cpu *c);   /* (text, font, x, y, colour): a text shown */
void f_08822F8C(Cpu *c);   /* (kind, type): a small object made */

static void text_e(Cpu *c, gaddr t, uint32_t font, uint32_t x, uint32_t y, uint32_t colour) {
    ARG(0) = t; ARG(1) = font; ARG(2) = x; ARG(3) = y; c->r[8] = colour; f_0880A6CC(c);
}

/* (): the backdrop picture at (0x80, 0xA8) and its three texts. */
SFA_FUNC(089DEBE8, backdrop_three_texts) {
    uint32_t back = c->r[31];
    c->r[29] -= 0x30;
    ARG(0) = 0x80; ARG(1) = 0xA8; f_0881CFD0(c);
    text_e(c, 0x08A01CB8u, 2, 0x18, 0x30, 3);
    text_e(c, 0x08A01CD0u, 3, 0x7C, 0x8A, 3);
    text_e(c, 0x08A01CE0u, 1, 0x68, 0xD0, 4);
    c->r[29] += 0x30;
    c->r[31] = back;
}

/* (n): BATTLE + 82 cleared and a small object (kind 1, type 1) showing line n of the ending's text. */
SFA_FUNC(089DE978, small_object_line_n) {
    uint32_t n = ARG(0);
    *B(BATTLE + B_82_E) = 0;
    ARG(0) = 1; ARG(1) = 1; f_08822F8C(c);
    gaddr line = c->r[2];
    ARG(0) = line; ARG(1) = 0x98;
    if (line == 0) return;
    *H(line + 26) = 0; *H(line + 30) = 0x98; *H(line + 32) = 1;
    *B(line + 42) = 0x1F; *B(line + 14) = 0;
    *W(line + 44) = *W(E_LINES) + (n << 7);
}

/* (ending): the three camera records set from +112 / +114 / +116 (the high byte / 16 as x, the low
   byte x 16 negated as y), their speeds and the ending's +134 cleared. */
SFA_FUNC(089DEA64, camera_tables_from_112) {
    gaddr ending = ARG(0);
    for (uint32_t i = 0; i < 3; i++) { *W(CAMERA_LAYERS + i * CAMERA_SIZE + 16) = 0; *W(CAMERA_LAYERS + i * CAMERA_SIZE + 20) = 0; }
    *H(ENDING + 134) = 0;
    for (uint32_t i = 0; i < 3; i++) {
        int32_t v = S16(ending + 112 + i * 2);
        *H(CAMERA_LAYERS + 10 + i * CAMERA_SIZE) = (uint16_t)((uint32_t)(v & 0xFF00) >> 4);
        *H(CAMERA_LAYERS + 14 + i * CAMERA_SIZE) = (uint16_t)(-(int32_t)(int16_t)((v & 0xFF) << 4));
    }
    *B(ending + 41) = 0; *B(ending + 37) = 0; *B(ending + 33) = 0;
}

/* ---- the ending's timed lines ---- */

#define E_TIMED_LINES  0xE0          /* four of ten bytes: +0 on, +2 / +4 the line, +6 the start, +8 the end */
#define B_69_E         69

void f_089DE978(Cpu *c);   /* small_object_line_n */

/* (ending): its four timed lines: each waits for its start (then a line object, its second line with
   BATTLE + 69), then for its end (then cleared, BATTLE + 82 = 2). */
SFA_FUNC(089DE8A4, timed_lines) {
    gaddr ending = ARG(0);
    for (uint32_t i = 0; i < 4; i++) {
        gaddr line = ending + E_TIMED_LINES + i * 10;
        if (S16(line) == 0) continue;
        int32_t start = S16(line + 6);
        if (start >= 0) {
            *H(line + 6) = (uint16_t)(start - 1);
            if ((int16_t)(start - 1) >= 0) continue;
            ARG(1) = (uint32_t)(int32_t)S8(BATTLE + B_69_E);
            ARG(0) = (uint32_t)(int32_t)(S8(BATTLE + B_69_E) != 0 ? S16(line + 4) : S16(line + 2));
            f_089DE978(c);
            continue;
        }
        int32_t end = S16(line + 8);
        if (end >= 0) {
            *H(line + 8) = (uint16_t)(end - 1);
            if ((int16_t)(end - 1) >= 0) continue;
        }
        *H(line) = 0;
        *B(BATTLE + B_82_E) = 2;
    }
}

/* ---- a camera line started ---- */

#define LINE_LAYERS_BY_KIND 0x08AB7960u   /* three bytes by the ending's +134 */
#define LINE_PLACES_0  0x08AB77B0u   /* (x, y) s16 by entry */
#define LINE_PLACES_1  0x08AB7840u
#define LINE_PLACES_2  0x08AB78D0u

/* (line, entry): the camera record restarted: +28 by the ending's kind, +2 counted, its speeds
   cleared and its place from the entry (y 16 up). */
SFA_FUNC(089E0178, camera_line_start) {
    uint32_t line = ARG(0), entry = ARG(1);
    gaddr camera = CAMERA_LAYERS + line * CAMERA_SIZE;
    *B(camera + 28) = *B(LINE_LAYERS_BY_KIND + (uint32_t)(S16(ENDING + 134) * 3) + line);
    *B(camera + CAMERA_FLAG) = (uint8_t)(*B(camera + CAMERA_FLAG) + 1);
    *W(camera + 16) = 0; *W(camera + 20) = 0;
    gaddr places = line == 0 ? LINE_PLACES_0 : line == 1 ? LINE_PLACES_1 : LINE_PLACES_2;
    gaddr place = places + entry * 4;
    *H(camera + 10) = (uint16_t)S16(place);
    *H(camera + 14) = (uint16_t)(S16(place + 2) - 16);
}

/* (ending): camera_tables_from_112 run with +144 - +148 standing in for +112 - +116, put back after. */
SFA_FUNC(089DEB18, call_with_144) {
    gaddr ending = ARG(0);
    uint16_t kept[3];
    for (int i = 0; i < 3; i++) kept[i] = *H(ending + 112 + 2 * i);
    for (int i = 0; i < 3; i++) *H(ending + 112 + 2 * i) = (uint16_t)S16(ending + 144 + 2 * i);
    ARG(0) = ending; f_089DEA64(c);
    for (int i = 0; i < 3; i++) *H(ending + 112 + 2 * i) = kept[i];
}

/* ---- a row of the ending's screen ---- */

#define ROW_BLENDS     0x08AB6F4Au   /* u8 by number - 16 */
#define ROW_SHADE_WAYS 0x08A018E0u   /* by number - 16: which shade */

/* (row): its next step, shown at (0, 0xF0), 0x180 x 0x80, blended by its number (- 16); its shades (and
   +136) by the number's way (0xFFFF or 0x8000 with alpha 0, 0xFF or 0x80), else the number itself. */
SFA_FUNC(089DDBD0, row_start_by_92) {
    gaddr row = ARG(0);
    *B(row + 128) = (uint8_t)(*B(row + 128) + 1);
    *B(row + 93) = 1; *B(row + 2) = 0; *B(row + 55) = 7; *B(row + 3) = 0;
    *H(row + 6) = 0; *H(row + 10) = 0xF0; *H(row + 12) = 0; *H(row + 24) = 0;
    *H(row + 14) = 0x180; *H(row + 26) = 0x80;
    uint32_t k = (uint32_t)(int32_t)(int8_t)(*B(row + 92) - 16);
    *B(row + 56) = *B(ROW_BLENDS + k);
    uint32_t shade = k;
    if (k < 0x14u) {
        uint32_t way = *W(ROW_SHADE_WAYS + k * 4);
        shade = k << 2;
        switch (way) {
        case 0x089DDC5Cu: shade = 0xFFFF; *B(row + 136) = 0;    break;
        case 0x089DDC68u: shade = 0x8000; *B(row + 136) = 0xFF; break;
        case 0x089DDC78u: shade = 0x8000; *B(row + 136) = 0;    break;
        case 0x089DDC84u: shade = 0xFFFF; *B(row + 136) = 0xFF; break;
        case 0x089DDC94u: shade = 0x8000; *B(row + 136) = 0x80; break;
        case 0x089DDCA0u: break;
        default: rt_bad_jump(c, way, 0x089DDC54u); return;
        }
    }
    static const uint8_t SHADES[] = { 39, 38, 37, 36, 45, 44, 43, 42, 51, 50, 49, 48 };
    for (unsigned i = 0; i < sizeof SHADES; i++) *B(row + SHADES[i]) = (uint8_t)shade;
}

/* (object, n): the n-th animation of the ending's list (the ending's +280). */
void f_0882196C(Cpu *c);   /* (object, animation) */

SFA_FUNC(089DC074, ending_animation) {
    ARG(1) = *W(*W(ENDING + 280) + (ARG(1) & 0xFFFF) * 4);
    f_0882196C(c);
}

/* ---- the ending's small object steps ---- */

void f_08821424(Cpu *c);   /* (object): drawn if on screen */
void f_089DC074(Cpu *c);   /* (object, n): the ending's n-th animation */
void f_089DA5DC(Cpu *c);   /* (object, record): its step */
void f_08821044(Cpu *c);   /* (object): moved by its speeds */
void f_08821AA8(Cpu *c);   /* (object, wait): its next frame */

/* (object, record): the next step (+4) once the record's +2 reaches +119, else drawn if on screen. */
SFA_FUNC(089DB634, step_at_119_else_draw) {
    gaddr o = ARG(0), r = ARG(1);
    if (S16(r + 2) >= (int32_t)*B(o + 119)) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    else f_08821424(c);
}

/* The next step (+4), the animation for +116 from the ending's list, then the step 0x089DA5DC with the
   second argument. */
static void ending_next_animation(Cpu *c) {
    gaddr o = ARG(0), a1 = ARG(1);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    ARG(0) = o; ARG(1) = *B(o + 116);
    f_089DC074(c);
    ARG(0) = o; ARG(1) = a1;
    f_089DA5DC(c);
}

SFA_FUNC(089D9BB4, ending_next_animation_089D9BB4) { ending_next_animation(c); }
SFA_FUNC(089DA338, ending_next_animation_089DA338) { ending_next_animation(c); }

/* (object): moved; +82 counts down, and past 0 it starts again from +138 with the next frame. */
SFA_FUNC(089D4DD8, move_then_frame_by_82) {
    gaddr o = ARG(0);
    f_08821044(c);
    int16_t n = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)n;
    if (n < 0) {
        *H(o + 82) = (uint16_t)(int16_t)S8(o + 138);
        ARG(0) = o; ARG(1) = (uint32_t)(int32_t)S8(o + 138);
        f_08821AA8(c);
    }
}

/* (object, record): the next step (+4), +14 / +38 cleared, the animation for +116 from the ending's
   list, then the step 0x089DA5DC with the record. */
SFA_FUNC(089DA2DC, ending_next_animation_cleared) {
    gaddr o = ARG(0), a1 = ARG(1);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 14) = 0;
    *H(o + 38) = 0;
    ARG(0) = o; ARG(1) = *B(o + 116);
    f_089DC074(c);
    ARG(0) = o; ARG(1) = a1;
    f_089DA5DC(c);
}

/* (object): GAME +93 and its +98 = 1; +110 the top four bits of +66, and for kinds 1 and 3 +162 - +168 from
   +68 - +74. */
SFA_FUNC(089DFBAC, set_kind_from_66) {
    gaddr o = ARG(0);
    *B(GAME + 93) = 1;
    *B(o + 98) = 1;
    uint32_t kind = (uint32_t)((int32_t)S16(o + 66) >> 12) & 0xF;
    *H(o + 110) = (uint16_t)kind;
    if (kind != 1 && kind != 3) return;
    *H(o + 162) = (uint16_t)S16(o + 68);
    *H(o + 164) = (uint16_t)S16(o + 70);
    *H(o + 166) = (uint16_t)S16(o + 72);
    *H(o + 168) = (uint16_t)S16(o + 74);
}

/* ---- more of the ending's object steps ---- */

void f_08821424(Cpu *c);   /* object_draw_if_on_screen */
void f_088215C4(Cpu *c);   /* object_draw */
void f_08821AA8(Cpu *c);   /* object_next_frame */
void f_089DBF60(Cpu *c);   /* speeds_to_fixed */
void f_089DC074(Cpu *c);   /* ending_animation */
void f_089DA5DC(Cpu *c);   /* step_089DA5DC */

/* (object, record): the next part (+5) once the record's +2 reaches +120; before it +82 counts down,
   and past 0 starts again from +138 with the next frame. */
SFA_FUNC(089D4D60, frames_until_120) {
    gaddr o = ARG(0), r = ARG(1);
    int32_t limit = *B(o + 120);
    ARG(2) = (uint32_t)limit;
    if (!(S16(r + 2) < limit)) { *B(o + 5) = (uint8_t)(*B(o + 5) + 1); }
    else {
        int16_t n = (int16_t)(S16(o + 82) - 1);
        *H(o + 82) = (uint16_t)n;
        ARG(1) = (uint32_t)(int32_t)n;
        if (n < 0) {
            ARG(2) = (uint32_t)(int32_t)S8(o + 138);
            *H(o + 82) = (uint16_t)ARG(2);
            f_08821AA8(c);
        }
    }
}

/* (object, record): until the record's +2 reaches +119 its part (+5) from 0x08AB6758 (with the record),
   then drawn; after, step 2. */
SFA_FUNC(089D4CA4, parts_until_119) {
    gaddr o = ARG(0), r = ARG(1);
    ARG(0) = r;
    if (S16(r + 2) < *B(o + 119)) {
        gaddr h = *W(0x08AB6758u + *B(o + 5) * 4u);
        uint32_t ra = c->r[31];
        ARG(0) = o; ARG(1) = r; ARG(2) = h; c->r[31] = 0x089D4CF8u;
        rt_call_indirect(c, h);
        c->r[31] = ra;
        ARG(0) = o; f_088215C4(c);
    } else { *B(o + 4) = 2; }
}

/* (object, record): the next step (+4) once the record's +2 reaches +119; before it its part (+5) from
   0x08AB6B10 (with the record), drawn if on screen. */
SFA_FUNC(089DA7F0, parts_then_draw_until_119) {
    gaddr o = ARG(0), r = ARG(1);
    ARG(0) = r;
    if (!(S16(r + 2) < *B(o + 119))) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    else {
        gaddr h = *W(0x08AB6B10u + *B(o + 5) * 4u);
        uint32_t ra = c->r[31];
        ARG(0) = o; ARG(1) = r; ARG(2) = h; c->r[31] = 0x089DA854u;
        rt_call_indirect(c, h);
        c->r[31] = ra;
        ARG(0) = o; f_08821424(c);
    }
}

/* (object, record): the next step (+4) once the record's +2 reaches +119; before it its part (+5) from
   0x08AB6C80 (with the record). */
SFA_FUNC(089DB780, parts_until_119_undrawn) {
    gaddr o = ARG(0), r = ARG(1);
    ARG(1) = o; ARG(0) = r;
    if (!(S16(r + 2) < *B(o + 119))) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    else {
        gaddr h = *W(0x08AB6C80u + *B(o + 5) * 4u);
        uint32_t ra = c->r[31];
        ARG(0) = o; ARG(1) = r; ARG(2) = r; ARG(3) = h; c->r[31] = 0x089DB7F0u;
        rt_call_indirect(c, h);
        c->r[31] = ra;
    }
}

/* (object, record): the next step (+4), its speeds to fixed point, +88 = -(+100), the camera layer
   0x092E8940's +18 / +22 from 0x0951F950 +314 / +318, +16 / +20 cleared; the animation for +116 from the
   ending's list, then the step 0x089DA5DC with the record. */
SFA_FUNC(089D9A80, ending_start_with_camera) {
    gaddr o = ARG(0), r = ARG(1);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    ARG(0) = o; f_089DBF60(c);
    *W(o + 88) = 0u - *W(o + 100);
    *H(0x092E8940u + 18) = (uint16_t)S16(0x0951F950u + 314);
    *H(0x092E8940u + 22) = (uint16_t)S16(0x0951F950u + 318);
    *H(o + 20) = 0; *H(o + 16) = 0;
    ARG(2) = 0x092E8940u;
    ARG(0) = o; ARG(1) = *B(o + 116);
    f_089DC074(c);
    ARG(0) = o; ARG(1) = r;
    f_089DA5DC(c);
}

/* ---- the ending's objects moving the camera layers ---- */

#define CAM_A          0x092E88A0u   /* camera layer records */
#define CAM_B          0x092E8940u
#define ECAM           0x0951F950u   /* the ending's cameras */
void f_089D4D60(Cpu *c);   /* frames_until_120 */
void f_089DBF60(Cpu *c);   /* speeds_to_fixed */
void f_089DBEC0(Cpu *c);   /* swing_100 */
void f_089DA5DC(Cpu *c);   /* step_089DA5DC */
void f_088219B0(Cpu *c);   /* object_animate */
void f_08821424(Cpu *c);   /* object_draw_if_on_screen */

/* (object, record): +138 one less, the next part (+5), +82 = +138; then framed until the record's +2
   reaches +120 (frames_until_120). */
SFA_FUNC(089D4D20, next_part_by_138) {
    gaddr o = ARG(0);
    *B(o + 138) = (uint8_t)(S8(o + 138) - 1);
    ARG(3) = (uint32_t)(int32_t)S8(o + 138);
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    ARG(2) = ARG(3);
    *H(o + 82) = (uint16_t)ARG(2);
    f_089D4D60(c);
}

/* (object, record): the next step (+4), its speeds to fixed point, +88 = -(+100), +14 = 2; the camera
   layers 0x092E88A0 / 0x092E8940 at the ending cameras' (0x0951F950 +162 / +166, +314 / +318); +16 / +20
   cleared; then the step 0x089DA5DC with the record. */
SFA_FUNC(089D9B10, ending_start_with_cameras) {
    gaddr o = ARG(0), r = ARG(1);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    ARG(0) = o; f_089DBF60(c);
    *W(o + 88) = 0u - *W(o + 100);
    *B(o + 14) = 2;
    *H(CAM_A + 18) = (uint16_t)S16(ECAM + 162);
    *H(CAM_A + 22) = (uint16_t)S16(ECAM + 166);
    *H(CAM_B + 18) = (uint16_t)S16(ECAM + 314);
    *H(CAM_B + 22) = (uint16_t)S16(ECAM + 318);
    *H(o + 20) = 0; *H(o + 16) = 0;
    ARG(2) = CAM_B; ARG(3) = (uint32_t)(int32_t)S16(ECAM + 166);
    ARG(0) = o; ARG(1) = r;
    f_089DA5DC(c);
}

/* (object, record): the next step (+4) once the record's +2 reaches +119; before it +20 moves by +100,
   the ending camera +312 and the layer 0x092E8940 +16 by +96; swinging, animated, drawn if on screen. */
SFA_FUNC(089DA6A8, ending_pan_and_swing) {
    gaddr o = ARG(0), r = ARG(1);
    if (!(S16(r + 2) < *B(o + 119))) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    else {
        *W(o + 20) += *W(o + 100);
        *W(ECAM + 312) += *W(o + 96);
        *W(CAM_B + 16) += *W(o + 96);
        ARG(2) = CAM_B;
        ARG(0) = o; f_089DBEC0(c);
        ARG(0) = o; f_088219B0(c);
        ARG(0) = o; f_08821424(c);
    }
}

/* (object, record): the next step (+4) once the record's +2 reaches +119; before it the cameras move
   instead of the object: ending camera +164 and layer 0x092E88A0 +20 by -(+100), +312 and 0x092E8940
   +16 by +96; swinging. */
SFA_FUNC(089DA74C, ending_pan_cameras) {
    gaddr o = ARG(0), r = ARG(1);
    ARG(2) = 0x09520000u;
    if (!(S16(r + 2) < *B(o + 119))) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    else {
        *W(ECAM + 164) -= *W(o + 100);
        *W(ECAM + 312) += *W(o + 96);
        *W(CAM_A + 20) -= *W(o + 100);
        *W(CAM_B + 16) += *W(o + 96);
        ARG(1) = CAM_B;
        f_089DBEC0(c);
    }
}
