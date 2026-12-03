/* The boot screen: the save messages hidden (0.60.0: the version, which used to be drawn where they
 * were, is in the top right corner on every boot screen: src/platform/bootscreen.c).
 *
 * Before the MODE MENU the game auto-loads the system data on a screen of its own (0x0888BFBC,
 * decompiled in src/core/task/title.c, which runs bootmsg_load_screen around it: SFA_FUNC_WRAPPED;
 * a0 the game state, +2 its step):
 *   1  "Auto-loading SYSTEM DATA... Please do not turn off the PSP..." set up
 *   3  60 frames, then the load (0x08816BBC)      4  "Auto-load completed." (sysdata.c cuts it short)
 *   6  the fade out, the message still drawn
 *   (2 waits for a button and 5 asks a question when the load failed: both are shown as they are)
 *
 * The messages are pictures, not text: each is a compressed bitmap of its lines (memory_u.pac's
 * data 0x2000000), shown by two objects of kind 0x88 that step 1 makes. On the message steps those
 * objects are switched off, and the project's version (A3MX_VERSION_SCREEN: "V0.46.1", or a
 * nightly's "V0.46.1-NIGHTLY.20261106") is drawn where the message was: centred, white, in the
 * game's small font (font 0, as the copyright under it and EX. SETTING's version).
 *
 * The drawing is done by bootmsg_objects, around the game's first object list (0x08837690,
 * src/core/object/lists.c, wrapped), which runs every frame: during the load (step 3) the screen
 * itself isn't called for about 12 frames at a time, but the frames are still drawn. It does
 * nothing anywhere else: only while the boot screen is on a message step, and only if that screen
 * ran in the last second.
 *
 * Until 0.46.1 the message steps were held off screen instead (rt_hold_display), so the screen took
 * no time; now it shows for about a second, with the version. */
#include "rt.h"
#include "version.h"
#include "ext_features.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define MSG_OBJS   0x09513EB0u              /* objects (08822EAC), 32 x 0xC0, downwards: +0 on, +2 kind */
#define MSG_OBJ_SZ 0xC0u
#define MSG_KIND   0x88u                    /* the boot screen's message pictures (step 1 makes two) */

static int in_message;                      /* the boot screen is on a message step */
static uint64_t seen_at;                    /* when the boot screen last ran (rt_vblank_count) */
uint64_t rt_vblank_count(void);

static int message_only(uint32_t step) { return step == 1 || step == 3 || step == 4 || step == 6; }

static void messages_off(void) {
    for (uint32_t k = 0; k < 32; k++) {
        uint32_t o = MSG_OBJS - MSG_OBJ_SZ * k;
        if (RB(o) && RB(o + 2) == MSG_KIND) WB(o, 0);
    }
}

/* The save warning (0.266.0; every start since 0.280.0, Dan: "it should replace the NOW LOADING"): in
 * place of the boot's NOW LOADING..., what the save icon means, in yellow, with the icon pulsing to its
 * left (saves.c, drawn over the frame: overlay.h), for two seconds (bootmsg_now_loading, below).
 * Skipped with Boot to the MODE MENU (Dan), and not in test runs (--frames), whose timings it would
 * move, unless A3MX_SAVE_NOTICE is set. (a3mx.cfg's save_notice_seen is still written, no longer read
 * here.) */
void f_0880A6CC(Cpu *c);                    /* text: a0 string, a1 font, a2 x, a3 y, t0 colour */
extern int rt_save_notice_seen;             /* saves.c, a3mx.cfg (settings.c) */
extern long rt_max_frames;                  /* kernel.c: --frames */
void saves_show_loading(void);              /* saves.c */
void saves_icon_place(float x, float y, float size, float alpha, int frames);
void saves_show_end(void);
const char *translations_text_of(const char *english);   /* translations.c (the English when it is off) */
static const char *const notice_lines[] = {
    "THE GAME IS LOADING OR SAVING",
    "WHEN YOU SEE THIS ICON",
};
#define NOTICE_N   (int)(sizeof notice_lines / sizeof *notice_lines)
#define NOTICE_Y   0x68                     /* where NOW LOADING... was (task.c), one line every 12 */
#define NOTICE_COLOUR 3                     /* font 0's yellow: a warning, not an error (Dan) */
#define LOADING_TEXT 0x089FD0F0u            /* NOW LOADING... (task.c draws it on screens 0 - 4) */
#define ICON_GAP   6                        /* between the icon and the text, on the 480 x 272 screen */
#define ICON_H     28.0f
#define FADE_LEVEL 0x08E75B9Cu              /* float (fade.c) */
static uint32_t notice_str[NOTICE_N];
static int notice_on;                       /* this start shows it */
static uint8_t loading_first;               /* NOW LOADING...'s first letter, while it is made empty */
static void notice_draw(Cpu *c) {
    int widest = 0;
    for (int i = 0; i < NOTICE_N; i++) {
        if (!notice_str[i]) {
            size_t n = strlen(notice_lines[i]) + 1;
            notice_str[i] = rt_alloc((uint32_t)n, 1, 16, "save notice");
            if (!notice_str[i]) return;
            memcpy(HOST(notice_str[i]), notice_lines[i], n);
        }
        int len = (int)strlen(notice_lines[i]), tr = (int)strlen(translations_text_of(notice_lines[i]));
        if (tr > widest) widest = tr;
        uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
        c->r[4] = notice_str[i]; c->r[5] = 0; c->r[6] = (uint32_t)(192 - 4 * len); c->r[7] = (uint32_t)(NOTICE_Y + 12 * i); c->r[8] = NOTICE_COLOUR;
        f_0880A6CC(c);                      /* (translations.c puts it in the language, centred as the English) */
        memcpy(c->r, keep, sizeof keep);
    }
    /* the icon left of the widest line, level with the two lines (the 2D library's 384 x 224 is the
       screen's 480 x 272 scaled: 1.25 across, 272 / 224 down) */
    float left = (192.0f - 4.0f * (float)widest) * 1.25f;
    float mid = ((float)NOTICE_Y + 12.0f * (float)NOTICE_N / 2.0f + 2.0f) * 272.0f / 224.0f;
    /* faded with the text: the screen's fade level (fade.c: 1 black, 0 clear) */
    float fade; uint32_t u = RW(FADE_LEVEL); memcpy(&fade, &u, 4);
    float alpha = fade < 0.0f ? 1.0f : fade > 1.0f ? 0.0f : 1.0f - fade;
    saves_icon_place(left - ICON_GAP - ICON_H * 0.8f / 2.0f, mid, ICON_H, alpha, 2);
    saves_show_loading();
}
static void now_loading_hidden(int hidden) {
    if (hidden && !loading_first && RB(LOADING_TEXT)) { loading_first = RB(LOADING_TEXT); WB(LOADING_TEXT, 0); }
    if (!hidden && loading_first) { WB(LOADING_TEXT, loading_first); loading_first = 0; }
}

/* The boot's screens 1 - 4 (src/core/task/boot.c: the fade in, its wait, screen 3, the fade out and
   set-up), every frame: the warning in place of NOW LOADING... from the first frame it shows to the
   last; screen 3 waits until it has been up NOTICE_FRAMES, then goes on as it would have. NOW LOADING
   is put back once screen 5 is reached (it is only drawn on screens 0 - 4). */
#define NOTICE_FRAMES 120                   /* two seconds to read it (Dan) */
#define GAME_SCREEN 0x08E75910u
static int shown_for;
static int warning(Cpu *c, int after) {
    static int decided;
    if (!decided) {
        decided = 1;
        notice_on = !FEATURE(BOOTMENU) && (!rt_max_frames || getenv("A3MX_SAVE_NOTICE"));   /* (A3MX_SAVE_NOTICE: in a test run too) */
    }
    if (!notice_on) return 0;
    if (after) {
        if (RH(GAME_SCREEN) >= 5) {
            notice_on = 0; now_loading_hidden(0); saves_show_end();
            if (!rt_save_notice_seen) { void settings_save(void); rt_save_notice_seen = 1; settings_save(); }
        }
        return 0;
    }
    now_loading_hidden(1);
    notice_draw(c);
    shown_for++;
    return 0;
}
int bootmsg_warning(Cpu *c, uint32_t a0, int after) { (void)a0; return warning(c, after); }   /* screens 1, 2, 4 */
int bootmsg_now_loading(Cpu *c, uint32_t a0, int after) {                                   /* screen 3 */
    (void)a0;
    warning(c, after);
    return !after && notice_on && shown_for < NOTICE_FRAMES;   /* (screen 3 waits: its own work after) */
}

int bootmsg_load_screen(Cpu *c, uint32_t g, int after) {
    (void)c; (void)after;
    in_message = message_only(RH(g + 2));     /* before and after: step 6 ends on step 0 */
    seen_at = rt_vblank_count();
    if (in_message) messages_off();           /* (after step 1: the objects it just made) */
    return 0;
}

int bootmsg_objects(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!in_message || rt_vblank_count() - seen_at > 60) return 0;
    if (!after) { messages_off(); return 0; }
    return 0;                                 /* (the version is drawn in the top right corner: src/platform/bootscreen.c) */
}
