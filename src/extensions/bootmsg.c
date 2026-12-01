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

/* The first start (0.266.0): what the corner means, under the boot's NOW LOADING..., for two seconds,
 * with LOADING... in the corner (bootmsg_now_loading, below). Once, then
 * save_notice_seen in a3mx.cfg. Skipped with Boot to the MODE MENU (Dan), and not in test runs (--frames), whose timings it would move, unless
 * A3MX_SAVE_NOTICE is set. */
void f_0880A6CC(Cpu *c);                    /* text: a0 string, a1 font, a2 x, a3 y, t0 colour */
extern int rt_save_notice_seen;             /* saves.c, a3mx.cfg (settings.c) */
extern long rt_max_frames;                  /* kernel.c: --frames */
void saves_show_loading(void);              /* saves.c */
void settings_save(void);                   /* settings.c */
static const char *const notice_lines[] = {
    "THE GAME IS LOADING OR SAVING",
    "WHEN YOU SEE THIS ICON",
};
#define NOTICE_N   (int)(sizeof notice_lines / sizeof *notice_lines)
#define NOTICE_Y   0x90                     /* the first line (NOW LOADING... is at 0x68); one every 12 */
#define NOTICE_COLOUR 3                  /* font 0's yellow: a warning, not an error (Dan) */
static uint32_t notice_str[NOTICE_N];
static int notice_on;                       /* this start shows it */
static void notice_draw(Cpu *c) {
    for (int i = 0; i < NOTICE_N; i++) {
        if (!notice_str[i]) {
            size_t n = strlen(notice_lines[i]) + 1;
            notice_str[i] = rt_alloc((uint32_t)n, 1, 16, "save notice");
            if (!notice_str[i]) return;
            memcpy(HOST(notice_str[i]), notice_lines[i], n);
        }
        int len = (int)strlen(notice_lines[i]);
        uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
        c->r[4] = notice_str[i]; c->r[5] = 0; c->r[6] = (uint32_t)(192 - 4 * len); c->r[7] = (uint32_t)(NOTICE_Y + 12 * i); c->r[8] = NOTICE_COLOUR;
        f_0880A6CC(c);                      /* (translations.c puts it in the language, centred as the English) */
        memcpy(c->r, keep, sizeof keep);
    }
}

/* Around the boot's screen 3 (0x08805850, src/core/task/boot.c), the first time it runs: NOW LOADING...
   is up (task.c draws it on screens 0 - 4); on a first start the screen waits NOTICE_FRAMES there with
   the notice under it and LOADING... in the corner, then goes on as it would have. */
#define NOTICE_FRAMES 120                   /* two seconds to read it (Dan) */
int bootmsg_now_loading(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    static int decided, left;
    if (after) return 0;
    if (!decided) {
        decided = 1;
        notice_on = !rt_save_notice_seen && !FEATURE(BOOTMENU) && (!rt_max_frames || getenv("A3MX_SAVE_NOTICE"));   /* (A3MX_SAVE_NOTICE: in a test run too) */
        left = NOTICE_FRAMES;
    }
    if (!notice_on) return 0;
    if (left-- > 0) { notice_draw(c); saves_show_loading(); return 1; }   /* (screen 3 waits: its own work after) */
    notice_on = 0; rt_save_notice_seen = 1; settings_save();
    return 0;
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
