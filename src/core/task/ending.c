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
    c->r[16] = o; c->r[17] = task;
    step(c, task, o);
    c->r[16] = s16; c->r[17] = s17;
}

/* ---- 0x089DE390: draws until GAME + 93 is cleared ----
   Its loop runs many frames in one call (the fade out after a button press), so WIDE NATIVE is told of
   each of them (widescreen_ending_more), not only of the call. */
void widescreen_ending_more(void);   /* extensions/widescreen.c */
SFA_FUNC_WRAPPED(089DE390, ending_draw_wait, widescreen_ending_frame) {
    gaddr task = ARG(0), s16 = c->r[16];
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
    c->r[16] = o;
    static const uint32_t rec[3] = { 0xAA, 0xBC, 0xCE }, layer[3] = { 0, 0x98, 0x130 };
    for (int i = 0; i < 3; i++) {
        ARG(0) = o + rec[i];
        ARG(1) = (uint32_t)(int32_t)S8(o + rec[i]);
        if (ARG(1) == 0) { ARG(1) = 0x09520000u; continue; }
        ARG(1) = CAMERA_LAYERS + layer[i];
        f_089DE4B4(c);
    }
    c->r[16] = s16;
}

/* ---- 0x089DE7C0: the timed fade-out object, 0x0887C708 and a sound ---- */
SFA_FUNC(089DE7C0, ending_timed) {
    gaddr o = ARG(0), s16 = c->r[16];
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
    ending_layers(c);
    tiles_ending_mode = 0;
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
    ARG(0) = 0x80; ARG(1) = 0xA8; f_0881CFD0(c);
    text_e(c, 0x08A01CB8u, 2, 0x18, 0x30, 3);
    text_e(c, 0x08A01CD0u, 3, 0x7C, 0x8A, 3);
    text_e(c, 0x08A01CE0u, 1, 0x68, 0xD0, 4);
    c->r[31] = back;
}

/* (n): BATTLE + 82 cleared and a small object (kind 1, type 1) showing line n of the ending's text. */
SFA_FUNC(089DE978, small_object_line_n) {
    uint32_t n = ARG(0);
    *B(BATTLE + B_82_E) = 0;
    ARG(0) = 1; ARG(1) = 1; f_08822F8C(c);
    gaddr line = c->r[2];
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


void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

/* (obj): its +5 one up when the test passes, then 0x08821AA8 (0x20 frame): landed (+75 below
   zero), +77 clear, or +77 set. */
static void up_5_then_21aa8(Cpu *c, int pass, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (pass) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, n): 0x0882196C on (obj, word n of the table the word at 0x09358CF8 points to) (0x20
   frame). Two copies. */
static void call_1196c_from_8cf8(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) &= 0xFFFF;
    c->r[6] = *W(0x09358BE0u + 280);
    ARG(1) = c->r[6] + (ARG(1) << 2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1));
    c->r[31] = back; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the handler its step picks from `table`, called with (obj, 0x09358BE0) (0x20 frame; the
   handler left in a2). Two copies. */
static void step_with_8be0(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *W((*B(ARG(0) + 4) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x09358BE0u;
    c->r[31] = back; rt_call_indirect(c, c->r[6]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, other): its +5 one up unless the other's +2 is below the object's +120. Two copies. */
static void up_5_unless_below_120(Cpu *c) {
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (int32_t)S16(ARG(1) + 2) < (int32_t)c->r[6];
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* (obj): its +5 one up and +92 (+88 + 4) set to minus its +96 (a0 left at obj + 0x58). */
SFA_FUNC(089D60B4, obj_5_up_negate_96) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 96);
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1u);
    ARG(1) = 0u - ARG(2);
    *W(o + 92) = ARG(1);
}

/* (obj): its +5 one up when its owner's (+88) +135 is set. */
SFA_FUNC(089D5164, obj_5_up_with_owner_135) {
    ARG(1) = (uint32_t)S8(*W(ARG(0) + 88) + 135);
    if (ARG(1) == 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
}

/* (obj): its +5 one up, +34 takes +22, +32 takes +100 / 256. */
SFA_FUNC(089D7674, obj_5_up_keep_22_speed) {
    gaddr o = ARG(0);
    ARG(2) = (uint32_t)S16(o + 22);
    ARG(3) = *W(o + 100);
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1u);
    *H(o + 34) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 8);
    *H(o + 32) = (uint16_t)ARG(1);
}

/* (obj): while its +82 count runs, it goes one down and +1 blinks (the count's low bit); at zero
   +1 is cleared. */
SFA_FUNC(089D7754, obj_blink_count) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    ARG(2) = ARG(1) & 1;
    if (ARG(1) == 0) { *B(ARG(0) + 1) = 0; return; }
    ARG(1) -= 1;
    *B(ARG(0) + 1) = (uint8_t)ARG(2);
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
}

/* (obj): when its +77 is set, its +5 goes one up and +135 becomes -1. */
SFA_FUNC(089D5078, obj_5_up_with_77) {
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) == 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 135) = 0xFF;
}

/* (obj): its +5 one up, +82 takes +138 (signed), +14 = 2. */
SFA_FUNC(089D6420, obj_5_up_82_from_138) {
    ARG(2) = (uint32_t)S8(ARG(0) + 138);
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = ARG(2);
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    *B(ARG(0) + 14) = 2;
}

/* (obj): its +5 one up, +12 and +141 taken from its owner's (+88) +12 and +13, +142 cleared. */
SFA_FUNC(089D72FC, obj_5_up_from_owner) {
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 12);
    *B(ARG(0) + 12) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(2) + 13);
    *B(ARG(0) + 142) = 0;
    *B(ARG(0) + 141) = (uint8_t)ARG(1);
}

SFA_FUNC(089D5044, up_5_unless_77_then_21aa8_b) {
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    up_5_then_21aa8(c, ARG(1) == 0, 0x089D506Cu);
}

/* (obj): +5 = 5, +13 takes +137, +135 cleared, +132 takes +22, then 0x088215C4 (0x20 frame). */
SFA_FUNC(089D6D00, obj_5_is_5_then_215c4) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 137);
    *B(ARG(0) + 5) = 5;
    ARG(1) = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 13) = (uint8_t)ARG(2);
    *B(ARG(0) + 135) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 132) = (uint16_t)ARG(1);
    f_088215C4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), its +5 one up and 0x089D8C40 on (obj, 0x18) (0x20 frame). */
SFA_FUNC(089D6E70, landed_up_5_then_d8c40) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 5) + 1u;
        ARG(1) = 0x18;
        *B(ARG(0) + 5) = (uint8_t)ARG(2);
        f_089D8C40(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089DD414, call_1196c_from_8cf8_b) { call_1196c_from_8cf8(c, 0x089DD43Cu); }

/* (obj): its +22 moves 2 down when bit 1 of the byte at 0x08E75930 is set, else 2 up. */
SFA_FUNC(089DCE18, obj_22_by_5930) {
    ARG(2) = *B(0x08E75910u + 32) & 2u;
    ARG(1) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) += ARG(2) != 0 ? 0xFFFFFFFEu : 2u;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

SFA_FUNC(089DC1A8, step_with_8be0_6d30) { step_with_8be0(c, 0x08AB6D30u, 0x089DC1D4u); }

SFA_FUNC(089DC544, up_5_unless_below_120_b) { up_5_unless_below_120(c); }

/* (obj): moved by +96; once its +18 + 0x70 (as a half-word) reaches 609, its step becomes 2. */
SFA_FUNC(089D6370, obj_move_until_609) {
    ARG(2) = *W(ARG(0) + 96);
    ARG(1) = *W(ARG(0) + 16) + ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ((uint32_t)S16(ARG(0) + 18) + 0x70) & 0xFFFF;
    ARG(1) = (int32_t)ARG(1) < 609;
    int inside = ARG(1) != 0;
    if (!inside) *B(ARG(0) + 4) = 2;
}

/* (obj): its four speeds (+96..+108) scaled up by 256. */
SFA_FUNC(089DD3E0, obj_speeds_x256) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 100);
    ARG(3) = *W(o + 104);
    *W(o + 96) = *W(o + 96) << 8;
    *W(o + 100) = ARG(2) << 8;
    ARG(2) = *W(o + 108);
    *W(o + 104) = ARG(3) << 8;
    ARG(1) = ARG(2) << 8;
    *W(o + 108) = ARG(1);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089E0324(Cpu *c);

/* (obj, other): its +5 one up unless the other's +2 is below the object's +80; then `f` (0x20
   frame). */
static void up_5_unless_below_80_then(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), its +5 one up and 0x089D8C40 (obj, n); otherwise 0x08821AA8 (0x20
   frame). */
static void landed_up_5_then_d8c40_tails440(Cpu *c, uint32_t n, uint32_t back_land, uint32_t back_air) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 5) + 1u;
        ARG(1) = n;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        c->r[31] = back_land; f_089D8C40(c);
    } else {
        c->r[31] = back_air; f_08821AA8(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044, its +5 one up while its +100 is below zero, then 0x08821AA8 (0x20 frame, s0).
   Two copies. */
static void f1044_up_5_if_falling(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08821044(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[31] = back + 32; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089D6D34, up_5_unless_below_80_then_215c4) { up_5_unless_below_80_then(c, f_088215C4, 0x089D6D64u); }

/* (obj, other): unless the other's +2 is below the object's +80, its +5 one up and 0x089D8C40
   (obj, 0x19) (0x20 frame). */
SFA_FUNC(089D4FA4, up_5_then_d8c40_unless_below_80) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(2) = *B(ARG(0) + 5) + 1u;
        ARG(1) = 0x19;
        *B(ARG(0) + 5) = (uint8_t)ARG(2);
        f_089D8C40(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089D5578, landed_up_5_d8c40_0_c) { landed_up_5_then_d8c40_tails440(c, 0, 0x089D55A0u, 0x089D55B4u); }

SFA_FUNC(089D5C2C, f1044_up_5_if_falling_a) { f1044_up_5_if_falling(c, 0x089D5C40u); }

SFA_FUNC(089D5E18, f1044_up_5_if_falling_b) { f1044_up_5_if_falling(c, 0x089D5E2Cu); }

/* (obj): unless its +77 is set, its +5 one up and the library routine 0x089E0324 (6); then
   0x08821AA8 (0x20 frame, s0). */
SFA_FUNC(089D632C, up_5_e0324_unless_77) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) == 0) {
        ARG(1) = *B(c->r[16] + 5) + 1u;
        ARG(0) = 6;
        *B(c->r[16] + 5) = (uint8_t)ARG(1);
        f_089E0324(c);
    }
    ARG(0) = c->r[16];
    f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089E0324(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its count at +82 one down; when below zero, +5 = 3, +78 = 1 and 0x089D8C40 (obj, 0) (0x20 frame). */
SFA_FUNC(089D54E4, count_82_then_8c40) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = 3; ARG(2) = 1;
        *B(ARG(0) + 5) = 3;
        *B(ARG(0) + 78) = 1;
        ARG(1) = 0;
        f_089D8C40(c);
    }
    frame_out(c);
}

/* (obj): its trail (32 records of 12 bytes at +128) all set to where it is: +28, facing +11, x +18, y +22. */
SFA_FUNC(089D6800, obj_trail_fill) {
    ARG(2) = *W(ARG(0) + 128);
    ARG(1) = 0;
    do {
        ARG(3) = *W(ARG(0) + 28);
        *W(ARG(2)) = ARG(3);
        ARG(3) = *B(ARG(0) + 11);
        ARG(1) += 1;
        *B(ARG(2) + 8) = (uint8_t)ARG(3);
        ARG(3) = (uint32_t)S16(ARG(0) + 18);
        c->r[8] = (int32_t)ARG(1) < 32;
        *H(ARG(2) + 4) = (uint16_t)ARG(3);
        ARG(3) = (uint32_t)S16(ARG(0) + 22);
        *H(ARG(2) + 6) = (uint16_t)ARG(3);
        ARG(2) += 0xC;
    } while (c->r[8] != 0);
}

/* (obj): its count at +82 one down if running; then 0x089E0324 (0x10) when its +77 is set, else the
 * byte at 0x09525E00 cleared (0x20 frame). */
SFA_FUNC(089D6EA4, count_82_then_e0324) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    int idle = ARG(1) == 0;
    ARG(1) -= 1;
    if (!idle) *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)S8(ARG(0) + 77);
    int clear = ARG(0) == 0;
    ARG(0) = 0x09520000u;
    if (clear) { *B(0x09525E00u) = 0; frame_out(c); return; }
    ARG(0) = 0x10;
    f_089E0324(c);
    frame_out(c);
}

/* (obj): the routine for its +5 from the table at 0x08AB6E0C, then 0x088215C4 (0x20 frame). */
SFA_FUNC(089DD1E4, steps_6e0c_then_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(2) = 0x08AB6E0Cu;
    ARG(0) = ((uint32_t)*B(c->r[16] + 5) << 2) + ARG(2);
    ARG(2) = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    rt_call_indirect(c, ARG(2));
    ARG(0) = c->r[16];
    f_088215C4(c);
    frame_s0_out(c);
}



void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DA5DC(Cpu *c);
void f_089DC074(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails444(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, rec): unless the rec's +2 is below the obj's +o, +5 one up and 0x089D8C40 (obj, 0); else
 * 0x08821AA8 (0x20 frame). Four copies. */
static void reached_or_8c40(Cpu *c, int o, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = b2; f_08821AA8(c); frame_out_tails444(c); return; }
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[5] = 0;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    c->r[31] = b1; f_089D8C40(c);
    frame_out_tails444(c);
}

/* (obj, x): the next step, 0x089DC074 (obj, its +116), then 0x089DA5DC (obj, x) (s0, s1 kept, 0x20 frame). */
static void next_c074_a5dc(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(1);
    ARG(0) += 1;
    c->r[5] = *B(c->r[16] + 116);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = back; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = back + 0xC; f_089DA5DC(c);
    tail_s0_s1(c);
}

SFA_FUNC(089D526C, reached_80_8c40_b) { reached_or_8c40(c, 80, 0x089D529Cu, 0x089D52B0u); }

SFA_FUNC(089D5528, reached_136_8c40) { reached_or_8c40(c, 136, 0x089D5558u, 0x089D556Cu); }

SFA_FUNC(089D5FE8, reached_80_8c40_c) { reached_or_8c40(c, 80, 0x089D6018u, 0x089D602Cu); }

/* As 0x089D15CC. */
SFA_FUNC(089D511C, unless_below_120_up_b) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
    }
    f_08821AA8(c);
    frame_out_tails444(c);
}

/* (obj): 0x08821044; when its +100 is below zero, +5 one up and +78 = 2; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D5820, f1044_falling_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        ARG(1) = 2;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *B(c->r[16] + 78) = 2;
    }
    ARG(0) = c->r[16];
    f_08821AA8(c);
    frame_s0_out_tails444(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +120, +135 cleared and +5 one up; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4F58, unless_below_120_up_135) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5);
        *B(ARG(0) + 135) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
    }
    f_08821AA8(c);
    frame_out_tails444(c);
}

/* (obj): when +75 is below zero, +5 one up, +98 from +112 and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D5EBC, up_98_then_8c40_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08821AA8(c); frame_out_tails444(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S16(ARG(0) + 112);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = ARG(0) + 0x60;
    *H(ARG(1) + 2) = (uint16_t)ARG(2);
    ARG(1) = 0;
    f_089D8C40(c);
    frame_out_tails444(c);
}

SFA_FUNC(089DA4E4, next_c074_a5dc_b) { next_c074_a5dc(c, 0x089DA514u); }



void f_088219B0(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DA5DC(Cpu *c);
void f_089DBF60(Cpu *c);
void f_089DC074(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void tail_s0_s1_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up, +82 = 4 and 0x089D8C40 (obj, 0);
 * else 0x08821AA8 (0x20 frame). Two copies. */
static void reached_80_82_4(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = b2; f_08821AA8(c); frame_out_tails445(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 4;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 4;
    c->r[5] = 0;
    c->r[31] = b1; f_089D8C40(c);
    frame_out_tails445(c);
}

/* (obj, x): the next step, 0x089DBF60, 0x089DC074 (obj, its +116), then 0x089DA5DC (obj, x) (s0, s1
 * kept, 0x20 frame). Two copies. */
static void next_bf60_c074_a5dc(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = ARG(1);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b; f_089DBF60(c);
    c->r[5] = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; c->r[31] = b + 0xC; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = b + 0x18; f_089DA5DC(c);
    tail_s0_s1_tails445(c);
}

SFA_FUNC(089D5758, reached_80_82_4_a) { reached_80_82_4(c, 0x089D5790u, 0x089D57A4u); }

SFA_FUNC(089D5B6C, reached_80_82_4_b) { reached_80_82_4(c, 0x089D5BA4u, 0x089D5BB8u); }

/* (obj): placed where its owner (+92) was (its owner's +0 minus its +137) frames ago in the owner's
 * trail (+128): facing +11, +28, x +18, y +22. */
SFA_FUNC(089D68A8, obj_from_trail) {
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = (uint32_t)S8(ARG(0) + 137);
    ARG(1) = (uint32_t)S8(ARG(1));
    ARG(3) = *W(ARG(0) + 128);
    ARG(1) = (ARG(1) - ARG(2)) & 0x1F;
    ARG(2) = ARG(1) + ARG(1);
    ARG(1) += ARG(2);
    ARG(1) = ARG(3) + (ARG(1) << 2);
    ARG(2) = (uint32_t)S8(ARG(1) + 8);  *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(2) = *W(ARG(1));                *W(ARG(0) + 28) = ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 4); *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 6); *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

SFA_FUNC(089DA388, next_bf60_c074_a5dc_b) { next_bf60_c074_a5dc(c, 0x089DA3B4u); }

/* (obj): its count at +0x53 (a byte) one down; when below zero, +5 one up and the count back to 0x17;
 * then 0x088219B0 (0x20 frame). */
SFA_FUNC(089DD278, count_53_up_17) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52 + 1;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(2) &= 0x80;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(2) = *B(ARG(0) + 5) + 1u;
        ARG(3) = 0x17;
        *B(ARG(0) + 5) = (uint8_t)ARG(2);
        *B(ARG(1)) = 0x17;
    }
    f_088219B0(c);
    frame_out_tails445(c);
}



void f_08821044(Cpu *c);
void f_08821A64(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CF0A4(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DA5DC(Cpu *c);
void f_089DC074(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and 0x089D8C40 (obj, 0); else
 * 0x08821AA8 (0x20 frame). */
static void reached_120_8c40_0_at(Cpu *c, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out_tails446(c); return; }
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[5] = 0;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    c->r[31] = b_call; f_089D8C40(c);
    frame_out_tails446(c);
}

/* (obj): 0x08821044 and 0x089CF0A4; unless its +78 is set, +5 one up and 0x089D8C40 (obj, 0), else
 * 0x08821AA8 (0x20 frame). Three copies. */
static void f1044_f0a4_unless_78_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0;
        c->r[31] = b_call; f_089D8C40(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08821AA8(c);
    }
    frame_s0_out_tails446(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +123 cleared, +5 one up and 0x089D8C40
 * (obj, k); else 0x08821AA8 (0x20 frame). Two copies. */
static void reached_120_clear_123_at(Cpu *c, uint32_t k, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out_tails446(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    *B(ARG(0) + 123) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = k;
    c->r[31] = b_call; f_089D8C40(c);
    frame_out_tails446(c);
}

/* The end of a set-up with the obj in s0 and an index in s1 (s0, s1 kept, 0x20 frame): +86 from a0's
 * +86 when a1 is 0xA, else from a2's; +164 = 1; then 0x08821A64 (obj, entry s1 of the list the word at
 * 0x09358CF0 points to). Two copies. */
static void tail_86_164_1a64_at(Cpu *c, uint32_t back) {
    c->r[7] = 0xA;
    ARG(0) = c->r[5] != 0xA ? *H(c->r[6] + 86) : *H(ARG(0) + 86);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = 1;
    *W(c->r[16] + 164) = 1;
    ARG(0) = 0x09358BE0u;
    c->r[6] = *W(ARG(0) + 272);
    c->r[5] = c->r[17] << 2;
    c->r[5] = c->r[6] + c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = *W(c->r[5]);
    c->r[31] = back; f_08821A64(c);
    tail_s0_s1_tails446(c);
}

SFA_FUNC(089D5F8C, reached_120_8c40_0_b) { reached_120_8c40_0_at(c, 0x089D5FC8u, 0x089D5FDCu); }

/* (obj): y (+20) by +100, +100 sped by +108; step 2 once y (+22) is 256 or more, else 0x08821AA8 (0x20
 * frame). */
SFA_FUNC(089D55C0, fall_until_256) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = ARG(1);
    ARG(1) = (int32_t)ARG(2) < 256;
    *W(c->r[29] + 16) = c->r[31];
    int above = ARG(1) != 0;
    ARG(1) = 2;
    if (above) { f_08821AA8(c); }
    else *B(ARG(0) + 4) = 2;
    frame_out_tails446(c);
}

SFA_FUNC(089D586C, f1044_f0a4_unless_78) { f1044_f0a4_unless_78_at(c, 0x089D5880u, 0x089D5888u, 0x089D58ACu, 0x089D58BCu); }

SFA_FUNC(089D5C70, f1044_f0a4_unless_78_b) { f1044_f0a4_unless_78_at(c, 0x089D5C84u, 0x089D5C8Cu, 0x089D5CB0u, 0x089D5CC0u); }

SFA_FUNC(089D5E5C, f1044_f0a4_unless_78_c) { f1044_f0a4_unless_78_at(c, 0x089D5E70u, 0x089D5E78u, 0x089D5E9Cu, 0x089D5EACu); }

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up and 0x089D8C40 (obj, +138); else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D5A2C, reached_80_8c40_by_138) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 138) << 24;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24) & 0xFFFF;
    f_089D8C40(c);
    frame_out_tails446(c);
}

/* (obj): its count at +82 one down; once it is below zero, +5 one up, +78 = 2 and 0x089D8C40 (obj, 0);
 * else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D5DBC, count_82_78_2_8c40) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { f_08821AA8(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = 2;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 78) = 2;
    ARG(1) = 0;
    f_089D8C40(c);
    frame_out_tails446(c);
}

/* (obj): its +82 one down; when bit 7 of its +75 is set, +5 one up and 0x089D8C40 (obj, +137); else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D64B8, down_82_by_75_8c40_137) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    if ((int32_t)ARG(2) >= 0) { f_08821AA8(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 137) << 24;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24) & 0xFFFF;
    f_089D8C40(c);
    frame_out_tails446(c);
}

SFA_FUNC(089D672C, reached_120_clear_123_8c40_1b) { reached_120_clear_123_at(c, 0x1B, 0x089D676Cu, 0x089D6780u); }

/* (obj): once y (+22) is above +34, +5 one up, y set to +34, +100 = +32 << 7 and 0x089D8C40 (obj,
 * +138) (0x20 frame). */
SFA_FUNC(089D7698, up_to_34_8c40_by_138) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) = (uint32_t)S16(ARG(0) + 34);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(1);
    if (ARG(2) != 0) {
        ARG(2) = *B(ARG(0) + 5);
        ARG(3) = (uint32_t)S16(ARG(0) + 32);
        ARG(2) += 1;
        c->r[8] = (uint32_t)S8(ARG(0) + 138);
        *B(ARG(0) + 5) = (uint8_t)ARG(2);
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        ARG(1) = ARG(3) << 7;
        ARG(2) = c->r[8] << 24;
        *W(ARG(0) + 100) = ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24) & 0xFFFF;
        f_089D8C40(c);
    }
    frame_out_tails446(c);
}

SFA_FUNC(089DC150, tail_86_164_1a64_b) { tail_86_164_1a64_at(c, 0x089DC194u); }

/* (obj, k): step (+4) one up, +86 = 5, 0x089DC074 (obj, +116), then 0x089DA5DC (obj, k) (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(089DA580, up_86_5_c074_a5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = ARG(1);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(1) = 5;
    ARG(2) = *B(c->r[16] + 116);
    *H(c->r[16] + 86) = 5;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    ARG(1) = ARG(2); f_089DC074(c);
    ARG(0) = c->r[16]; ARG(1) = c->r[17]; f_089DA5DC(c);
    tail_s0_s1_tails446(c);
}



void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails448(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its target x (+112) the half-word for its +126 at 0x08AB67BC; v0 = 1 when there is none (below
 * zero); else heading there (+96 = +104 its way, +11 = 1 when the target is behind it) and v0 = 0. */
SFA_FUNC(089D5618, head_to_target_126) {
    ARG(1) = (uint32_t)S8(ARG(0) + 126);
    ARG(2) = 0x08AB0000u;
    ARG(1) += ARG(1);
    ARG(2) = 0x08AB67BCu;
    ARG(1) += ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1));
    if ((int32_t)ARG(1) < 0) { c->r[2] = 1; return; }
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 112) = (uint16_t)ARG(1);
    ARG(2) = ARG(1) - ARG(2);
    ARG(1) = *W(ARG(0) + 104);
    if ((int32_t)ARG(2) < 0) {
        ARG(1) = 0 - ARG(1);
        *W(ARG(0) + 96) = ARG(1);
        *B(ARG(0) + 11) = 1;
    } else {
        *W(ARG(0) + 96) = ARG(1);
        *B(ARG(0) + 11) = 0;
    }
    c->r[2] = 0;
}

/* (obj): its count at +82 one down; once it is below zero, +5 one up, +96 from +104, +104 cleared, +78
 * = 2 and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D5BC4, count_82_96_from_104_8c40) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { f_08821AA8(c); frame_out_tails448(c); return; }
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = *W(ARG(0) + 104);
    ARG(1) += 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *W(ARG(0) + 96) = ARG(2);
    ARG(1) = 2;
    *W(ARG(0) + 104) = 0;
    *B(ARG(0) + 78) = 2;
    ARG(1) = 0; f_089D8C40(c);
    frame_out_tails448(c);
}

/* (obj): 0x08821AA8; bit 1 of its +77 taken (+74 = 4 when it was set), then +5 one up when bit 3 of +77
 * is set (0x20 frame). */
SFA_FUNC(089D678C, f1aa8_by_77_bits) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821AA8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    ARG(1) = ARG(0) & 2;
    if (ARG(1) != 0) {
        ARG(0) &= 0xFD;
        *B(c->r[16] + 77) = (uint8_t)ARG(0);
        ARG(0) = 4;
        *B(c->r[16] + 74) = 4;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
    }
    ARG(0) &= 8;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails448(c);
}

/* (obj): 0x08821044; once y (+22) reaches +114 (going the way of +100), it is set there, +100 and +108
 * cleared and +5 one up (0x20 frame). */
SFA_FUNC(089DCDB8, f1044_until_y_114) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(2) = *W(c->r[16] + 100);
    ARG(1) = (uint32_t)S16(c->r[16] + 114);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    if ((int32_t)ARG(2) >= 0) ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
    else ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(1);
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails448(c);
}


void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails450(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, +92 = -+96 and 0x089D8C40 (obj,
 * 0x11); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D71FC, reached_120_back_8c40_11) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails450(c); return; }
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = *W(ARG(0) + 96);
    ARG(1) += 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = 0 - ARG(2);
    ARG(2) = ARG(0) + 0x58;
    *W(ARG(2) + 4) = ARG(1);
    ARG(1) = 0x11; f_089D8C40(c);
    frame_out_tails450(c);
}

/* (obj): once y (+22) is above +34, +5 one up, y set to +34, its speeds (+96, +100, +104, +108)
 * cleared, +82 = 60 and 0x089D8C40 (obj, +73) (0x20 frame). */
SFA_FUNC(089D76F0, up_to_34_stop_8c40_by_73) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) = (uint32_t)S16(ARG(0) + 34);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(1);
    if (ARG(2) != 0) {
        ARG(2) = *B(ARG(0) + 5);
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        ARG(1) = ARG(2) + 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *W(ARG(0) + 108) = 0;
        ARG(1) = (uint32_t)S8(ARG(0) + 73);
        *W(ARG(0) + 100) = 0;
        *W(ARG(0) + 104) = 0;
        ARG(1) <<= 24;
        ARG(2) = 0x3C;
        *W(ARG(0) + 96) = 0;
        ARG(1) = (uint32_t)((int32_t)ARG(1) >> 24);
        *H(ARG(0) + 82) = 0x3C;
        ARG(1) &= 0xFFFF;
        f_089D8C40(c);
    }
    frame_out_tails450(c);
}

/* (obj, rec): once the rec's +2 has reached the obj's +118, the handler the table at 0x08AB6D40 holds
 * for its +3, called (obj, rec) (0x20 frame). */
SFA_FUNC(089DC1E0, reached_118_step_by_3) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 118);
    ARG(3) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(3) + 2);
    ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(2);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    if (ARG(2) == 0) {
        ARG(2) = ARG(0);
        ARG(0) = *B(ARG(1) + 3);
        ARG(3) = 0x08AB6D40u;
        ARG(3) = *W((ARG(0) << 2) + ARG(3));
        ARG(0) = ARG(1);
        ARG(1) = ARG(2);
        rt_call_indirect(c, ARG(3));
    }
    frame_out_tails450(c);
}



void f_08821044(Cpu *c);
void f_08821424(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DBEC0(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its count at +82 one down; once below zero, +5 one up, its speeds set (+96 -0x20000, +104 0,
 * +100 0xA0000, +108 -0x3800) and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D57B0, count_82_jump_8c40_0) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { f_08821AA8(c); frame_out_tails451(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = 0xFFFE0000u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *W(ARG(0) + 96) = 0xFFFE0000u;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 0xA0000;
    ARG(2) = 0xFFFFC800u;
    *W(ARG(0) + 100) = 0xA0000;
    *W(ARG(0) + 108) = 0xFFFFC800u;
    ARG(1) = 0; f_089D8C40(c);
    frame_out_tails451(c);
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +120; then +5 one up, +78 = 3 and 0x089D8C40
 * (obj, its +136) (0x20 frame). */
SFA_FUNC(089D5948, wait_120_then_8c40_136) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails451(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 136);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = ARG(2);
    ARG(3) = 3;
    *B(ARG(0) + 78) = 3;
    ARG(1) &= 0xFFFF;
    f_089D8C40(c);
    frame_out_tails451(c);
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +120; then +5 one up, it turns round (+11
 * flipped), +82 = 4 and 0x089D8C40 (obj, 0) (0x20 frame). */
SFA_FUNC(089D5D4C, wait_120_turn_8c40_0) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails451(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = *B(ARG(0) + 11);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) ^ 1;
    ARG(2) = 4;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 4;
    ARG(1) = 0; f_089D8C40(c);
    frame_out_tails451(c);
}

/* (obj): its count at +82 one down; once below zero, +5 one up, +82 from its +138 and 0x089D8C40 (obj,
 * its +80); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D6448, count_82_8c40_80) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { f_08821AA8(c); frame_out_tails451(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 138) << 24;
    ARG(3) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24);
    ARG(2) = ARG(3) << 24;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24) & 0xFFFF;
    f_089D8C40(c);
    frame_out_tails451(c);
}

/* (obj, rec): while the rec's +2 is below its +119, +20 by +100, 0x089DBEC0 and 0x08821424; then its
 * step (+4) one up (0x20 frame). */
SFA_FUNC(089DB714, rise_until_119) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(1) = *W(c->r[16] + 20);
        ARG(2) = *W(c->r[16] + 100);
        ARG(1) += ARG(2);
        *W(c->r[16] + 20) = ARG(1);
        ARG(0) = c->r[16]; f_089DBEC0(c);
        ARG(0) = c->r[16]; f_08821424(c);
    }
    frame_s0_out_tails451(c);
}

/* (obj): 0x08821044; once x (+18) reaches +112 its way (by +96), it is set at (+112, +114), +96 and
 * +104 cleared and +5 one up (0x20 frame). */
SFA_FUNC(089DC84C, f1044_arrive_112_114) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(2) = *W(c->r[16] + 96);
    ARG(1) = (uint32_t)S16(c->r[16] + 112);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if ((int32_t)ARG(2) >= 0) ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
    else ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        *W(c->r[16] + 96) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 114);
        ARG(2) = *B(c->r[16] + 5);
        *W(c->r[16] + 104) = 0;
        *H(c->r[16] + 18) = (uint16_t)ARG(1);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = ARG(2) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails451(c);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), it lands there (+20
 * cleared), +5 one up and 0x089D8C40 (obj, k), else 0x08821AA8; then 0x088215C4 (0x20 frame). Three
 * copies. */
static void f1044_land_8c40_15c4_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b[1]; f_089D8C40(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08821AA8(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_088215C4(c);
    frame_s0_out_tails453(c);
}

SFA_FUNC(089D7030, f1044_land_8c40_0_15c4) {
    static const uint32_t b[4] = { 0x089D7044u, 0x089D7080u, 0x089D7090u, 0x089D7098u };
    f1044_land_8c40_15c4_at(c, 0, b);
}

SFA_FUNC(089D7108, f1044_land_8c40_0_15c4_b) {
    static const uint32_t b[4] = { 0x089D711Cu, 0x089D7158u, 0x089D7168u, 0x089D7170u };
    f1044_land_8c40_15c4_at(c, 0, b);
}

/* (obj): its owner's (+92) count one up (wrapping at 32), then the owner's +128 list entry (12 bytes)
 * for it set from this object: +0 its +28, +4 x (+18), +6 y (+22), +8 facing (+11). */
SFA_FUNC(089D6840, record_trail_entry) {
    ARG(1) = *W(ARG(0) + 92);
    ARG(3) = 0x20;
    ARG(2) = (uint32_t)S8(ARG(1)) + 1;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(1) = ARG(2) << 24;
    ARG(2) = (uint32_t)((int32_t)ARG(1) >> 24);
    ARG(1) = *W(ARG(0) + 92);
    if (ARG(2) == 0x20) { *B(ARG(1)) = 0; ARG(1) = *W(ARG(0) + 92); }
    ARG(1) = (uint32_t)S8(ARG(1));
    ARG(2) = *W(ARG(0) + 128);
    ARG(3) = ARG(1) + ARG(1);
    ARG(1) = (ARG(1) + ARG(3)) << 2;
    ARG(3) = *W(ARG(0) + 28);
    ARG(1) = ARG(2) + ARG(1);
    *W(ARG(1)) = ARG(3);
    ARG(2) = *B(ARG(0) + 11);
    *B(ARG(1) + 8) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(1) + 4) = (uint16_t)ARG(2);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(ARG(1) + 6) = (uint16_t)ARG(0);
}

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), y set to it, +5 one up
 * and 0x089D8C40 (obj, 0x1C), else 0x08821AA8; then 0x088215C4 (0x20 frame). */
SFA_FUNC(089D6DF4, f1044_floor_8c40_1c_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = (uint32_t)S16(c->r[16] + 22);
    ARG(2) = ARG(0) & 0xFFFF;
    ARG(1) &= 0xFFFF;
    ARG(1) = (int32_t)ARG(2) < (int32_t)ARG(1);
    if (ARG(1) == 0) {
        ARG(1) = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = ARG(1) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; ARG(1) = 0x1C; f_089D8C40(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    } else {
        ARG(0) = c->r[16]; f_08821AA8(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    frame_s0_out_tails453(c);
}

/* (obj, rec): while the rec's +2 is below its +119, 0x08821AA8, +13 by +76 (then cleared) and
 * 0x088215C4; then its step (+4) = 2 (0x20 frame). */
SFA_FUNC(089D777C, wait_119_add_76_to_13) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) == 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; frame_s0_out_tails453(c); return; }
    ARG(0) = c->r[16]; f_08821AA8(c);
    ARG(0) = *B(c->r[16] + 13);
    ARG(1) = (uint32_t)S8(c->r[16] + 76);
    *B(c->r[16] + 76) = 0;
    ARG(0) += ARG(1);
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails453(c);
}



void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its count at +82 one down; once below zero, +5 = 2, +82 from its +138 and 0x089D8C40 (obj, its
 * +136); then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D6514, count_82_8c40_136_aa8) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) -= 1;
    c->r[16] = ARG(0);
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 138);
        ARG(1) = 2;
        ARG(2) = (uint32_t)S8(c->r[16] + 136);
        *B(c->r[16] + 5) = 2;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(1) = ARG(2) & 0xFFFF;
        ARG(0) = c->r[16]; f_089D8C40(c);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    frame_s0_out_tails454(c);
}



void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CEFC8(Cpu *c);

static void frame_out_tails456(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): its step (+4) = 2 once the rec's +2 reaches its +119; until then the handler a table
 * holds for its +5, called with (obj, rec) (0x20 frame). Three copies. */
static void until_119_step_5_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[7] = c->r[5];
    c->r[5] = (uint32_t)S16(c->r[7] + 2);
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[6] == 0) { ARG(0) = 2; *B(c->r[5] + 4) = 2; frame_out_tails456(c); return; }
    c->r[6] = ARG(0);
    ARG(0) = *B(c->r[5] + 5);
    c->r[7] = table;
    ARG(0) = (ARG(0) << 2) + c->r[7];
    c->r[7] = *W(ARG(0));
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = back; rt_call_indirect(c, c->r[7]);
    frame_out_tails456(c);
}

SFA_FUNC(089D6B40, until_119_step_5_6884) { until_119_step_5_at(c, 0x08AB6884u, 0x089D6B98u); }

SFA_FUNC(089D6EEC, until_119_step_5_68a4) { until_119_step_5_at(c, 0x08AB68A4u, 0x089D6F44u); }

/* (obj): when its +83 is clear, +13 from +73 and its count at +82 = 3; else the count one down, and
 * once below zero +13 from +138; then 0x089CEFC8 and 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D6174, picture_by_83_82_efc8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x52;
    ARG(1) = (uint32_t)S8(ARG(0) + 1);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(c->r[16] + 73);
        ARG(2) = 3;
        *B(c->r[16] + 13) = (uint8_t)ARG(1);
        *B(ARG(0)) = 3;
    } else {
        ARG(1) = (uint32_t)S8(ARG(0)) - 1;
        ARG(2) = ARG(1) << 24;
        *B(ARG(0)) = (uint8_t)ARG(1);
        ARG(0) = (uint32_t)((int32_t)ARG(2) >> 24);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 138);
            *B(c->r[16] + 13) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_089CEFC8(c);
    ARG(0) = c->r[16]; f_08821AA8(c);
    frame_s0_out_tails456(c);
}

/* (obj, rec): its step (+4) = 2 once the rec's +2 reaches its +119; until then, first +5 = 1 and +14 =
 * 2, later 0x08821AA8, and each time 0x088215C4 (0x20 frame). */
SFA_FUNC(089D732C, until_119_first_14_or_aa8) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) == 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; frame_s0_out_tails456(c); return; }
    ARG(0) = *B(c->r[16] + 5);
    int later = ARG(0) != 0;
    ARG(0) += 1;
    if (!later) {
        ARG(1) = 2;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *B(c->r[16] + 14) = 2;
    } else {
        ARG(0) = c->r[16]; f_08821AA8(c);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails456(c);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): its step (+4) = 2 once the rec's +2 reaches its +119; until then 0x088215C4, the handler
 * the table at 0x08AB68BC holds for its +5, 0x08821044 and 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D75F0, until_119_15c4_step_5_68bc) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) == 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; frame_s0_out_tails457(c); return; }
    ARG(0) = c->r[16]; f_088215C4(c);
    ARG(0) = *B(c->r[16] + 5);
    ARG(1) = 0x08AB68BCu;
    ARG(0) = (ARG(0) << 2) + ARG(1);
    ARG(1) = *W(ARG(0));
    ARG(0) = c->r[16]; rt_call_indirect(c, ARG(1));
    ARG(0) = c->r[16]; f_08821044(c);
    ARG(0) = c->r[16]; f_08821AA8(c);
    frame_s0_out_tails457(c);
}



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);

static void frame_s0_out_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): once the rec's +2 reaches the obj's +120, +5 one up, +82 its +137 and its +128 and +92
 * set to 0x08B0401C and 0x08B04018 (0x08B0419C and 0x08B04019 when its +138 is set) (leaf). */
SFA_FUNC(089D69A0, by_120_set_128_92) {
    ARG(2) = *B(ARG(0) + 120) & 0xFF;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) <<= 16;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = (uint32_t)S8(ARG(0) + 137);
    ARG(1) += 1;
    ARG(2) <<= 24;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24);
    ARG(2) = (uint32_t)S8(ARG(0) + 138);
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    if (ARG(2) != 0) {
        ARG(1) = 0x08B0419Cu;
        *W(ARG(0) + 128) = ARG(1);
        ARG(1) = 0x08B04019u;
        *W(ARG(0) + 92) = ARG(1);
    } else {
        ARG(1) = 0x08B0401Cu;
        *W(ARG(0) + 128) = ARG(1);
        ARG(1) = 0x08B04018u;
        *W(ARG(0) + 92) = ARG(1);
    }
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 = 2; before that +5 one up at its first step,
 * +4 = 2 at its second when bit 7 of its +75 is set, and 0x088219B0 and 0x088215C4 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089DC93C, by_119_step_or_4_2) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) <<= 16;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out_tails459(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 5);
    ARG(1) = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else if (ARG(0) == ARG(1)) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int clear = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (!clear) *B(c->r[16] + 4) = 2;
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails459(c);
}



void f_08821424(Cpu *c);

static void frame_out_tails460(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 one up; before that, at step 0 (+4), y (+22)
 * up by 6 and, below 128, the rec's +160 down by 4, else +5 one up; then 0x08821424 (0x20 frame). */
SFA_FUNC(089DB688, by_119_rise_6_160_1424) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) <<= 16;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(3) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = *B(ARG(0) + 4);
    if (ARG(3) == 0) {
        ARG(1) = ARG(2) + 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        frame_out_tails460(c);
        return;
    }
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S16(ARG(0) + 22) + 6;
        *H(ARG(0) + 22) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)S16(ARG(0) + 22);
        ARG(2) = (int32_t)ARG(2) < 128;
        if (ARG(2) == 0) {
            ARG(1) = *B(ARG(0) + 5) + 1u;
            *B(ARG(0) + 5) = (uint8_t)ARG(1);
        } else {
            ARG(2) = (uint32_t)S16(ARG(1) + 160) - 4;
            *H(ARG(1) + 160) = (uint16_t)ARG(2);
        }
    }
    f_08821424(c);
    frame_out_tails460(c);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 = 2; before that +5 one up at its first step,
 * at its second 0x08821044 and +4 = 2 once y (+22) is below 97, and 0x088219B0 and 0x088215C4 (s0
 * kept, 0x20 frame). */
SFA_FUNC(089DCFAC, by_119_step_1044_or_4_2) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) <<= 16;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out_tails461(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 5);
    ARG(1) = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else if (ARG(0) == ARG(1)) {
        ARG(0) = c->r[16]; f_08821044(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < 97;
        int high = ARG(0) == 0;
        ARG(0) = 2;
        if (!high) *B(c->r[16] + 4) = 2;
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails461(c);
}



void f_08821A64(Cpu *c);

static void frame_out_tails463(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj, k): +86 from the fighter whose +338 matches its +73 (0x092E4338, else 0x092E3EA0, else for
 * +73 10 the first), +164 = 1 and 0x08821A64 (obj, the k'th script of the list at 0x09358CF0) (0x20
 * frame). */
SFA_FUNC(089DD448, look_by_73_1a64_by_k) {
    c->r[29] -= 0x20;
    ARG(3) = ARG(1) & 0xFFFF;
    ARG(1) = 0x092E4338u;
    ARG(2) = (uint32_t)S8(ARG(0) + 73);
    c->r[8] = (uint32_t)S8(ARG(1) + 338);
    *W(c->r[29] + 16) = c->r[31];
    int first = ARG(2) == c->r[8];
    c->r[8] = 0x092E0000u;
    if (first) {
        ARG(1) = *H(ARG(1) + 86);
        *H(ARG(0) + 86) = (uint16_t)ARG(1);
    } else {
        c->r[9] = ARG(2);
        c->r[8] += 0x3EA0;
        ARG(2) = (uint32_t)S8(c->r[8] + 338);
        int second = c->r[9] == ARG(2);
        c->r[9] = 0xA;
        if (second) {
            ARG(1) = *H(c->r[8] + 86);
            *H(ARG(0) + 86) = (uint16_t)ARG(1);
        } else if (ARG(2) != c->r[9]) {
            ARG(1) = *H(c->r[8] + 86);
            *H(ARG(0) + 86) = (uint16_t)ARG(1);
        } else {
            ARG(1) = *H(ARG(1) + 86);
            *H(ARG(0) + 86) = (uint16_t)ARG(1);
        }
    }
    ARG(1) = 1;
    ARG(2) = 0x09358BE0u;
    *W(ARG(0) + 164) = 1;
    ARG(2) = *W(ARG(2) + 272);
    ARG(1) = ARG(3) << 2;
    ARG(1) = ARG(2) + ARG(1);
    ARG(1) = *W(ARG(1)); f_08821A64(c);
    frame_out_tails463(c);
}

/* (obj): its count at +82 one down while set; it rides its owner (+88): facing (+11) the owner's, x (+16)
 * and y (+20) the owner's whole parts plus +112 (its way) and +114 and the pair of words for the count
 * at 0x08AB6E1C (leaf). */
SFA_FUNC(089DD960, ride_owner_by_count_82) {
    ARG(2) = ARG(0) + 0x52;
    ARG(3) = *B(ARG(2));
    ARG(3) <<= 24;
    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 24);
    ARG(1) = *W(ARG(0) + 88);
    if (ARG(3) != 0) {
        ARG(3) -= 1;
        *B(ARG(2)) = (uint8_t)ARG(3);
    }
    ARG(2) = ARG(3) << 1;
    ARG(3) = ARG(2) << 2;
    ARG(2) = 0x08AB6E1Cu;
    c->r[8] = *B(ARG(1) + 11);
    ARG(3) += ARG(2);
    *B(ARG(0) + 11) = (uint8_t)c->r[8];
    ARG(2) = (uint32_t)S16(ARG(0) + 112);
    if (c->r[8] != 0) ARG(2) = 0 - ARG(2);
    c->r[8] = *W(ARG(1) + 16);
    c->r[9] = 0xFFFF0000u;
    c->r[8] &= c->r[9];
    ARG(2) <<= 16;
    c->r[10] = *W(ARG(3));
    ARG(2) = c->r[8] + ARG(2);
    ARG(2) += c->r[10];
    *W(ARG(0) + 16) = ARG(2);
    ARG(1) = *W(ARG(1) + 20);
    ARG(2) = (uint32_t)S16(ARG(0) + 114);
    ARG(1) &= c->r[9];
    ARG(2) <<= 16;
    ARG(3) = *W(ARG(3) + 4);
    ARG(1) += ARG(2);
    ARG(1) += ARG(3);
    *W(ARG(0) + 20) = ARG(1);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CEFC8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, timer): 0x089CEFC8; once the timer's count (+2) reaches its +120, +5 one up, +100 its +96, +108
 * its +104, +92 the negated +96, +73 its +13, +83 cleared, +82 = 4 and 0x089D8C40 (obj, 0) (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(089D60D4, efc8_by_count_120_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(1); f_089CEFC8(c);
    ARG(0) = (uint32_t)((int32_t)((*B(c->r[16] + 120) & 0xFF) << 16) >> 16);
    ARG(1) = (uint32_t)S16(c->r[17] + 2);
    ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        ARG(1) = *W(c->r[16] + 96);
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 104);
        *W(c->r[16] + 100) = ARG(1);
        *W(c->r[16] + 108) = ARG(0);
        ARG(0) = 0 - ARG(1);
        ARG(1) = c->r[16] + 0x58;
        *W(ARG(1) + 4) = ARG(0);
        ARG(0) = *B(c->r[16] + 13);
        ARG(1) = c->r[16] + 0x52;
        *B(c->r[16] + 73) = (uint8_t)ARG(0);
        ARG(0) = ARG(1) + 1;
        *B(ARG(0)) = 0;
        ARG(0) = 4;
        *B(ARG(1)) = 4;
        ARG(0) = c->r[16];
        ARG(1) = 0; f_089D8C40(c);
    }
    tail_s0_s1_tails465(c);
}

/* (obj, timer): step 2 (+4) once the timer's count (+2) reaches the obj's +119; else at +5 clear, before
 * its +120 0x08821AA8 and 0x088215C4, from there +5 = 1; with +5 set, 0x08821044, 0x08821AA8 and
 * 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089D7408, by_count_119_120_1aa8_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(2) = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (uint32_t)((int32_t)((ARG(2) & 0xFF) << 16) >> 16);
    ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out_tails465(c);
        return;
    }
    ARG(1) = *B(c->r[16] + 5);
    if (ARG(1) == 0) {
        ARG(2) = (uint32_t)((int32_t)((*B(c->r[16] + 120) & 0xFF) << 16) >> 16);
        int before = (int32_t)ARG(0) < (int32_t)ARG(2);
        ARG(0) = ARG(1) + 1;
        if (before) {
            ARG(0) = c->r[16]; f_08821AA8(c);
            ARG(0) = c->r[16]; f_088215C4(c);
            frame_s0_out_tails465(c);
            return;
        }
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08821044(c);
    ARG(0) = c->r[16]; f_08821AA8(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails465(c);
}



void f_08821044(Cpu *c);
void f_08822EAC(Cpu *c);

static void frame_s0_out_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): a new object 0x08822EAC (0x50, 7) with its +11, +116, +24, +9, +13, +118, +136, +86 and +148,
 * the position for its +0x52 from the half pairs at 0x08AB6CE0, +119 = 0xFF and +12 = -1 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089DD5C8, spawn_50_at_6ce0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x50;
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 7; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *B(ARG(0) + 11) = *B(c->r[16] + 11);
        *B(ARG(0) + 116) = *B(c->r[16] + 116);
        *H(ARG(0) + 24) = *H(c->r[16] + 24);
        *B(ARG(0) + 9) = *B(c->r[16] + 9);
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        uint32_t p = ((uint32_t)S8(c->r[16] + 0x52) << 2) + 0x08AB6CE0u;
        *H(ARG(0) + 18) = *H(p);
        *H(ARG(0) + 22) = *H(p + 2);
        ARG(2) = 0xFF;
        *B(ARG(0) + 118) = *B(c->r[16] + 118);
        ARG(3) = 0xFFFFFFFFu;
        *B(ARG(0) + 136) = *B(c->r[16] + 136);
        *B(ARG(0) + 119) = 0xFF;
        *B(ARG(0) + 12) = 0xFF;
        *H(ARG(0) + 86) = *H(c->r[16] + 86);
        ARG(1) = *W(c->r[16] + 148);
        *W(ARG(0) + 148) = ARG(1);
    }
    frame_s0_out_tails470(c);
}

/* (obj): 0x08821044; with side speed (+96 plus +104) it stops on reaching its target x (+112) and with
 * up speed (+100 plus +108) on reaching its target y (+114), the way set by the sign of +96 for both;
 * once neither moves +5 goes one up (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089DC6EC, move_to_target_112_114) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; f_08821044(c);
    ARG(0) = *W(c->r[16] + 96);
    ARG(1) = ARG(0) + *W(c->r[16] + 104);
    ARG(2) = ARG(0);
    if (ARG(1) != 0) {
        ARG(1) = (uint32_t)S16(c->r[16] + 112);
        c->r[17] = 1;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)ARG(2) >= 0 ? (int32_t)ARG(0) < (int32_t)ARG(1) : (int32_t)ARG(1) < (int32_t)ARG(0);
        if (ARG(0) == 0) {
            *H(c->r[16] + 18) = (uint16_t)ARG(1);
            *W(c->r[16] + 96) = 0;
            *W(c->r[16] + 104) = 0;
        }
    }
    ARG(0) = *W(c->r[16] + 100);
    ARG(1) = *W(c->r[16] + 108);
    ARG(0) += ARG(1);
    if (ARG(0) != 0) {
        ARG(2) = *W(c->r[16] + 96);
        ARG(1) = (uint32_t)S16(c->r[16] + 114);
        c->r[17] = 1;
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(2) >= 0 ? (int32_t)ARG(0) < (int32_t)ARG(1) : (int32_t)ARG(1) < (int32_t)ARG(0);
        if (ARG(0) == 0) {
            *H(c->r[16] + 22) = (uint16_t)ARG(1);
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = 0;
        }
    }
    if (c->r[17] == 0) *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
    tail_s0_s1_tails470(c);
}



void f_08821368(Cpu *c);
void f_08821A64(Cpu *c);
void f_08822EAC(Cpu *c);
void f_089CCEC0(Cpu *c);

static void tail_s0_s1_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Three copies: a new object 0x08822EAC (0x50, n) with the object's (a0) +11, +116, +24, +9, +13, +118,
 * +136, +86 and +148 and +12 = -1, at the position pair for its +0x52 in the table plus a random 0..31
 * each way by 0x08821368 (s0..s2 kept, 0x20 frame). */
static void spawn_50_jitter_at(Cpu *c, uint32_t n, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x50;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = n; c->r[31] = b[0]; f_08822EAC(c);
    c->r[17] = c->r[2];
    if (c->r[17] != 0) {
        *B(c->r[17] + 11) = *B(c->r[16] + 11);
        *B(c->r[17] + 116) = *B(c->r[16] + 116);
        c->r[5] = c->r[16] + 0x52;
        *H(c->r[17] + 24) = *H(c->r[16] + 24);
        *B(c->r[17] + 9) = *B(c->r[16] + 9);
        *B(c->r[17] + 13) = *B(c->r[16] + 13);
        ARG(0) = (uint32_t)S8(c->r[5]) << 2;
        c->r[5] = table;
        c->r[18] = ARG(0) + c->r[5]; c->r[31] = b[1]; f_08821368(c);
        c->r[5] = c->r[2] & 0x1F;
        ARG(0) = c->r[5] + (uint32_t)S16(c->r[18]);
        c->r[18] += 2;
        *H(c->r[17] + 18) = (uint16_t)ARG(0); c->r[31] = b[2]; f_08821368(c);
        c->r[5] = c->r[2] & 0x1F;
        ARG(0) = c->r[5] + (uint32_t)S16(c->r[18]);
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        *B(c->r[17] + 118) = *B(c->r[16] + 118);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) = (uint32_t)S8(c->r[16] + 136);
        *B(c->r[17] + 12) = 0xFF;
        *B(c->r[17] + 136) = (uint8_t)ARG(0);
        *H(c->r[17] + 86) = *H(c->r[16] + 86);
        ARG(0) = *W(c->r[16] + 148);
        *W(c->r[17] + 148) = ARG(0);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): a jittered 0x50 object of kind 7 from 0x08AB6CA0. */
SFA_FUNC(089DD4E0, spawn_50_jitter_7) {
    static const uint32_t b[3] = { 0x089DD504u, 0x089DD560u, 0x089DD578u };
    spawn_50_jitter_at(c, 7, 0x08AB6CA0u, b);
}

/* (obj): a jittered 0x50 object of kind 0xB from 0x08AB6CC0. */
SFA_FUNC(089DD690, spawn_50_jitter_b) {
    static const uint32_t b[3] = { 0x089DD6B4u, 0x089DD710u, 0x089DD728u };
    spawn_50_jitter_at(c, 0xB, 0x08AB6CC0u, b);
}

/* (obj): a jittered 0x50 object of kind 0x15 from 0x08AB6D00. */
SFA_FUNC(089DD778, spawn_50_jitter_15) {
    static const uint32_t b[3] = { 0x089DD79Cu, 0x089DD7F8u, 0x089DD810u };
    spawn_50_jitter_at(c, 0x15, 0x08AB6D00u, b);
}

/* (obj, entry): the object takes +86 and +171 from the fighter slot (0x092E4338, else 0x092E3EA0) whose
 * look +338 matches its +73 (and 0x089CCEC0 when that look is 0x29; with neither matching its +86 from
 * 0x092E3EA0, or 0x092E4338 when that one's look is 0xA), +164 = 1 and 0x08821A64 (obj, the entry's word
 * in the +272 table of 0x09358BE0) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089DC0A8, take_slot_by_73_1a64) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(1);
    ARG(0) = 0x092E4338u;
    ARG(1) = (uint32_t)S8(c->r[16] + 73);
    ARG(2) = (uint32_t)S8(ARG(0) + 338);
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] &= 0xFFFF;
    if (ARG(1) == ARG(2)) {
        ARG(1) = *H(ARG(0) + 86);
        ARG(2) = 0x29;
        *H(c->r[16] + 86) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S8(ARG(0) + 171);
        *B(c->r[16] + 171) = (uint8_t)ARG(1);
        ARG(0) = (uint32_t)S8(ARG(0) + 338);
        int same = ARG(0) == ARG(2);
        ARG(0) = 1;
        if (same) { ARG(0) = c->r[16]; f_089CCEC0(c); ARG(0) = 1; }
    } else {
        ARG(2) = 0x092E3EA0u;
        ARG(3) = ARG(1);
        ARG(1) = (uint32_t)S8(ARG(2) + 338);
        int same = ARG(3) == ARG(1);
        ARG(3) = 0xA;
        if (same) {
            ARG(0) = *H(ARG(2) + 86);
            ARG(1) = 0x29;
            *H(c->r[16] + 86) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S8(ARG(2) + 171);
            *B(c->r[16] + 171) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(ARG(2) + 338);
            int look29 = ARG(0) == ARG(1);
            ARG(0) = 1;
            if (look29) { ARG(0) = c->r[16]; f_089CCEC0(c); ARG(0) = 1; }
        } else {
            ARG(0) = ARG(1) != ARG(3) ? *H(ARG(2) + 86) : *H(ARG(0) + 86);
            *H(c->r[16] + 86) = (uint16_t)ARG(0);
            ARG(0) = 1;
        }
    }
    *W(c->r[16] + 164) = 1;
    ARG(2) = *W(0x09358BE0u + 272);
    ARG(1) = *W(ARG(2) + (c->r[17] << 2));
    ARG(0) = c->r[16]; f_08821A64(c);
    tail_s0_s1_tails472(c);
}



void f_0881AB28(Cpu *c);
void f_0881B7C8(Cpu *c);
void f_08821368(Cpu *c);
void f_08822EAC(Cpu *c);
void f_089DA5DC(Cpu *c);
void f_089DC074(Cpu *c);

static void tail_s0_s1_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (tail, a0 the step, s0 the player, s1 and s3 the two objects): s1 to state 8 and the step after a0;
 * s3 at step 0 to state 6 and step 1, otherwise (with 0x0951F950's +304) by the player's +308 row of
 * 0x08A07918 (+8): 2 is 0x0881B7C8 with +3 0xFF, others 0x0881AB28 with +3 0xDA (row 0) or 0xFF; then
 * s0..s4 and ra back from +16 and the 0x30 frame gone. */
SFA_FUNC(0881A510, pair_state_tail) {
    *W(c->r[17] + 60) = 8;
    *B(c->r[17] + 131) = 0;
    *B(c->r[17] + 7) = (uint8_t)(ARG(0) + 1);
    ARG(0) = *B(c->r[19] + 7);
    c->r[5] = 6;
    if (ARG(0) == 0) {
        *W(c->r[19] + 60) = c->r[5];
        *B(c->r[19] + 131) = 0;
        *B(c->r[19] + 7) = (uint8_t)(ARG(0) + 1);
    } else if (*B(0x0951F950u + 304) != 0) {
        ARG(0) = *W(c->r[16] + 308);
        c->r[5] = 0x08A07918u;
        if (ARG(0) == 2) {
            *B(c->r[19] + 3) = 0xFF;
            c->r[5] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19];
            f_0881B7C8(c);
        } else {
            *B(c->r[19] + 3) = ARG(0) == 0 ? 0xDA : 0xFF;
            c->r[16] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19]; c->r[5] = c->r[16];
            f_0881AB28(c);
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (object, arg): the next step at +4, the speeds +96 and +100 times 256, +86 5 with +138, 0x089DC074
 * (+116), the place kept at +0x7C, the pushes +104/+108 from the +73 pair of 0x08AB6A68 (of 0x08AB6A88,
 * turned with +137, for look 0x14 without +138); then 0x089DA5DC (object, arg). */
SFA_FUNC(089DA3E0, start_push_by_73) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 4) + 1;
    ARG(3) = *W(ARG(0) + 96);
    c->r[8] = *W(ARG(0) + 100);
    *B(ARG(0) + 4) = (uint8_t)ARG(2);
    *W(ARG(0) + 96) = ARG(3) << 8;
    ARG(2) = c->r[8] << 8;
    ARG(3) = (uint32_t)S8(ARG(0) + 138);
    *W(c->r[29] + 20) = c->r[17];
    *W(ARG(0) + 100) = ARG(2);
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(3) != 0) *H(c->r[17] + 86) = 5;
    ARG(1) = *B(c->r[17] + 116);
    ARG(0) = c->r[17]; f_089DC074(c);
    *W(c->r[17] + 0x7C) = *W(c->r[17] + 16);
    *W(c->r[17] + 0x80) = *W(c->r[17] + 20);
    ARG(0) = (uint32_t)S8(c->r[17] + 73) << 2;
    ARG(1) = ARG(0) + 0x08AB6A68u;
    *W(c->r[17] + 104) = (uint32_t)S16(ARG(1));
    *W(c->r[17] + 108) = (uint32_t)S16(ARG(1) + 2);
    if (*B(c->r[17] + 3) == 0x14 && S8(c->r[17] + 138) == 0) {
        ARG(0) += 0x08AB6A88u;
        *W(c->r[17] + 104) = (uint32_t)S16(ARG(0));
        *W(c->r[17] + 108) = (uint32_t)S16(ARG(0) + 2);
        if (S8(c->r[17] + 137) != 0) {
            *W(c->r[17] + 104) = 0 - *W(c->r[17] + 104);
            *W(c->r[17] + 108) = 0 - *W(c->r[17] + 108);
        }
    }
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    f_089DA5DC(c);
    tail_s0_s1_tails473(c);
}

/* (object): a 0x50 object of kind 0x12 copied from it (facing, +116, +24, +9, +13), placed at the
 * +82 half of 0x08AB6D20 plus a 0x08821368 roll & 31 across and 0x100 up, falling (+100 -0x60000 or
 * -0x40000 by a second roll), with +118, +136, +86 and +148 copied and +12 -1. */
SFA_FUNC(089DD860, spawn_50_spark) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = 0x50; ARG(1) = 0x12;
    f_08822EAC(c);
    c->r[17] = c->r[2];
    if (c->r[17] != 0) {
        *B(c->r[17] + 11) = *B(c->r[16] + 11);
        *B(c->r[17] + 116) = *B(c->r[16] + 116);
        *H(c->r[17] + 24) = *H(c->r[16] + 24);
        *B(c->r[17] + 9) = *B(c->r[16] + 9);
        ARG(0) = *B(c->r[16] + 13);
        *B(c->r[17] + 13) = (uint8_t)ARG(0);
        f_08821368(c);
        ARG(0) = (uint32_t)S16((uint32_t)S8(c->r[16] + 0x52) * 2 + 0x08AB6D20u);
        ARG(1) = c->r[2] & 0x1F;
        ARG(0) += ARG(1);
        ARG(2) = 0x100;
        *H(c->r[17] + 18) = (uint16_t)ARG(0);
        *H(c->r[17] + 22) = 0x100;
        *W(c->r[17] + 96) = 0;
        *W(c->r[17] + 100) = 0;
        *W(c->r[17] + 104) = 0;
        *W(c->r[17] + 108) = 0;
        f_08821368(c);
        *W(c->r[17] + 100) = (c->r[2] & 1) ? 0xFFFA0000u : 0xFFFC0000u;
        *B(c->r[17] + 118) = *B(c->r[16] + 118);
        *B(c->r[17] + 136) = (uint8_t)S8(c->r[16] + 136);
        ARG(1) = 0xFFFFFFFFu;
        *B(c->r[17] + 12) = 0xFF;
        *H(c->r[17] + 86) = *H(c->r[16] + 86);
        ARG(0) = *W(c->r[16] + 148);
        *W(c->r[17] + 148) = ARG(0);
    }
    tail_s0_s1_tails473(c);
}



void f_0881A8E0(Cpu *c);
void f_0881AB28(Cpu *c);
void f_0881B7C8(Cpu *c);

/* (tail, s0 the player, s1 and s3 the two objects): s1 shown (+3 0xFF) and started by 0x0881A8E0 with
 * the player's +308 row of 0x08A07918; then, the same as 0x0881A510 (batch 473), s3 at step 0 to state
 * 6 and step 1, otherwise (with 0x0951F950's +304) by that row's +8: 2 is 0x0881B7C8 with +3 0xFF,
 * others 0x0881AB28 with +3 0xDA (row 0) or 0xFF; then s0..s4 and ra back from +16 and the 0x30 frame
 * gone. */
SFA_FUNC(0881A4D8, pair_start_tail) {
    *B(c->r[17] + 3) = 0xFF;
    c->r[5] = *W(*W(c->r[16] + 308) * 12 + 0x08A07918u);
    ARG(0) = c->r[17];
    f_0881A8E0(c);
    ARG(0) = *B(c->r[19] + 7);
    c->r[5] = 6;
    if (ARG(0) == 0) {
        *W(c->r[19] + 60) = c->r[5];
        *B(c->r[19] + 131) = 0;
        *B(c->r[19] + 7) = (uint8_t)(ARG(0) + 1);
    } else if (*B(0x0951F950u + 304) != 0) {
        ARG(0) = *W(c->r[16] + 308);
        c->r[5] = 0x08A07918u;
        if (ARG(0) == 2) {
            *B(c->r[19] + 3) = 0xFF;
            c->r[5] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19];
            f_0881B7C8(c);
        } else {
            *B(c->r[19] + 3) = ARG(0) == 0 ? 0xDA : 0xFF;
            c->r[16] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19]; c->r[5] = c->r[16];
            f_0881AB28(c);
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_08822EAC(Cpu *c);

/* (object, count): until the count's +2 reaches its +119 step 2 at +4; once (+5) past its +120 four
 * 0x49 objects of kind 0x28 (+88 the object, +86 5, look from +24, +118/+119, +120 the index / 2, +12
 * -1, +128 the count's +276 halves, +13 from +138, +116 from +137, facing); then 0x08821044, 0x08821AA8
 * and 0x088215C4 (s0..s4 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089D74B8, spawn_four_49) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(2) = (uint32_t)(int32_t)(int16_t)(*B(c->r[16] + 119) & 0xFF);
    ARG(0) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (int32_t)ARG(0) < (int32_t)ARG(2);
    for (int k = 1; k < 5; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 36) = c->r[31];
    if (ARG(2) == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
    } else {
        c->r[20] = *B(c->r[16] + 5);
        if (c->r[20] == 0) {
            ARG(2) = (uint32_t)(int32_t)(int16_t)(*B(c->r[16] + 120) & 0xFF);
            int early = (int32_t)ARG(0) < (int32_t)ARG(2);
            ARG(0) = c->r[20] + 1;
            if (!early) {
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                c->r[20] = *W(ARG(1) + 276);
                c->r[19] = 0;
                c->r[18] = 5;
                c->r[17] = 0xFFFFFFFFu;
                do {
                    ARG(0) = 0x49; ARG(1) = 0x28;
                    f_08822EAC(c);
                    ARG(0) = c->r[2];
                    if (ARG(0) != 0) {
                        *W(ARG(0) + 88) = c->r[16];
                        *H(ARG(0) + 86) = (uint16_t)c->r[18];
                        ARG(1) = *H(c->r[16] + 24);
                        *B(ARG(0) + 9) = 0;
                        *H(ARG(0) + 24) = (uint16_t)ARG(1);
                        *B(ARG(0) + 118) = *B(c->r[16] + 118);
                        ARG(2) = (uint32_t)((int32_t)c->r[19] >> 1);
                        *B(ARG(0) + 120) = (uint8_t)ARG(2);
                        *B(ARG(0) + 119) = *B(c->r[16] + 119);
                        *B(ARG(0) + 12) = (uint8_t)c->r[17];
                        *W(ARG(0) + 128) = c->r[20];
                        *B(ARG(0) + 13) = (uint8_t)S8(c->r[16] + 138);
                        *W(ARG(0) + 148) = 0;
                        *B(ARG(0) + 116) = (uint8_t)S8(c->r[16] + 137);
                        ARG(1) = *B(c->r[16] + 11);
                        *B(ARG(0) + 11) = (uint8_t)ARG(1);
                    }
                    c->r[19] += 1;
                    c->r[20] += 2;
                } while ((int32_t)c->r[19] < 4);
            }
        }
        ARG(0) = c->r[16]; f_08821044(c);
        ARG(0) = c->r[16]; f_08821AA8(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_0880A3C4(Cpu *c);
void f_08819498(Cpu *c);
void f_0881A8E0(Cpu *c);
void f_0881AB28(Cpu *c);
void f_0881B7C8(Cpu *c);
void f_089E0CF4(Cpu *c);
void f_089E0EA4(Cpu *c);
void f_089E1618(Cpu *c);

/* (tail, a0 the step, s0 the player, s1..s3 the three objects): s2 at the step after a0 with +60 0; s1
 * at step 0 to state 8 and step 1, otherwise (with 0x0951F950) its look: 0x7A by 0x08819498 for the
 * player's +308 row 0, else 0xFF by 0x0881A8E0 with the row's word of 0x08A07918; then s3 as 0x0881A510
 * (batch 473): at step 0 state 6 and step 1, otherwise (with +304 of 0x0951F950) by the row's +8:
 * 0x0881B7C8 for row 2, else 0x0881AB28 (+3 0xDA for row 0, else 0xFF); then s0..s4 and ra back from +16
 * and the 0x30 frame gone. */
SFA_FUNC(0881A48C, three_objects_tail) {
    *W(c->r[18] + 60) = 0;
    *B(c->r[18] + 7) = (uint8_t)(ARG(0) + 1);
    ARG(0) = *B(c->r[17] + 7);
    c->r[5] = 8;
    if (ARG(0) == 0) {
        *W(c->r[17] + 60) = c->r[5];
        *B(c->r[17] + 131) = 0;
        *B(c->r[17] + 7) = (uint8_t)(ARG(0) + 1);
    } else if (*B(0x0951F950u) != 0) {
        if (*W(c->r[16] + 308) == 0) {
            *B(c->r[17] + 3) = 0x7A;
            ARG(0) = c->r[17]; f_08819498(c);
        } else {
            *B(c->r[17] + 3) = 0xFF;
            c->r[5] = *W(*W(c->r[16] + 308) * 12 + 0x08A07918u);
            ARG(0) = c->r[17]; f_0881A8E0(c);
        }
    }
    ARG(0) = *B(c->r[19] + 7);
    c->r[5] = 6;
    if (ARG(0) == 0) {
        *W(c->r[19] + 60) = c->r[5];
        *B(c->r[19] + 131) = 0;
        *B(c->r[19] + 7) = (uint8_t)(ARG(0) + 1);
    } else if (*B(0x0951F950u + 304) != 0) {
        ARG(0) = *W(c->r[16] + 308);
        c->r[5] = 0x08A07918u;
        if (ARG(0) == 2) {
            *B(c->r[19] + 3) = 0xFF;
            c->r[5] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19];
            f_0881B7C8(c);
        } else {
            *B(c->r[19] + 3) = ARG(0) == 0 ? 0xDA : 0xFF;
            c->r[16] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19]; c->r[5] = c->r[16];
            f_0881AB28(c);
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (): the gauge strip: the quad list at 0x08B014DC (the corners 0x08B014EC, the colours 0x08B014FC from
 * the grey +23620 of 0x08E70000 tripled, the texture box 0x08B0150C, 4 corners) and the texture by the
 * +23634 entry of 0x08A054D0 (0x089E0CF4), 0xD0 at 0x08B0155C; then for the 0x092E88A0 object (started
 * on its first +7 step; drawn with bit 2 of +123) the scroll (+16 - +8) / +128 of 0x092E5F78 negated
 * into its +28, and four 256-wide quads (textures from 0x08A08AC8, 0x089E0EA4 each) from the object's
 * place scaled by the screen's +23016 / +23020 factors and the +23044 / +23052 centre, each drawn by
 * 0x089E1618 (0x80000060) with 0x0880A3C4 (1, 4) (f20 / f22 / f24, s0..s7, fp and ra kept, 0x50 frame). */
SFA_FUNC(0881A614, gauge_strip_quads) {
    c->r[29] -= 0x50;
    *W(c->r[29] + 60) = c->r[30];
    c->r[30] = 0x08B00000u;
    *W(c->r[29] + 44) = c->r[20];
    *W(c->r[29] + 56) = c->r[23];
    c->r[23] = 0x08B00000u;
    c->r[20] = 0x08B014ECu;
    *W(0x08B014DCu) = c->r[20];
    ARG(1) = 0x08B00000u;
    *W(c->r[29] + 40) = c->r[19];
    c->r[23] = 0x08B014DCu;
    ARG(2) = 0x08B014FCu;
    c->r[19] = 0x08B0150Cu;
    *W(c->r[23] + 4) = ARG(2);
    *W(c->r[23] + 8) = c->r[19];
    ARG(3) = (uint32_t)S16(0x08E75C44u);
    ARG(0) = 4;
    *W(c->r[23] + 12) = 4;
    ARG(0) = ARG(3) + (ARG(3) << 8) + (ARG(3) << 16) - 0x01000000u;
    ARG(3) <<= 16;
    *W(ARG(2) + 12) = ARG(0);
    *W(ARG(2) + 8) = ARG(0);
    ARG(3) = *H(0x08E75C52u);
    *W(ARG(2) + 4) = ARG(0);
    ARG(2) = ARG(3) << 2;
    ARG(3) = 0x08A054D0u;
    *W(ARG(1) + 5372) = ARG(0);
    ARG(0) = ARG(2) + ARG(3);
    *W(c->r[29] + 16) = c->f[20];
    *W(c->r[29] + 20) = c->f[22];
    *W(c->r[29] + 24) = c->f[24];
    *W(c->r[29] + 28) = c->r[16];
    *W(c->r[29] + 32) = c->r[17];
    *W(c->r[29] + 36) = c->r[18];
    *W(c->r[29] + 48) = c->r[21];
    *W(c->r[29] + 52) = c->r[22];
    *W(c->r[29] + 64) = c->r[31];
    ARG(0) = *W(ARG(0));
    f_089E0CF4(c);
    ARG(0) = 0xD0;
    ARG(1) = 0x08B00000u;
    *W(0x08B0155Cu) = 0xD0;
    ARG(0) = 0x092E88A0u;
    ARG(1) = *B(ARG(0) + 7);
    int first = ARG(1) == 0;
    ARG(1) += 1;
    if (first) {
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    } else if ((ARG(1) = *B(ARG(0) + 123) & 2) != 0) {
        ARG(1) = *W(ARG(0) + 16);
        ARG(2) = *W(ARG(0) + 8);
        ARG(3) = 0x092E5F78u;
        ARG(1) -= ARG(2);
        ARG(2) = (uint32_t)S16(ARG(3) + 128);
        DIV(c, ARG(1), ARG(2));
        c->r[21] = 0x08E70000u;
        ARG(1) = 0x08E70000u;
        c->f[22] = *W(c->r[21] + 23016);
        c->f[12] = *W(ARG(1) + 23044);
        ARG(1) = 0x3F000000u;
        c->f[13] = ARG(1);
        ARG(1) = 0x08E70000u;
        c->f[14] = *W(ARG(1) + 23052);
        FSET(c, 20, FS(c, 12) + FS(c, 13));
        c->f[15] = *W(ARG(1) + 23020);
        ARG(1) = 0x43800000u;
        c->f[24] = ARG(1);
        c->r[9] = 0x43700000u;
        FSET(c, 13, FS(c, 14) + FS(c, 13));
        c->f[12] = c->r[9];
        FSET(c, 12, FS(c, 15) * FS(c, 12));
        c->r[8] = 0x08B00000u;
        ARG(2) = 0x100;
        c->r[9] = 0x10;
        c->r[18] = 0x08A08AC8u;
        c->r[22] = 0x80000060u;
        ARG(1) = 0 - c->lo;
        *W(ARG(3) + 28) = ARG(1);
        ARG(3) = (uint32_t)S16(ARG(0) + 18);
        ARG(0) = (uint32_t)S16(ARG(0) + 22);
        c->f[14] = ARG(3);
        c->f[16] = ARG(0);
        FSET(c, 16, (float)(int32_t)c->f[16]);
        ARG(0) = ARG(1) << 8;
        FSET(c, 14, (float)(int32_t)c->f[14]);
        ARG(1) <<= 4;
        ARG(0) = (uint32_t)((int32_t)(ARG(0) - ARG(1)) >> 16);
        FSET(c, 15, FS(c, 16) * FS(c, 15));
        *H(c->r[19] + 12) = 0;
        FSET(c, 14, FS(c, 14) * FS(c, 22));
        *H(c->r[8] + 5388) = 0;
        *H(c->r[19] + 8) = (uint16_t)ARG(2);
        c->f[16] = ARG(0);
        FSET(c, 16, (float)(int32_t)c->f[16]);
        *H(c->r[19] + 4) = (uint16_t)ARG(2);
        FSET(c, 13, FS(c, 13) + FS(c, 15));
        *H(c->r[19] + 6) = (uint16_t)c->r[9];
        c->f[14] ^= 0x80000000u;
        *H(c->r[19] + 2) = (uint16_t)c->r[9];
        FSET(c, 20, FS(c, 20) + FS(c, 14));
        *H(c->r[19] + 14) = (uint16_t)ARG(2);
        FSET(c, 22, FS(c, 16) * FS(c, 22));
        *H(c->r[19] + 10) = (uint16_t)ARG(2);
        FSET(c, 12, FS(c, 13) + FS(c, 12));
        c->f[17] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
        c->r[19] = 0;
        c->f[15] = (uint32_t)CVT_TRUNC(c, FS(c, 20));
        FSET(c, 14, FS(c, 20) + FS(c, 22));
        c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
        ARG(0) = c->f[17];
        *H(c->r[20] + 6) = (uint16_t)ARG(0);
        c->r[17] = c->f[15];
        c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
        *H(c->r[20] + 2) = (uint16_t)ARG(0);
        ARG(0) = c->f[12];
        *H(c->r[20] + 14) = (uint16_t)ARG(0);
        *H(c->r[20] + 10) = (uint16_t)ARG(0);
        c->r[16] = c->f[14];
        do {
            ARG(0) = *W(c->r[18]);
            f_089E0EA4(c);
            c->f[12] = *W(c->r[21] + 23016);
            FSET(c, 12, FS(c, 12) * FS(c, 24));
            *H(c->r[30] + 5356) = (uint16_t)c->r[17];
            *H(c->r[20] + 12) = (uint16_t)c->r[16];
            ARG(0) = 1;
            FSET(c, 20, FS(c, 20) + FS(c, 12));
            ARG(1) = 4;
            FSET(c, 13, FS(c, 20) + FS(c, 22));
            c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 20));
            c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
            c->r[17] = c->f[14];
            *H(c->r[20] + 4) = (uint16_t)c->r[17];
            c->r[16] = c->f[13];
            *H(c->r[20] + 8) = (uint16_t)c->r[16];
            f_0880A3C4(c);
            c->f[12] = c->r[2];
            ARG(0) = c->r[23];
            FSET(c, 12, (float)(int32_t)c->f[12]);
            ARG(1) = 4; ARG(2) = c->r[22];
            f_089E1618(c);
            c->r[19] += 1;
            ARG(0) = (int32_t)c->r[19] < 4;
            c->r[18] += 4;
        } while (ARG(0) != 0);
    }
    c->f[20] = *W(c->r[29] + 16);
    c->f[22] = *W(c->r[29] + 20);
    c->f[24] = *W(c->r[29] + 24);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 28 + 4 * k);
    c->r[30] = *W(c->r[29] + 60);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}



void f_089DBF60(Cpu *c);
void f_089DC0A8(Cpu *c);
void f_089DC488(Cpu *c);

/* (obj): +38 / +82 cleared, the state (+4) on and 0x089DC488. */
SFA_FUNC(089DC3C4, restart_dc488) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 4);
    *H(ARG(0) + 38) = 0;
    ARG(2) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 0;
    f_089DC488(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its state (+4) on, 0x089DBF60, then 0x089DC0A8 with its +116. */
SFA_FUNC(089DA534, step_bf60_c0a8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(1) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(1);
    f_089DBF60(c);
    ARG(1) = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; f_089DC0A8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_089D6800(Cpu *c);
void f_089DD414(Cpu *c);

/* The state (+5) on, +128 / +92 pointed at the record pair at rec (+0x184 apart), its byte cleared
 * and 0x089D6800. */
static void start_on_rec(Cpu *c, uint32_t lo, uint32_t rec, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5) + 1;
    c->r[6] = 0x08B00000u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] + lo;
    *W(ARG(0) + 128) = c->r[5];
    c->r[5] = 0x08B00000u;
    c->r[6] = c->r[5] + rec;
    *W(ARG(0) + 92) = c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *B(c->r[5] + rec) = 0;
    c->r[31] = back; f_089D6800(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): started on the record at 0x08B04018 (+128 0x08B0401C). */
SFA_FUNC(089D66EC, start_on_4018) { start_on_rec(c, 0x401C, 0x4018, 0x089D6720u); }

/* (obj): started on the record at 0x08B04019 (+128 0x08B0419C). */
SFA_FUNC(089D6AA4, start_on_4019) { start_on_rec(c, 0x419C, 0x4019, 0x089D6AD8u); }

/* (obj): the state (+4) on, +82 21 (26 with +78) and 0x089DD414 with 0x7E. */
SFA_FUNC(089DC448, step4_dd414) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 0x15;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) ARG(1) = 0x1A;
    ARG(2) = ARG(0) + 0x52;
    *B(ARG(2)) = (uint8_t)ARG(1);
    ARG(1) = 0x7E; f_089DD414(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);
void f_089DD960(Cpu *c);

/* (obj): the state (+5) on, +83 5, 0x089DD960 and moved (0x088219B0). */
SFA_FUNC(089DD22C, step5_d960_move) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5) + 1;
    ARG(1) = c->r[16] + 0x52;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = 5;
    ARG(1) += 1;
    *B(ARG(1)) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_089DD960(c);
    ARG(0) = c->r[16]; f_088219B0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089DD960 and moved, or once the owner is gone the state (+4) on with +5 cleared. */
SFA_FUNC(089DD378, d960_or_step4) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)ARG(1) < 0) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 5) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; f_089DD960(c);
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044, +78 3, 0x089CF024 and 0x089CF0A4, then drawn on odd frames (0x08E75910's +32
 * bit 0). */
SFA_FUNC(089DD188, steps_draw_odd) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = 3;
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_089CF024(c);
    ARG(0) = c->r[16]; f_089CF0A4(c);
    ARG(0) = 0x08E75910u;
    ARG(0) = *B(ARG(0) + 32) & 1;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088215C4(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CF024(Cpu *c);
void f_089D8BF8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DC488(Cpu *c);
void f_089DD414(Cpu *c);

/* (obj): 0x08821044 and 0x089CF024; without +78 the state (+5) on and 0x089D8C40 (obj, 0), else
 * 0x08821AA8. */
SFA_FUNC(089D56F8, steps_step5_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = c->r[16]; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(1) = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(1);
        ARG(1) = 0; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): once the owner is gone (+75 negative) the state (+5) on, 0x089D8BF8 and 0x089D8C40 (obj,
 * 0), else 0x08821AA8; then drawn. */
SFA_FUNC(089D70A8, gone_8bf8_draw) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(1);
        f_089D8BF8(c);
        ARG(0) = c->r[16];
        ARG(1) = 0; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; f_08821AA8(c); }
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, arg): the state (+4) on, +38 / +14 cleared, 0x089DD414 (obj, +116) and 0x089DC488 (obj,
 * arg). */
SFA_FUNC(089DC3F0, step4_d414_c488) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = c->r[5];
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[5] = *B(c->r[16] + 116);
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 14) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_089DD414(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; f_089DC488(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8EEC(Cpu *c);
void f_089D903C(Cpu *c);
void f_089D9864(Cpu *c);
void f_089DC488(Cpu *c);
void f_089DD3E0(Cpu *c);
void f_089DD448(Cpu *c);
void f_089E0324(Cpu *c);

/* With +77 set: the state (+5) on, 0x089E0324 (0x11) and 0x089D903C (obj, a1, a2, +138); then
 * 0x08821AA8. */
static void on77_d903c(Cpu *c, uint32_t a1, uint32_t a2, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = 0x11;
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[31] = b1; f_089E0324(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 138);
        ARG(0) = c->r[16];
        c->r[5] <<= 24;
        c->r[7] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        c->r[5] = a1;
        c->r[6] = a2; c->r[31] = b2; f_089D903C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, arg): the state (+4) on, +38 / +14 cleared, 0x089DD3E0, 0x089DD448 (obj, +116) and
 * 0x089DC488 (obj, arg). */
SFA_FUNC(089DC364, step4_d3e0_d448) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *H(c->r[16] + 38) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(1);
    *B(c->r[16] + 14) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_089DD3E0(c);
    ARG(1) = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; f_089DD448(c);
    ARG(0) = c->r[16];
    ARG(1) = c->r[17]; f_089DC488(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): on +77, 0x089D903C (10, 0x58). */
SFA_FUNC(089D4FE0, on77_d903c_a) { on77_d903c(c, 0xA, 0x58, 0x089D500Cu, 0x089D502Cu, 0x089D5034u); }

/* (obj): on +77, 0x089D903C (0, 0x5C). */
SFA_FUNC(089D62C8, on77_d903c_b) { on77_d903c(c, 0, 0x5C, 0x089D62F4u, 0x089D6314u, 0x089D631Cu); }

/* (obj): its +82 counter (0..3) stepped; at 0 0x089D9864 (obj, random facing, +138). */
SFA_FUNC(089D6608, counter4_9864) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82) + 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) &= 3;
    c->r[16] = ARG(0);
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        f_08821368(c);
        ARG(1) = c->r[2] & 1;
        ARG(2) = (uint32_t)S8(c->r[16] + 138);
        ARG(1) ^= 1;
        ARG(0) = c->r[16]; f_089D9864(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the counter's +2 reaches its +119: 0x08821AA8, 0x089D8EEC and drawn; then
 * step 2 (+4). */
SFA_FUNC(089D73A4, until_count_draw) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) != 0) {
        ARG(0) = c->r[16]; f_08821AA8(c);
        ARG(0) = c->r[16]; f_089D8EEC(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821AA8(Cpu *c);
void f_089CF024(Cpu *c);
void f_089D8C40(Cpu *c);

/* x (+16) moved by the speed (+96), 0x089CF024, then without +78 the state (+5) on and 0x089D8C40
 * (obj, look), else 0x08821AA8. */
static void move_cf024_look(Cpu *c, uint32_t look, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    c->r[31] = b1; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = look; c->r[31] = b2; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b3; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): moved, then look 0. */
SFA_FUNC(089D5204, move_look_0_c) { move_cf024_look(c, 0, 0x089D5228u, 0x089D524Cu, 0x089D525Cu); }

/* (obj): moved, then look 0. */
SFA_FUNC(089D5B04, move_look_0_d) { move_cf024_look(c, 0, 0x089D5B28u, 0x089D5B4Cu, 0x089D5B5Cu); }


void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DC488(Cpu *c);
void f_089DD3E0(Cpu *c);
void f_089DD414(Cpu *c);

/* 0x08821044, 0x089CF024 and 0x089CF0A4; without +78 the state (+5) on and 0x089D8C40 (obj, the
 * look byte at +at), else 0x08821AA8. */
static void steps_look_by(Cpu *c, uint32_t at, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4, uint32_t b5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_089CF024(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + at);
        ARG(0) += 1;
        c->r[5] <<= 24;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b4; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b5; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): steps, then the look from +137. */
SFA_FUNC(089D59B8, steps_look_137) { steps_look_by(c, 137, 0x089D59CCu, 0x089D59D4u, 0x089D59DCu, 0x089D5A0Cu, 0x089D5A1Cu); }

/* (obj, arg): the state (+4) on, +38 / +14 / +148 cleared, +86 5, 0x089DD3E0, 0x089DD414 (obj,
 * +116) and 0x089DC488 (obj, arg). */
SFA_FUNC(089DC2F8, step4_d3e0_d414) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *H(c->r[16] + 38) = 0;
    ARG(0) = 5;
    *B(c->r[16] + 14) = 0;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(1);
    *W(c->r[16] + 148) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_089DD3E0(c);
    ARG(1) = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; f_089DD414(c);
    ARG(0) = c->r[16];
    ARG(1) = c->r[17]; f_089DC488(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): moved and 0x089CF024; without +78 the state (+5) on, x set to +112 and 0x089D8C40 (obj,
 * 0), else 0x08821AA8. */
SFA_FUNC(089D5338, move_snap_x_look0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(1) = *W(c->r[16] + 16);
    ARG(2) = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) += ARG(2);
    *W(c->r[16] + 16) = ARG(1);
    f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        ARG(1) = (uint32_t)S16(c->r[16] + 112);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(1);
        ARG(0) = c->r[16];
        ARG(1) = 0; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_089CEF6C(Cpu *c);
void f_089D71FC(Cpu *c);

static void until_count(Cpu *c, void (*first)(Cpu *), uint32_t b1, void (*next)(Cpu *), uint32_t b2,
                        uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        int on = c->r[5] != 0;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        if (on) { c->r[31] = b2; next(c); }
        else { c->r[31] = b1; first(c); }
        ARG(0) = c->r[16]; c->r[31] = b3; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, 0x089D71FC then 0x089CEF6C. */
SFA_FUNC(089D7180, until_count_71fc) { until_count(c, f_089D71FC, 0x089D71C4u, f_089CEF6C, 0x089D71D4u, 0x089D71DCu); }



void f_088215C4(Cpu *c);
void f_089D6840(Cpu *c);
void f_089DC544(Cpu *c);
void f_089DC6EC(Cpu *c);

/* (obj, counter): until the count, the step's (+5) handler from the table (obj, counter), then mid
 * and 0x088215C4; then the state (+4) 2. */
static void until_table(Cpu *c, uint32_t table, uint32_t bi, void (*mid)(Cpu *), uint32_t bm,
                        uint32_t be) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = ARG(0);
        ARG(0) = (*B(c->r[16] + 5) << 2) + table;
        c->r[6] = table;
        c->r[6] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = bi; rt_call_indirect(c, c->r[6]);
        ARG(0) = c->r[16]; c->r[31] = bm; mid(c);
        ARG(0) = c->r[16]; c->r[31] = be; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, a at step 0 or b at step 1 (obj, counter), then 0x088215C4;
 * then the state (+4) 2. */
static void until_step2(Cpu *c, void (*a)(Cpu *), uint32_t ba, void (*b)(Cpu *), uint32_t bb,
                        uint32_t be) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = 1;
        if (c->r[5] == 0) { c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[31] = ba; a(c); }
        else {
            int one = c->r[5] == c->r[6];
            c->r[5] = ARG(0);
            if (one) { ARG(0) = c->r[16]; c->r[31] = bb; b(c); }
        }
        ARG(0) = c->r[16]; c->r[31] = be; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089D6668, until_table_6868) { until_table(c, 0x08AB6868u, 0x089D66BCu, f_089D6840, 0x089D66C4u, 0x089D66CCu); }

SFA_FUNC(089D6A20, until_table_6878) { until_table(c, 0x08AB6878u, 0x089D6A74u, f_089D6840, 0x089D6A7Cu, 0x089D6A84u); }

SFA_FUNC(089DC8B4, until_step2_c544) { until_step2(c, f_089DC544, 0x089DC8FCu, f_089DC6EC, 0x089DC914u, 0x089DC91Cu); }


void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D5618(Cpu *c);
void f_089D6D00(Cpu *c);
void f_089D6EA4(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089D9864(Cpu *c);
void f_089DC544(Cpu *c);
void f_089DC84C(Cpu *c);

/* As until_step2, with 0x08821AA8 before 0x088215C4. */
static void until_step2_aa8(Cpu *c, void (*a)(Cpu *), uint32_t ba, void (*b)(Cpu *), uint32_t bb,
                            uint32_t bm, uint32_t be) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = 1;
        if (c->r[5] == 0) { c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[31] = ba; a(c); }
        else {
            int one = c->r[5] == c->r[6];
            c->r[5] = ARG(0);
            if (one) { ARG(0) = c->r[16]; c->r[31] = bb; b(c); }
        }
        ARG(0) = c->r[16]; c->r[31] = bm; f_08821AA8(c);
        ARG(0) = c->r[16]; c->r[31] = be; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): once the count reaches +80 the step (+5) on, +126 cleared, +78 set and
 * 0x089D8C40 (0), the step 5 when 0x089D5618 is set; before then 0x08821AA8. */
SFA_FUNC(089D53A8, at_count_8c40) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08821AA8(c); }
    else {
        ARG(0) = *B(c->r[16] + 5);
        ARG(1) = 1;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *B(c->r[16] + 126) = 0;
        *B(c->r[16] + 78) = (uint8_t)ARG(1);
        ARG(0) = c->r[16]; f_089D5618(c);
        int set = c->r[2] != 0;
        ARG(0) = 5;
        if (set) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            ARG(1) = 0; f_089D8C40(c);
        } else {
            ARG(0) = c->r[16];
            ARG(1) = 0; f_089D8C40(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): 0x08821AA8; with +77 negative 0x089D6D00 (obj, counter); else (with +77 and +76
 * set: +76 cleared, +82 5 and 0x089D9864 (0)) 0x089D6EA4 and, with +77 still set, 0x088215C4. */
SFA_FUNC(089D6C68, step_6ea4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1);
    f_08821AA8(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[17];
        ARG(1) = c->r[16]; f_089D6D00(c);
    } else {
        if ((int32_t)ARG(0) > 0) {
            ARG(0) = (uint32_t)S8(c->r[17] + 76);
            if (ARG(0) != 0) {
                *B(c->r[17] + 76) = 0;
                ARG(0) = 5;
                ARG(2) = (uint32_t)S8(c->r[17] + 138);
                *H(c->r[17] + 82) = (uint16_t)ARG(0);
                ARG(0) = c->r[17];
                ARG(1) = 0; f_089D9864(c);
            }
        }
        ARG(0) = c->r[17]; f_089D6EA4(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 77);
        if (ARG(0) != 0) { ARG(0) = c->r[17]; f_088215C4(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(089DC7BC, until_step2_c84c) { until_step2_aa8(c, f_089DC544, 0x089DC804u, f_089DC84C, 0x089DC81Cu, 0x089DC824u, 0x089DC82Cu); }



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_089D72FC(Cpu *c);
void f_089D7324(Cpu *c);
void f_089DC544(Cpu *c);

/* (obj, counter): until the count, step 0 goes to 1; at 1 0x089D72FC, later 0x089D7324 (obj,
 * counter); then 0x088215C4; at the count the state (+4) 2. */
SFA_FUNC(089D7268, until_step_72fc) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = ARG(1);
    if (ARG(2) != 0) {
        ARG(1) = *B(c->r[16] + 5);
        ARG(2) = 1;
        if (ARG(1) == 0) {
            ARG(0) = ARG(1) + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
        } else {
            int one = ARG(1) == ARG(2);
            ARG(1) = ARG(0);
            ARG(0) = c->r[16];
            if (one) { f_089D72FC(c); }
            else { f_089D7324(c); }
        }
        ARG(0) = c->r[16]; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, step 0 0x089DC544 (obj, counter), at step 1 the state (+4) 2
 * once +75 is negative; then 0x088219B0 and 0x088215C4; at the count the state 2. */
SFA_FUNC(089DCBD8, until_step_c544_75) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = ARG(1);
    if (ARG(2) != 0) {
        ARG(1) = *B(c->r[16] + 5);
        if (ARG(1) == 0) {
            ARG(1) = ARG(0);
            ARG(0) = c->r[16]; f_089DC544(c);
        } else {
            ARG(0) = 1;
            if (ARG(1) == ARG(0)) {
                ARG(0) = (uint32_t)S8(c->r[16] + 75);
                int neg = (int32_t)ARG(0) < 0;
                ARG(0) = 2;
                if (neg) *B(c->r[16] + 4) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CF024(Cpu *c);
void f_089D5618(Cpu *c);
void f_089D68A8(Cpu *c);
void f_089D69A0(Cpu *c);
void f_089D8C40(Cpu *c);

/* (obj): x moved by its speed, 0x089CF024; on landing the step (+5) and +126 on and 0x089D8C40 (0),
 * the step 5 when 0x089D5618 is set, else +82 from +138; else 0x08821AA8. */
SFA_FUNC(089D5438, land_bounce_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(1) = *W(c->r[16] + 16);
    ARG(2) = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) += ARG(2);
    *W(c->r[16] + 16) = ARG(1);
    f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08821AA8(c); }
    else {
        ARG(0) = *B(c->r[16] + 5);
        ARG(1) = (uint32_t)S8(c->r[16] + 126);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = ARG(1) + 1;
        *B(c->r[16] + 126) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_089D5618(c);
        int set = c->r[2] != 0;
        ARG(0) = 5;
        if (!set) {
            ARG(1) = (uint32_t)S8(c->r[16] + 138);
            ARG(0) = c->r[16];
            *H(c->r[16] + 82) = (uint16_t)ARG(1);
            ARG(1) = 0; f_089D8C40(c);
        } else {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            ARG(1) = 0; f_089D8C40(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, step 0 0x089D69A0 (obj, counter); step 1 the +82 wait then step
 * 2; later 0x089D68A8 and 0x088215C4; at the count the state (+4) 2. */
SFA_FUNC(089D68F4, until_wait_69a0) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = ARG(1);
    if (ARG(2) != 0) {
        ARG(1) = *B(c->r[16] + 5);
        if (ARG(1) == 0) {
            ARG(1) = ARG(0);
            ARG(0) = c->r[16]; f_089D69A0(c);
        } else {
            ARG(0) = 1;
            if (ARG(1) == ARG(0)) {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                ARG(2) = ARG(0) << 16;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
                int wait = (int32_t)ARG(0) >= 0;
                ARG(0) = ARG(1) + 1;
                if (!wait) *B(c->r[16] + 5) = (uint8_t)ARG(0);
            } else {
                ARG(0) = c->r[16]; f_089D68A8(c);
                ARG(0) = c->r[16]; f_088215C4(c);
            }
        }
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8EF4(Cpu *c);
void f_089DD414(Cpu *c);
void f_089DD960(Cpu *c);

/* (obj, counter): until the count, first (step 0) step 1 and 0x089D8EF4 (obj, counter), later once
 * the +82 wait runs out the same; then 0x08821AA8 and 0x088215C4; at the count the state (+4) 2. */
SFA_FUNC(089D4E30, until_wait_8ef4) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = ARG(1);
    if (ARG(2) != 0) {
        ARG(1) = *B(c->r[16] + 5);
        ARG(2) = ARG(0);
        if (ARG(1) == 0) {
            ARG(0) = ARG(1) + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            ARG(1) = ARG(2); f_089D8EF4(c);
        } else {
            ARG(1) = (uint32_t)S16(c->r[16] + 82) - 1;
            ARG(2) = ARG(1) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(1);
            ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
            int wait = (int32_t)ARG(1) >= 0;
            ARG(1) = ARG(0);
            if (!wait) { ARG(0) = c->r[16]; f_089D8EF4(c); }
        }
        ARG(0) = c->r[16]; f_08821AA8(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +83 timer: when it runs out, airborne the state (+4) on, else the step (+5) on and
 * 0x089DD414 (0x7F); while it lasts 0x089DD960 with +82 or +78 set, else 0x088219B0. */
SFA_FUNC(089DD2C8, timer83_dd414) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = ARG(1) + 1;
    ARG(3) = (uint32_t)S8(ARG(2)) - 1;
    *B(ARG(2)) = (uint8_t)ARG(3);
    ARG(2) = ARG(3) & 0x80;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(1) != 0) {
            ARG(1) = *B(ARG(0) + 4);
            *B(ARG(0) + 5) = 0;
            ARG(1) += 1;
            *B(ARG(0) + 4) = (uint8_t)ARG(1);
        } else {
            ARG(2) = *B(ARG(0) + 5);
            ARG(1) = 0x7F;
            ARG(2) += 1;
            *B(ARG(0) + 5) = (uint8_t)ARG(2);
            f_089DD414(c);
        }
    } else {
        ARG(1) = *B(ARG(1));
        ARG(1) = (uint32_t)((int32_t)(ARG(1) << 24) >> 24);
        int go = ARG(1) != 0;
        if (!go) { ARG(1) = (uint32_t)S8(ARG(0) + 78); go = ARG(1) != 0; }
        if (go) { f_089DD960(c); }
        else { f_088219B0(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);
void f_089DC488(Cpu *c);
void f_089DC544(Cpu *c);
void f_089DC6EC(Cpu *c);
void f_089DD3E0(Cpu *c);
void f_089DD414(Cpu *c);
void f_089DD4E0(Cpu *c);
void f_089DD690(Cpu *c);
void f_089DD778(Cpu *c);
void f_089DD860(Cpu *c);

/* (obj, counter): until the +119 count, step 0 goes to 1 (+82 cleared); at step 1 the +83 frame
 * count runs to n, then fn and the +82 step on (mod 8); at the count the state (+4) 2. */
static void step_cycle(Cpu *c, uint32_t n, void (*fn)(Cpu *), uint32_t bf) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    int run = c->r[5] != 0;
    c->r[5] = 2;
    if (!run) *B(ARG(0) + 4) = (uint8_t)c->r[5];
    else {
        c->r[5] = *B(ARG(0) + 5);
        c->r[6] = 1;
        if (c->r[5] == 0) {
            c->r[5] += 1;
            *H(ARG(0) + 82) = 0;
            *B(ARG(0) + 5) = (uint8_t)c->r[5];
        } else {
            int one = c->r[5] == c->r[6];
            c->r[17] = ARG(0) + 0x52;
            if (one) {
                c->r[16] = c->r[17] + 1;
                c->r[5] = (uint32_t)S8(c->r[16]) + 1;
                c->r[6] = n;
                c->r[7] = c->r[5] << 24;
                *B(c->r[16]) = (uint8_t)c->r[5];
                c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
                if (c->r[5] == c->r[6]) {
                    c->r[31] = bf; fn(c);
                    ARG(0) = ((uint32_t)S8(c->r[17]) + 1) & 7;
                    *B(c->r[17]) = (uint8_t)ARG(0);
                    *B(c->r[16]) = 0;
                }
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, step 0 0x089DC544, step 1 0x089DC6EC (obj, counter); later, unless
 * +3 is 5, the state (+4) 2 once +75 is negative; 0x088219B0 and 0x088215C4; at the count state 2. */
SFA_FUNC(089DC634, until_step_c6ec) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = ARG(1);
    if (ARG(2) != 0) {
        ARG(1) = *B(c->r[16] + 5);
        ARG(2) = 1;
        if (ARG(1) == 0) { ARG(1) = ARG(0); ARG(0) = c->r[16]; f_089DC544(c); }
        else {
            int one = ARG(1) == ARG(2);
            ARG(1) = ARG(0);
            if (one) { ARG(0) = c->r[16]; f_089DC6EC(c); }
            else {
                ARG(0) = *B(c->r[16] + 3);
                ARG(1) = 5;
                if (ARG(0) != ARG(1)) {
                    ARG(0) = (uint32_t)S8(c->r[16] + 75);
                    int pos = (int32_t)ARG(0) >= 0;
                    ARG(0) = 2;
                    if (!pos) *B(c->r[16] + 4) = (uint8_t)ARG(0);
                }
            }
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089DC9C8, step_cycle_d4e0) { step_cycle(c, 0xC, f_089DD4E0, 0x089DCA48u); }

SFA_FUNC(089DCA78, step_cycle_d690_14) { step_cycle(c, 0x14, f_089DD690, 0x089DCAF8u); }

/* (obj, arg): the state (+4) on, +38 / +14 cleared, 0x089DD3E0, 0x089DD414 (+116); with +3 14 and
 * +137 set the character (+86) from the side matching +73 and +164 1; then 0x089DC488 (obj, arg). */
SFA_FUNC(089DC244, setup_char_c488) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *B(c->r[17] + 4) + 1;
    *B(c->r[17] + 4) = (uint8_t)ARG(0);
    *H(c->r[17] + 38) = 0;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(1);
    *B(c->r[17] + 14) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[17]; f_089DD3E0(c);
    ARG(1) = *B(c->r[17] + 116);
    ARG(0) = c->r[17]; f_089DD414(c);
    ARG(0) = *B(c->r[17] + 3);
    ARG(1) = 0xE;
    int fourteen = ARG(0) == ARG(1);
    ARG(0) = c->r[17];
    if (fourteen) {
        ARG(0) = (uint32_t)S8(c->r[17] + 137);
        int set = ARG(0) != 0;
        ARG(0) = c->r[17];
        if (set) {
            ARG(1) = (uint32_t)S8(c->r[17] + 73);
            ARG(0) = 0x092E3EA0u;
            ARG(2) = (uint32_t)S8(ARG(0) + 338);
            if (ARG(1) != ARG(2)) ARG(0) = 0x092E4338u;
            ARG(0) = *H(ARG(0) + 86);
            *H(c->r[17] + 86) = (uint16_t)ARG(0);
            ARG(0) = 1;
            *W(c->r[17] + 164) = ARG(0);
            ARG(0) = c->r[17];
        }
    }
    ARG(1) = c->r[16]; f_089DC488(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044, +78 3, 0x089CF024, 0x089CF0A4; landed the step (+5) on; airborne it shakes by 8
 * (both axes with +3 set) by 0x08E75930's low bit. */
SFA_FUNC(089DC578, shake_or_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = 3;
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_089CF024(c);
    ARG(0) = c->r[16]; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    int land = ARG(0) == 0;
    ARG(0) = 0x08E70000u;
    if (land) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else {
        ARG(2) = *B(c->r[16] + 3);
        ARG(0) += 0x5910;
        ARG(1) = *B(ARG(0) + 32);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        int both = ARG(2) != 0;
        ARG(1) &= 1;
        if (both) {
            ARG(2) = ARG(1);
            ARG(1) = (uint32_t)S16(c->r[16] + 18);
            if (ARG(2) != 0) { ARG(1) += 0xFFFFFFF8u; ARG(0) += 0xFFFFFFF8u; }
            else { ARG(1) += 8; ARG(0) += 8; }
            *H(c->r[16] + 18) = (uint16_t)ARG(1);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
        } else {
            if (ARG(1) == 0) ARG(0) += 8;
            else ARG(0) += 0xFFFFFFF8u;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089DCB28, step_cycle_d690_c) { step_cycle(c, 0xC, f_089DD690, 0x089DCBA8u); }

SFA_FUNC(089DCE4C, step_cycle_d778) { step_cycle(c, 0x10, f_089DD778, 0x089DCECCu); }

SFA_FUNC(089DCEFC, step_cycle_d860) { step_cycle(c, 0x1E, f_089DD860, 0x089DCF7Cu); }



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089D8D40(Cpu *c);
void f_089DC544(Cpu *c);

/* (obj): unless its parent (+88) has +135 set it hops (step on, +1 set, colour +138, x 2, +100 8.5,
 * y -0x3000, floor at y), 0x089D8C40 (0) and 0x088215C4; else 0x089D8D40 (obj, parent), +1 from the
 * parent's and with it 0x088215C4. */
SFA_FUNC(089D6F74, hop_or_follow) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 135);
    *W(c->r[29] + 24) = c->r[31];
    int follow = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (follow) {
        ARG(1) = c->r[17]; f_089D8D40(c);
        ARG(0) = *B(c->r[17] + 1);
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[17] + 1);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088215C4(c); }
    } else {
        ARG(0) = *B(c->r[16] + 5);
        ARG(1) = 1;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 138);
        *B(c->r[16] + 1) = (uint8_t)ARG(1);
        *B(c->r[16] + 13) = (uint8_t)ARG(0);
        ARG(0) = 0x20000;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x88000;
        *W(c->r[16] + 100) = ARG(0);
        ARG(1) = 0xFFFFD000u;
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 108) = ARG(1);
        *H(c->r[16] + 132) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        ARG(1) = 0; f_089D8C40(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, step 0 0x089DC544 (obj, counter), step 1 drifting (x +1,
 * y +1/2) until +75 goes negative (then state 2); 0x088219B0 and 0x088215C4; at the count state 2. */
SFA_FUNC(089DD044, until_drift) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = ARG(1);
    if (ARG(2) != 0) {
        ARG(1) = *B(c->r[16] + 5);
        if (ARG(1) == 0) {
            ARG(1) = ARG(0);
            ARG(0) = c->r[16]; f_089DC544(c);
        } else {
            ARG(0) = 1;
            if (ARG(1) == ARG(0)) {
                ARG(0) = *W(c->r[16] + 16);
                ARG(1) = 0x10000;
                ARG(2) = *W(c->r[16] + 20);
                ARG(0) += ARG(1);
                ARG(1) = 0x8000;
                *W(c->r[16] + 16) = ARG(0);
                ARG(0) = ARG(2) + ARG(1);
                ARG(1) = (uint32_t)S8(c->r[16] + 75);
                *W(c->r[16] + 20) = ARG(0);
                if ((int32_t)ARG(1) < 0) {
                    ARG(0) = 2;
                    *B(c->r[16] + 4) = (uint8_t)ARG(0);
                }
            }
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_089DD5C8(Cpu *c);

/* (obj, counter): until the +119 count, step 0 to 1 (+82 cleared); at step 1 the +83 count runs to
 * 8 (then step 2), on odd counts 0x089DD5C8 and the +82 step on (mod 8); at the count the state (+4)
 * 2. */
SFA_FUNC(089DCC70, step_blink_d5c8) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    int run = ARG(1) != 0;
    ARG(1) = 2;
    if (!run) *B(ARG(0) + 4) = (uint8_t)ARG(1);
    else {
        ARG(1) = *B(ARG(0) + 5);
        ARG(2) = 1;
        if (ARG(1) == 0) {
            ARG(1) += 1;
            *H(ARG(0) + 82) = 0;
            *B(ARG(0) + 5) = (uint8_t)ARG(1);
        } else {
            int one = ARG(1) == ARG(2);
            c->r[17] = ARG(0) + 0x52;
            if (one) {
                c->r[16] = c->r[17] + 1;
                ARG(1) = (uint32_t)S8(c->r[16]) + 1;
                ARG(2) = 8;
                ARG(3) = ARG(1) << 24;
                *B(c->r[16]) = (uint8_t)ARG(1);
                ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
                if (ARG(1) == ARG(2)) {
                    ARG(1) = *B(ARG(0) + 5) + 1;
                    *B(ARG(0) + 5) = (uint8_t)ARG(1);
                } else {
                    ARG(1) = *B(c->r[17] + 1) & 1;
                    if (ARG(1) != 0) {
                        f_089DD5C8(c);
                        ARG(0) = ((uint32_t)S8(c->r[17]) + 1) & 7;
                        *B(c->r[17]) = (uint8_t)ARG(0);
                        *B(c->r[16]) = 0;
                    }
                }
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_089D6C68(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x, p): p's +2 under x's +136 runs 0x089D6C68 (x, p); else the part +5 on, +1 1 and
 * 0x088215C4. */
SFA_FUNC(089D6D70, limit136_or_next) {
    uint32_t x = ARG(0), p = ARG(1);
    int under = S16(p + 2) < S8(x + 136);
    if (under) {
        ARG(2) = p; ARG(0) = x; ARG(1) = p;
        ra20_pick(c, 0, f_089D6C68, 0x089D6DCCu, f_089D6C68, 0x089D6DCCu);
        return;
    }
    ARG(1) = x;
    *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
    ARG(2) = 1;
    *B(x + 1) = 1;
    ARG(0) = x;
    ra20_pick(c, 0, f_088215C4, 0x089D6DB0u, f_088215C4, 0x089D6DB0u);
}



void f_088215C4(Cpu *c);
void f_089D6608(Cpu *c);
void f_089D6C68(Cpu *c);
void f_089E0324(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it with the part +5 set
 * 0x089D6608, else the 0x089E0324 sound (0x10), +82 cleared and the part on. */
SFA_FUNC(089D6588, limit119_sound) {
    uint32_t x = ARG(0), p = ARG(1);
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = 2; frame_x_out(c); return; }
    ARG(1) = p;
    if (*B(x + 5) != 0) call_x(c, x, f_089D6608, 0x089D65E8u);
    else {
        ARG(0) = 0x10; f_089E0324(c);
        uint32_t s = *B(x + 5);
        *H(x + 82) = 0;
        *B(x + 5) = (uint8_t)(s + 1);
    }
    frame_x_out(c);
}

/* (x, p): p's +2 under x's +120 runs 0x089D6C68 (x, p); else the part on, the 0x089E0324 sound
 * (0x10), +1 1 and 0x088215C4. */
SFA_FUNC(089D6BF0, limit120_sound) {
    uint32_t x = ARG(0), p = ARG(1);
    int under = S16(p + 2) < (int32_t)*B(x + 120);
    frame_x_in(c);
    ARG(0) = p;
    if (under) { ARG(1) = p; call_x(c, x, f_089D6C68, 0x089D6C58u); frame_x_out(c); return; }
    ARG(1) = *B(x + 5) + 1;
    ARG(0) = 0x10;
    *B(x + 5) = (uint8_t)ARG(1);
    f_089E0324(c);
    *B(x + 1) = 1;
    call_x(c, x, f_088215C4, 0x089D6C44u);
    frame_x_out(c);
}



void f_088215C4(Cpu *c);
void f_089D6BF0(Cpu *c);
void f_089DC544(Cpu *c);
void f_089DC578(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails545(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails545(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails545(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): the part +5 on, +1 0, +135 -1, +82 5, then 0x089D6BF0. */
SFA_FUNC(089D6BB8, part_on_then_6bf0) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 5) = (uint8_t)(*B(ARG(0) + 5) + 1);
    ARG(3) = 0xFFFFFFFFu;
    *B(ARG(0) + 1) = 0;
    ARG(2) = 5;
    *B(ARG(0) + 135) = 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 5;
    f_089D6BF0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it the part 0 0x089DC544, part
 * 1 0x089DC578 (x, p), then 0x088215C4. */
SFA_FUNC(089DC4BC, limit119_parts_b) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in_tails545(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = 2; frame_x_out_tails545(c); return; }
    uint32_t part = *B(x + 5);
    c->r[5] = p;
    c->r[6] = 1;
    if (part == 0) call_x_tails545(c, x, f_089DC544, 0x089DC504u);
    else if (part == 1) call_x_tails545(c, x, f_089DC578, 0x089DC51Cu);
    call_x_tails545(c, x, f_088215C4, 0x089DC524u);
    frame_x_out_tails545(c);
}



void f_089DC544(Cpu *c);
void f_089DD188(Cpu *c);

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it the part 0 0x089DC544, part 1
 * 0x089DD188 (x, p). */
SFA_FUNC(089DD0FC, limit119_parts_c) {
    uint32_t x = ARG(0), p = ARG(1);
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = x;
    ARG(0) = p;
    if (!under) {
        *B(x + 4) = 2;
    } else {
        uint32_t part = *B(x + 5);
        ARG(3) = 1;
        ARG(2) = p;
        if (part == 0) { ARG(0) = x; ARG(1) = p; f_089DC544(c); }
        else if (part == 1) { ARG(0) = x; ARG(1) = p; f_089DD188(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088233BC(Cpu *c);

/* (object): set up from its numbers: +68 to +136 and +4; the top four bits of +66 to +103 (unless 15)
   with +70 - +76 to +126 - +132. +104 ends 0xFF. */
SFA_FUNC(089DFC40, setup_from_66) {
    gaddr o = ARG(0);
    uint16_t v = *H(o + 68);
    uint32_t k = ((uint32_t)(int32_t)S16(o + 66) & 0xF000) >> 12;
    *H(o + 136) = v;
    *H(o + 4) = v;
    if (k != 15) {
        *B(o + 103) = (uint8_t)k;
        *H(o + 126) = *H(o + 70);
        *H(o + 128) = *H(o + 72);
        *H(o + 130) = *H(o + 74);
        *H(o + 132) = *H(o + 76);
    }
    *B(o + 104) = 0xFF;
}

/* (object): kind 4 turns +28 round and moves +10 by it; then, if its parent (+124) is at step 2, it is
   hidden (+93) and freed. */
SFA_FUNC(089DDB68, turn_then_free_with_parent) {
    gaddr o = ARG(0);
    uint32_t k = *B(o + 92);
    if (k == 0) return;
    gaddr p = *W(o + 124);
    if (k == 4) {
        *H(o + 28) = (uint16_t)(-S16(o + 28));
        *H(o + 10) = (uint16_t)(S16(o + 10) - S16(o + 28));
    }
    if (p == 0 || *B(p + 4) != 2) return;
    *B(o + 93) = 0;
    ARG(0) = o; ARG(1) = 2; ARG(2) = 2;
    f_088233BC(c);
}


#include "../object/step.h"

void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

/* The 0x20 frame these routines keep (the return address at +16, s0 at +16 / ra at +20 when s0 is kept). */
static void frame_out_shapes442(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj, rec): when the rec's +h has reached the obj's +o (a byte, signed when s8), the obj's +fld
 * one up and f1 (obj, k); otherwise f2 (obj). */
static void reached_or(Cpu *c, int s8, int o, int h, int fld, uint32_t k,
                       GuestFn f1, uint32_t b1, GuestFn f2, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[6] = s8 ? (uint32_t)S8(ARG(0) + o) : *B(ARG(0) + o);
    c->r[5] = (uint32_t)S16(ARG(1) + h);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b2; f2(c); frame_out_shapes442(c); return; }
    c->r[6] = *B(ARG(0) + fld) + 1u;
    c->r[5] = k;
    *B(ARG(0) + fld) = (uint8_t)c->r[6];
    c->r[31] = b1; f1(c);
    frame_out_shapes442(c);
}

SFA_FUNC(089D626C, reached_089D626C) { reached_or(c, 0, 120, 2, 5, 0x19u, f_089D8C40, 0x089D62A8u, f_08821AA8, 0x089D62BCu); }

SFA_FUNC(089D6AE4, reached_089D6AE4) { reached_or(c, 0, 120, 2, 5, 0x19u, f_089D8C40, 0x089D6B20u, f_08821AA8, 0x089D6B34u); }



void f_0880B6CC(Cpu *c);
void f_08837690(Cpu *c);

/* (record): the step 0x08AB76BC[+4]; unless +4 is then 5, object list 1 and the end of the frame. */
SFA_FUNC(089DEB88, step_76bc_then_frame) {
    gaddr r = ARG(0), s16 = c->r[16];
    uint32_t fn = *W(0x08AB76BCu + (uint32_t)*H(r + 4) * 4);
    c->r[16] = r;
    ARG(2) = fn;
    rt_call_indirect(c, fn);
    uint32_t k = *H(r + 4);
    ARG(0) = k; ARG(1) = 5;
    if (k != 5) {
        f_08837690(c);
        f_0880B6CC(c);
    }
    c->r[16] = s16;
}



SFA_FUNC(089DC488, step_089DC488) { run_step(c, *B(ARG(0) + 3), 0x08AB6DA0u, 6, 0x089DC4B0u); }


/* (record): its +68 into +2. */
SFA_FUNC(089DFC08, copy_68_to_2) { gaddr r = ARG(0); *H(r + 2) = (uint16_t)S16(r + 68); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_089DA8C4(Cpu *c);

static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

static uint8_t inc8(gaddr a) { uint8_t v = (uint8_t)(*B(a) + 1); *B(a) = v; return v; }

/* (object, record): unless the record's +2 is below +120, +5 on and 0x089DA8C4 (object, record). */
SFA_FUNC(089DA86C, step_on_5_by_120) {
    gaddr o = ARG(0), r = ARG(1);
    int32_t lim = *B(o + 120);
    if (S16(r + 2) < lim) return;
    inc8(o + 5);
    WRAP20(0x089DA8B8u, f_089DA8C4);
}



#define WRAP10(back, fn) wrap_tiny2(c, 0x10, 0, back, fn)

void f_088231C8(Cpu *c);
void f_089E00CC(Cpu *c);
void f_089E0144(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot` (+16 in a 0x20
   frame, +0 in a 0x10 one), as the original wrappers do; the callee gets every argument register as
   it came in, and `back` as its return address. */
static void wrap_tiny2(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

SFA_FUNC(089D77EC, call_088231C8_y) { WRAP20(0x089D77FCu, f_088231C8); }

SFA_FUNC(089E00B0, call_089E00CC) { WRAP10(0x089E00C0u, f_089E00CC); }

SFA_FUNC(089E0128, call_089E0144) { WRAP10(0x089E0138u, f_089E0144); }

