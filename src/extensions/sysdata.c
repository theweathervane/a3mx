/* The game's save data, made friendlier: a save is always there, AUTO SAVE is always on and
 * everything is unlocked.
 *
 * (The unlocks: cheats_unlocks.c, EX. SETTING page 1.)
 *
 * Saves: STFALPH3.SYS (system data, 0x3600 bytes) and STFALPH3.WTR (World Tour, 0x1A00 bytes), kept in
 * a3mx.dat / a3mx.cfg (savestore.c, settings.c), not on the memory stick. Both carry 0x3399 at +0x280; there is no
 * checksum. Loading (0x08816FC4) copies the file in pieces into the game's working copy:
 *
 *   SYS  +0x284  0x208   -> 0x08A058A0   options and unlocks (below)
 *        +0x48C  0x17C0  -> 0x08A05AA8
 *        +0x1C4C 0x3C0   -> 0x08A07268
 *        +0x200C 0x140   -> 0x08A07628
 *        +0x214C 0x13F8  -> 0x09519588
 *        +0x3544 4       -> 0x08A05894
 *   WTR  +0x284  0x174C  -> 0x09517E38
 *
 * With no save the game says "No SYSTEM DATA found" and asks whether to start without
 * auto-loading. Instead the load is answered with a save made from those same places (the game's
 * defaults at that point, so loading it changes nothing) with MODE SELECT on, and it is kept.
 *
 * In 0x08A058A0 (system data):
 *   +0x4F byte  AUTO SAVE (OPTION > SAVE LOAD); 0x08A077CC is the session's copy, which the game
 *               clears when the memory stick is missing
 *   +0x50 byte  bits 0-2: cleared in the variants started with L + R (game bits 0x240) held on the MODE MENU
 *   +0x52 half  unlocks, set by 0x0882AE7C when a mode is cleared (bits 0x10-0x200 per level of one
 *               mode, 0x1000 / 0x3000 / 0x7000 by score, 0x8000, ...); bit 0x0001 and 0x4000 gate the
 *               MODE MENU variants (0x0888CEC4) and the select screens' extra choices (0x08897434)
 *   +0x68 word  game time in frames
 *   +0x200 word ISM-Pluses earned, one bit each in bits 0-27 (26 of them; bit 0 Alpha Combo, the last
 *               two Multiple Taunt and Air Chain Combo); set by 0x0883B850 and on, the mode rewards at
 *               0x0883B884 give bits 15-27. EDIT MODE lists the ones not earned as ???
 *   +0x204 byte GAME OPTION > MODE SELECT (NORMAL / MAZI / SAIKYO / CLASSIC on the select screens)
 */
#include "rt.h"
#include "ext_features.h"
#include <string.h>
#include <stdio.h>

#define SYS_OPTS   0x08A058A0u
#define AUTOSAVE   (SYS_OPTS + 0x4F)
#define AUTOSAVE_S 0x08A077CCu
#define MAGIC      0x3399u
#define SYS_MODE_SELECT 0x488u              /* in the file; 0x08A05AA4 in memory: GAME OPTION > MODE SELECT (1 on) */

typedef struct { uint32_t off, len, mem; } Piece;
static const Piece sys_map[] = {
    { 0x284, 0x208, 0x08A058A0u }, { 0x48C, 0x17C0, 0x08A05AA8u }, { 0x1C4C, 0x3C0, 0x08A07268u },
    { 0x200C, 0x140, 0x08A07628u }, { 0x214C, 0x13F8, 0x09519588u }, { 0x3544, 4, 0x08A05894u },
};
static const Piece wtr_map[] = { { 0x284, 0x174C, 0x09517E38u } };

static long loaded_at = -1;                 /* frame the system data was last loaded */

int sysdata_quiet;                          /* savestore.c: only keeping a copy of the defaults */
/* A default save for FILE in guest memory at BUF (room CAP). Returns its size, or -1 (not ours). */
long sysdata_default(const char *file, uint32_t buf, uint32_t cap) {
    const Piece *m; size_t n; uint32_t size;
    if (!strcmp(file, "STFALPH3.SYS")) { m = sys_map; n = sizeof sys_map / sizeof *m; size = 0x3600; }
    else if (!strcmp(file, "STFALPH3.WTR")) { m = wtr_map; n = sizeof wtr_map / sizeof *m; size = 0x1A00; }
    else return -1;
    if (cap < size || buf < USER_LO || buf + size > USER_HI) return -1;
    memset(HOST(buf), 0, size);
    WW(buf + 0x280, MAGIC);
    for (size_t i = 0; i < n; i++) memcpy(HOST(buf + m[i].off), HOST(m[i].mem), m[i].len);
    if (m == sys_map) WB(buf + SYS_MODE_SELECT, 1);   /* our defaults: GAME OPTION > MODE SELECT on */
    if (!sysdata_quiet) rt_log("sysdata: no %s yet, made one from the defaults", file);
    return size;
}

static int boot_loads = 0;                  /* the first system data load is the boot screen's */
void sysdata_loaded(const char *file) {
    if (strcmp(file, "STFALPH3.SYS")) return;
    loaded_at = (long)rt_vblank_count();
    if (boot_loads < 1) boot_loads = 1;
}

/* once a frame: from a moment after the system data is in, keep AUTO SAVE on and everything unlocked */
void rt_hold_display(int frames);          /* main.c */
void rt_hold_display_set(int frames);
void rt_hold_display_paced(int frames);    /* main.c: the same, in real time */
#define SAVE_RESULT 0x09525880u             /* the last save / load's result */
#define SL_TASK 0x09523C60u                 /* save / load task: +2 state, +4 message */
#define GAME    0x08E75910u                 /* +0x72 mode (3 World Tour) */
/* Since the saves rework, saves.c makes the save task's saves and loads directly, with no screens. What
 * it leaves to the game (a load whose save is not there, the EDIT MODE file screens' own loops) still
 * goes as before: run straight through (below); their in-between screens are kept off screen, and
 * frames kept off screen are not paced (kernel.c), so they take no time: checking the memory stick
 * (state 7, 9), the question (2, messages 0x41 / 0x18), loading or saving (3), "Load completed." /
 * "Save completed." (4, messages 0x11 / 0x0E), and the moment the next screen takes to draw. Anything
 * that waits for a button (a different question, an error) is shown. In World Tour and ENTRY MODE the
 * hold is paced (0.127.0): LOAD DATA / LOAD is chosen with a confirm sound, and frames run at full
 * speed made it come out faster than it plays, so the audio queue cut it short (main.c). */
#define MODE_WORLD_TOUR 3
#define MODE_ENTRY      4
#define AFTER_SOUND     40                  /* frames (paced) after the load in those two: ~0.8 s with the load */
#define MSG_LOAD_WTR 0x41                   /* "Would you like to load previously saved WORLD TOUR DATA?" */
#define MSG_LOAD_SYS 0x18                   /* "Would you like to load SYSTEM DATA?" (ENTRY MODE: entry characters) */
#define MSG_OVERWRITE_SYS 0x31              /* "Would you like to overwrite previously saved SYSTEM DATA?" (SAVE LOAD > SAVE) */
static void hide_load_save(void) {
    static int was;
    int st = RB(SL_TASK + 2), msg = RB(SL_TASK + 4);
    int on = st == 7 || st == 9 || st == 3 || (st == 2 && (msg == MSG_LOAD_WTR || msg == MSG_LOAD_SYS)) || (st == 4 && (msg == 0x11 || msg == 0x0E));
    int mode = (int8_t)RB(GAME + 0x72), sound = mode == MODE_WORLD_TOUR || mode == MODE_ENTRY;
    void (*hold)(int) = sound ? rt_hold_display_paced : rt_hold_display;
    if (on) hold(2);                                  /* (the frame on screen was drawn a frame ago) */
    else if (was) hold(sound ? AFTER_SOUND : 20);     /* the load itself is ~9 frames: the confirm sound plays on */
    was = on;
}

void exsetting_frame(void);                /* exsetting.c */
/* The boot screen's task (0x0888C028, context 0x08E75910: +2 state, +0xE timer) waits 60 frames, auto-loads
 * (0x08816BBC, result in 0x09525880: 1 loaded) and then shows "Auto-load completed." for 180 frames (state 4)
 * unless a button is pressed. Loaded: it moves on at once. */
#define BOOT_STATE 4
#define LOAD_OK 1
static void boot_load_done(void) {
    if (boot_loads != 1) return;
    if (RH(GAME + 2) == BOOT_STATE && RB(SAVE_RESULT) == LOAD_OK && (int16_t)RH(GAME + 0xE) > 1) WH(GAME + 0xE, 1);
    if ((long)rt_vblank_count() > loaded_at + 10) boot_loads = 2;
}
/* EDIT MODE back to the MODE MENU (QUIT MODE? YES, or after its SAVE): the game restarts the MODE MENU
 * task (GAME +0 the task's screen: 1 the mode's, 0 starting, 2 the menu; +2 its step), with about 20
 * black frames and a fade in first. Those are held (the last picture stays up, paced while the confirm
 * sound plays) until the menu is up, so it follows at once (Dan, 2026-12-02: the transition seamless).
 * OPTION MODE and the other modes come back through sysdata_back_from_mode. */
#define MODE_EDIT       14
#define SCREEN_MODE     1                   /* GAME +0: in a mode */
#define SCREEN_STARTING 0
#define SCREEN_MENU     2
#define EDIT_FADE_FRAMES 30
#define STEP_LEAVING    6                   /* GAME +2 in a mode: on the way out */
void rt_hold_display_fade(int frames);     /* main.c */
static void back_release(void);
static void back_start(void);
static void entry_leave_save(void);
void saves_slots_frame(void);           /* saves.c: another kind's records put back once EDIT MODE is left */
static int holding, until_leaving;           /* held; held from saves.c, before the mode's step 6 */
/* saves.c: X on EDIT MODE's "Data Saved" closes the file screen; the game then draws the screen's
   background alone for a few frames before it leaves. From that press the picture on screen (the SAVE
   DATA screen) is held and fades to black until the MODE MENU is up (Dan, 2026-12-03: a black screen,
   not the background for a frame). */
void sysdata_edit_back(void) {
    if (holding) return;
    rt_hold_display_paced(600); rt_hold_display_fade(EDIT_FADE_FRAMES); holding = 1; until_leaving = 1;
}
static void edit_back_seamless(void) {
    static int was = -1, was_step = -1;
    int screen = RH(GAME), step = RH(GAME + 2), mode = (int8_t)RB(GAME + 0x72);
    /* from the step that leaves (6), a frame before the task restarts: that frame already draws the edit
       screen as it starts again (STATUS EDIT lit) into the picture that would be kept */
    int leaving = screen == SCREEN_MODE && step == STEP_LEAVING && was_step != STEP_LEAVING;
    if (mode == MODE_EDIT && !holding && (leaving || (was == SCREEN_MODE && screen == SCREEN_STARTING))) {
        /* the last picture (EXIT still lit) fades out as the other modes' do, then the MODE MENU (Dan,
           2026-12-02: no frame of the edit screen with STATUS EDIT lit again) */
        rt_hold_display_paced(600); rt_hold_display_fade(EDIT_FADE_FRAMES); holding = 1;
    }
    if (holding && screen == SCREEN_MENU && RH(GAME + 2) >= 1 && (int8_t)RB(GAME + 0x5D) == 0) { holding = 0; rt_hold_display_set(3); }
    if (step == STEP_LEAVING || screen != SCREEN_MODE) until_leaving = 0;
    if (holding && !until_leaving && screen == SCREEN_MODE && step != STEP_LEAVING) { holding = 0; rt_hold_display_set(0); }   /* (left some other way) */
    was = screen; was_step = step;
}
void widescreen_frame(void);               /* widescreen.c */
void saves_entry_frame(void);              /* saves.c: ENTRY MODE's LOAD kept off screen until loaded */
void cheats_unlocks_frame(int ready);      /* cheats_unlocks.c: the cheats, and the unlocks once READY */
void sysdata_frame(void) {              /* once a frame, while any feature is on: each part by its own (ext_features.h) */
    extern int rt_widescreen;
    if (FEATURE(WIDESCREEN)) widescreen_frame(); else rt_widescreen = 0;   /* (a saved WIDE NATIVE is not used) */
    if (FEATURE(MENUS)) exsetting_frame();
    if (FEATURE(SAVES)) { boot_load_done(); hide_load_save(); edit_back_seamless(); back_release(); back_start(); entry_leave_save(); saves_entry_frame(); saves_slots_frame(); }
    /* from a moment after the system data is in. Unlocks without Silent saves: the game may have no
       save to load at all (an empty memory stick), so then from 15 seconds in */
    int ready = loaded_at >= 0 && (long)rt_vblank_count() >= loaded_at + 30;
    if (FEATURE(SAVES) && ready) {
        if (RB(AUTOSAVE) != 1) WB(AUTOSAVE, 1);
        if (RB(AUTOSAVE_S) != 1) WB(AUTOSAVE_S, 1);
    }
    if (FEATURE(CHEATS_UNLOCKS)) cheats_unlocks_frame(ready || (!FEATURE(SAVES) && loaded_at < 0 && rt_vblank_count() > 900));
}

/* The game's Yes / No question (0x08818BA4, a0 = its context: +4 message, +9 cursor 1 Yes / -1 No;
 * returns 1 or -1 when answered, -1 on back, 0 while waiting). World Tour's LOAD GAME asks "Would
 * you like to load previously saved WORLD TOUR DATA?" (message 0x41), ENTRY MODE's LOAD that or "Would
 * you like to load SYSTEM DATA?" (0x18); the data is always there: answer Yes. */
int sysdata_question(Cpu *c, uint32_t q, int after) {
    if (after) return 0;
    int m = RB(q + 4);
    if (m == MSG_LOAD_WTR || m == MSG_LOAD_SYS || m == MSG_OVERWRITE_SYS) { WB(q + 9, 0); c->r[2] = 1; rt_log("sysdata: question %02X answered Yes", m); return 1; }
    return 0;
}

/* The save / load task (context 0x09523C60: +2 state, +4 message, +5 result) shows its result in
 * state 4 (0x08817C10) and waits for a button. "Load completed." (message 0x11) moves on at once,
 * as the button would (state 5). Errors still wait. */
#define MSG_LOAD_DONE 0x11
#define MSG_SAVE_DONE 0x0E                  /* "Save completed." (SAVE LOAD > SAVE) */
int sysdata_result_shown(Cpu *c, uint32_t t, int after) {
    (void)c;
    if (after) return 0;
    if ((RB(t + 4) == MSG_LOAD_DONE || RB(t + 4) == MSG_SAVE_DONE) && RB(t + 5) == 0) { WB(t + 2, 5); return 1; }
    return 0;
}

/* Entering NETWORK (task 0x088335B8, a0 = task, +6 state) warns that unsaved system data will be
 * lost and asks "Save SYSTEM DATA now?" (state 1; Yes -> 2, No -> 3, back -> 4). AUTO SAVE keeps the
 * data saved, so it is answered No as soon as it is up. */
#define NET_HIDE 4
int sysdata_network_entry(Cpu *c, uint32_t t, int after) {
    (void)c;
    if (after) return 0;
    if (RH(t + 6) <= 3) rt_hold_display(NET_HIDE);  /* the question's screen is not shown */
    if (RH(t + 6) == 1) { WB(0x09524A29u, 1); WH(t + 6, 3); rt_log("sysdata: NETWORK entered without saving first"); }
    return 0;
}

/* Back from a mode to the MODE MENU (0x0888D2B0, decompiled in src/core/task/mode_menu.c, which runs
 * this around it: t = the game state, +4 state, +0x10 timer) auto-saves, once the mode has faded to
 * black:
 *   0  start (timer 4): the "Auto-saving SYSTEM DATA..." pictures made (objects of kind 0x88)
 *   1  timer runs out: auto-save (0x0881725C: saves.c saves directly, no frames of its own); result
 *      in 0x09525880; timer 120
 *   2  "Auto-save completed." until the timer runs out or a button; then by result: 5 saved / 4 off /
 *      0x10 -> 4, other results -> 3 or 5 (questions about the error)
 *   4  fade, then the MODE MENU
 * Since 0.266.0 (Dan: straight back to the MODE MENU) state 0, once faded out, saves at once (saves.c)
 * and goes to state 4: the MODE MENU comes up with SAVING... in its corner, with no black screen in
 * between. With --save-questions (tests) the game's own states run, their pictures switched off and
 * "Auto-save completed." cut to half a second. A save that fails goes on as answering Yes to
 * "continue the game without auto-saving?" would (state 4 and the fade): no TRY AGAIN, no question
 * (docs/SAVES.md, S1 / S2); the corner says SAVE FAILED and the failure goes to the log.
 * --save-questions (tests) keeps the game's own questions, so the code behind them can still be
 * checked. Until the saves rework the whole of it was held off screen (rt_hold_display_paced). */
#define MSG_OBJS     0x09513EB0u                               /* objects, 32 x 0xC0, downwards: +0 on, +2 kind */
#define MSG_KIND     0x88u                                     /* the save message's pictures */
#define SHOWN_FRAMES 30                                        /* state 2: the corner's half second (saves.c) */
#define G_FADE       0x5D                                      /* s8: a fade is running (mode_menu.c G_FADE_TASK) */
#define G_SCREEN_OF  0x00                                      /* u16: the MODE MENU task's screen (mode_menu.c G_SCREEN) */
#define SCREEN_BACK  4                                         /* back from a mode (this one) */
static void save_pictures_off(void) {
    for (uint32_t k = 0; k < 32; k++) {
        uint32_t o = MSG_OBJS - 0xC0u * k;
        if (RB(o) && RB(o + 2) == MSG_KIND) WB(o, 0);
    }
}
int sysdata_save_questions;                                    /* main.c: --save-questions */
/* preview.c: the pause's YES (QUIT GAME?) leaves the mode at once (0x088325DC): the game then shows
   about 70 black frames while the MODE MENU's task starts, and the black screen above before the MODE
   MENU. From the YES the picture on screen (the fight under the pause menu) is held and fades to black
   instead, the icon over it once the save starts, until the MODE MENU is up (Dan, 2026-12-03: the QUIT
   from ARCADE less jarring). sysdata_back_from_mode lets it go. */
#define QUIT_FADE_FRAMES 30
static int quit_holding;
static int back_holding;                                       /* sysdata_back_from_mode: held until the MODE MENU is up */
static int saved_now;                                          /* saved on this way back: the corner over the MODE MENU */
void sysdata_pause_quit(void) {
    if (sysdata_save_questions) return;
    rt_hold_display_paced(600); rt_hold_display_fade(QUIT_FADE_FRAMES); quit_holding = 1;
}
void f_0880AA74(Cpu *c);                                       /* the screen's fade out */
#define SAVE_FAILED(r) ((r) == 6 || ((r) >= 8 && (r) != 0x10))
/* every frame (sysdata_frame): the hold let go once the MODE MENU is drawn and its fade in is over, as
   EDIT MODE's way back. Until 0.285.0 it went as the MODE MENU's screen started: its first frames are
   only the wallpaper (SCREEN SIZE NORMAL) around black, and one of them showed between the held black
   ones (Dan, 2026-12-03: "loads the borders twice"). */
static void back_release(void) {
    if (!(back_holding || quit_holding) || RH(GAME + G_SCREEN_OF) != SCREEN_MENU || RH(GAME + 2) < 1 || (int8_t)RB(GAME + G_FADE) != 0) return;
    back_holding = 0; quit_holding = 0;
    rt_hold_display_set(3);
    rt_log("sysdata: back on the MODE MENU%s", saved_now ? " (saved)" : "");
    if (saved_now) { void saves_show_saving_soon(void); saves_show_saving_soon(); saved_now = 0; }   /* the corner's half second from there */
}
/* every frame: a mode left for the MODE MENU some other way than the pause's QUIT or EDIT MODE's (an
   ending: ARCADE's GAME OVER, F2) restarts the MODE MENU's task (GAME +0 0, its step 1), and the game
   shows about 70 black frames before sysdata_back_from_mode's screen. From that frame the picture on
   screen is held and fades to black as the QUIT's does, the icon over it once the save starts, until
   the MODE MENU is up (Dan, 2026-12-03: saves after a mode's end seamless). */
static void back_start(void) {
    static int was, before = -1;
    int screen = RH(GAME + G_SCREEN_OF);
    int starting = screen == SCREEN_STARTING && RH(GAME + 2) == 1;
    /* (from the MODE MENU itself, 2, it is a mode starting: ENTRY MODE's way in goes so too) */
    if (starting && !was && before != SCREEN_MENU && !sysdata_save_questions && !quit_holding && !back_holding && !holding && (int8_t)RB(GAME + 0x72) != MODE_EDIT) {
        rt_hold_display_paced(600); rt_hold_display_fade(QUIT_FADE_FRAMES); back_holding = 1;
    }
    if (screen != SCREEN_STARTING) before = screen;
    was = starting;
}
/* every frame: ENTRY MODE goes back to the MODE MENU by a way of its own (GAME +0 0, its step 1 the
   mode, 2 leaving), with no auto-save, so the characters registered there were kept only until the
   next mode's way back saved (or lost on closing the game). Its way out saves the system data now, the
   icon over the MODE MENU as it comes up (Dan, 2026-12-03: saves seamless). F2 still leaves unsaved. */
#define STEP_ENTRY_LEAVING 2
static void entry_leave_save(void) {
    extern int quitkey_nosave;
    static int was;
    int leaving = (int8_t)RB(GAME + 0x72) == MODE_ENTRY && RH(GAME + G_SCREEN_OF) == SCREEN_STARTING && RH(GAME + 2) == STEP_ENTRY_LEAVING;
    if (leaving && !was && !quitkey_nosave) {
        int saves_save_system(void);
        void saves_show_saving(void);
        if (!saves_save_system()) rt_warn("sysdata: ENTRY MODE's characters could not be saved");
        saves_show_saving();
    }
    was = leaving;
}
int sysdata_back_from_mode(Cpu *c, uint32_t t, int after) {
    extern int quitkey_nosave;                                 /* quitkey.c: F2, back without saving */
    int st = RH(t + 4), r = RB(SAVE_RESULT);
    int silent_fail = !sysdata_save_questions && SAVE_FAILED(r);
    if (!after) {
        if (quitkey_nosave && (st == 0 || st == 1)) { WH(t + 4, 4); st = 4; }
        if (st == 4) quitkey_nosave = 0;
        if (st == 0 && !sysdata_save_questions && (int8_t)RB(t + G_FADE) == 0) {   /* faded out: save, and straight on to the MODE MENU */
            int saves_save_system(void);                       /* saves.c: SAVING... in the corner, over the MODE MENU */
            int ok = saves_save_system();
            if (!ok) rt_warn("sysdata: the auto-save failed: back to the MODE MENU without it");
            WB(SAVE_RESULT, ok ? 5 : 6);
            WH(t + 4, 4); st = 4;                              /* state 4 (no fade running): the MODE MENU from its first screen */
            saved_now = 1;
        }
        /* the frames from the mode's fade to the MODE MENU's first are held (the last picture stays up,
           paced only while the back / cancel sound plays: main.c), so the MODE MENU follows at once */
        if (!sysdata_save_questions && (st == 0 || st == 4) && RH(t + G_SCREEN_OF) == SCREEN_BACK) { rt_hold_display_paced(600); back_holding = 1; }
        /* the save is on its way (state 0 saves once the fade is over): the icon from the black screen
           on, over the held frames (overlay.h), so it covers the whole way back (Dan, 2026-12-02) */
        if (!sysdata_save_questions && st == 0) { void saves_show_saving_soon(void); saves_show_saving_soon(); }
        if (st <= 2) save_pictures_off();
        if (st == 2 && (int16_t)RH(t + 0x10) > SHOWN_FRAMES) WH(t + 0x10, SHOWN_FRAMES);   /* "Auto-save completed.": the corner's time */
        if (st == 2 && silent_fail && (int16_t)RH(t + 0x10) <= 1) {   /* as Yes: state 4, the fade */
            rt_warn("sysdata: the auto-save failed (result 0x%02X): back to the MODE MENU without it", r);
            uint32_t keep[8]; memcpy(keep, &c->r[2], sizeof keep);
            f_0880AA74(c);
            memcpy(&c->r[2], keep, sizeof keep);
            WH(t + 4, 4);
        }
        return 0;
    }
    if (st <= 2) save_pictures_off();                           /* (state 0 has just made them) */
    return 0;
}
