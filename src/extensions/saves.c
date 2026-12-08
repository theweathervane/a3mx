/* Enhanced saves without the PSP's save screens (the saves rework, docs/SAVES.md).
 *
 * The game saves and loads through screens of its own around the PSP's save utility: the boot's
 * auto-load (0x08816BBC), the auto-save on the way back to the MODE MENU (0x0881725C) and the save
 * task (0x08817834: SAVE LOAD's rows, World Tour, ENTRY MODE, EDIT MODE, NETWORK, the continue
 * prompt). Each asks whether a memory stick is in, how much room it has, whether the file is there,
 * then puts up "Auto-saving SYSTEM DATA... Please do not turn off the PSP", "Save completed." and
 * Yes / No questions, running frames of its own while it does.
 *
 * Here those three are answered directly (SFA_FUNC_WRAPPED in src/core/object/batch_save344.c and
 * batch_save382.c): the image the game would have written is built from the game's memory, as
 * 0x088168E0 builds it, and kept in a3mx.dat / a3mx.cfg (savestore.c); a load reads it into the game's
 * read buffer and lets the game's own job step (0x08816FC4) copy it in and put it in effect (volumes,
 * language, AUTO SAVE). No memory stick, no questions, no frames of their own. What the callers read
 * afterwards is set as a finished save or load would leave it.
 *
 * While a save or a load happens, the bottom right corner says so for at least half a second: Dan's
 * save icon, growing a little and back once a second, drawn over the frame as it is shown (overlay.h,
 * the end of this file), so it stays up through fades and held frames; the words SAVING... /
 * LOADING... instead if the picture can't be read (saves_indicator_draw, after the text pass by
 * selectscreen.c).
 *
 * Not here: the EDIT MODE file screens' own loops (0x08818094, 0x088186F8): they still run as the
 * game's, kept off screen by sysdata.c. PSP original (--no-extensions, or --features -saves) is the game's own flow throughout.
 */
#include "rt.h"
#include "ext_features.h"
#include "png_decode.h"
#include "overlay.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

/* ---------------------------------------------------------------- the game's save memory */
#define JOB          0x09523C60u    /* the save task: +2 step (0 = done), +4 message, +5 result, +6 slot,
                                       +8 saving, +10 what it is for, +12 what a load takes */
#define SAVE_PARAMS  0x08D5C7C0u    /* the save utility's parameters (+28 its result) */
#define SAVE_DATA    0x08AEF4D8u    /* the image is built here, and a load is read here (0x12000 bytes) */
#define SAVE_DATA_SZ 0x12000u
#define SAVE_WRITTEN 0x0951F94Bu    /* u8: set by a save */
#define DIALOG_UP    0x08AD3D38u    /* u32: 0x100 while the utility runs */
#define DIALOG_STATE 0x08AD7CD0u    /* u32: its last state (0 done) */
#define MARK_AT      0x280u
#define MARK         0x3399u

enum { KIND_SYSTEM = 0, KIND_WORLD_TOUR = 1, KIND_ENTRY = 4 };   /* the save task's b */
#define MSG_SAVE_DONE 0x0E          /* "Save completed." */
#define MSG_SAVE_FAIL 0x0F          /* "Save failed." */
#define MSG_LOAD_DONE 0x11          /* "Load completed." */

typedef struct { uint32_t off, len, mem; } Piece;
static const Piece sys_pieces[] = {             /* as 0x088168E0 and 0x08816FC4 (savestore.c, sysdata.c) */
    { 0x284, 0x208, 0x08A058A0u }, { 0x48C, 0x17C0, 0x08A05AA8u }, { 0x1C4C, 0x3C0, 0x08A07268u },
    { 0x200C, 0x140, 0x08A07628u }, { 0x214C, 0x13F8, 0x09519588u }, { 0x3544, 4, 0x08A05894u },
};
static const Piece wtr_pieces[] = { { 0x284, 0x174C, 0x09517E38u } };
const char *store_file(int world_tour);                               /* savestore.c: STFALPH3.SYS / .WTR */
#define SYS_FILE store_file(0)
#define WTR_FILE store_file(1)
#define SYS_SIZE 0x3600u
#define WTR_SIZE 0x1A00u

int store_save(const char *file, uint32_t buf, uint32_t n);          /* savestore.c */
long store_load(const char *file, uint32_t buf, uint32_t cap);
void sysdata_loaded(const char *file);                               /* sysdata.c */
void f_08816FC4(Cpu *c);                                             /* the save task's job step */

/* ---------------------------------------------------------------- the corner */
enum { SHOW_NONE, SHOW_SAVING, SHOW_LOADING };
#define SHOW_FRAMES 30                       /* half a second at least (Dan, 2026-12-01) */
#define MENU_SETUP_FRAMES 25
static int show_what;
static uint64_t show_from, show_until;
static void overlay_start(void);
static void show(int what) {
    uint64_t now = rt_vblank_count();
    overlay_start();
    if (show_what != what || now > show_until) show_from = now;
    show_what = what;
    show_until = now + SHOW_FRAMES;
}
int saves_showing(void) { return show_what != SHOW_NONE && rt_vblank_count() <= show_until; }
void saves_show_loading(void) { show(SHOW_LOADING); }      /* bootmsg.c: the first start's notice */
void saves_show_loading_on_menu(int after) { show(SHOW_LOADING); show_until += (uint64_t)after; }   /* bootmenu.c: Boot to the MODE MENU, once the menu is shown */
/* sysdata.c: again as the MODE MENU is set up; it fades in for about 20 frames first, so the corner
   is given those too, and is up on the menu itself for its half second */
void saves_show_saving(void) { show(SHOW_SAVING); show_until += MENU_SETUP_FRAMES; }
void saves_show_saving_soon(void) { show(SHOW_SAVING); }
void saves_show_end(void) { show_what = SHOW_NONE; }       /* bootmsg.c: the warning's icon gone with it */   /* sysdata.c: a save about to happen, on the way back */
int rt_save_notice_seen;                                  /* a3mx.cfg save_notice_seen (settings.c) */

/* ---------------------------------------------------------------- a save */
static void build(const Piece *p, size_t n) {
    memset(HOST(SAVE_DATA), 0, SAVE_DATA_SZ);
    WW(SAVE_DATA + MARK_AT, MARK);
    for (size_t i = 0; i < n; i++) memcpy(HOST(SAVE_DATA + p[i].off), HOST(p[i].mem), p[i].len);
}
/* ---------------------------------------------------------------- ENTRY as an assignment
 * (Dan, 2026-12-03) A character lives in its World Tour slot (World Tour's and EDIT MODE's characters
 * alike: the WTR file); an ENTRY slot holds a copy put there by ENTRY MODE's ENTRY. Each ENTRY slot
 * remembers the World Tour slot it came from (savestore.c, store_entry_links, in a3mx.dat), so an
 * edit of the ENTRY character goes back to that slot, and a save of the World Tour slot comes through
 * to the ENTRY slot. A World Tour slot that now holds another character ends the link. */
#define LINK_ENTRIES 0x09519588u             /* the six ENTRY slots */
#define LINK_REC     0x354u
#define LINK_NONE    0xFF
extern uint8_t store_entry_links[6];
uint8_t *store_wt_record(int r);             /* savestore.c: a World Tour slot as saved, or NULL */
int store_write(void);
static int save_kind(int kind);
/* the World Tour slot ENTRY slot K came from, or -1; one with no link yet (made before links) is
   linked to a World Tour slot holding the very same record */
static int entry_link_of(int k) {
    const uint8_t *e = HOST(LINK_ENTRIES + (uint32_t)k * LINK_REC);
    if (!e[0]) return -1;
    int r = store_entry_links[k];
    if (r < 7) {
        const uint8_t *w = store_wt_record(r);
        if (w && w[0] && w[1] == e[1]) return r;
        store_entry_links[k] = LINK_NONE;
    }
    for (r = 0; r < 7; r++) {
        const uint8_t *w = store_wt_record(r);
        if (w && w[0] && !memcmp(w, e, LINK_REC)) { store_entry_links[k] = (uint8_t)r; return r; }
    }
    return -1;
}
static void entry_link_set(int k, int r) { if (k >= 0 && k < 6) store_entry_links[k] = (uint8_t)(r >= 0 && r < 7 ? r : LINK_NONE); }
/* after a World Tour save: the ENTRY slots linked to its slots take them as saved (system data saved
   when one changed); a slot now holding another character ends the link */
static void entries_follow_world_tour(void) {
    int changed = 0, unlinked = 0;
    for (int k = 0; k < 6; k++) {
        int r = store_entry_links[k];
        uint8_t *e = HOST(LINK_ENTRIES + (uint32_t)k * LINK_REC);
        if (r >= 7) continue;
        const uint8_t *w = store_wt_record(r);
        if (!e[0] || !w || !w[0] || w[1] != e[1]) { store_entry_links[k] = LINK_NONE; unlinked = 1; continue; }
        if (memcmp(w, e, LINK_REC)) { memcpy(e, w, LINK_REC); changed = 1; rt_log("saves: ENTRY slot %d follows World Tour slot %d", k + 1, r + 1); }
    }
    if (changed) save_kind(KIND_SYSTEM);
    else if (unlinked) store_write();
}

/* around ENTRY MODE's ENTRY page (0x088CDCF4, src/core/object/entry_screen.c, a0 its page: +2 its step,
   +7 / +8 the ENTRY slot's column / row, +9 the World Tour slot): step 2 copies the World Tour slot
   (or, with LOAD's old ENTRY CHARACTER DATA choice, another ENTRY copy) into the ENTRY slot */
int saves_entry_added(Cpu *c, uint32_t pg, int after) {
    (void)c;
    static int slot = -1, from = -1;
    if (!after) {
        slot = -1;
        if ((int8_t)RB(pg + 2) != 2) return 0;
        slot = (int8_t)RB(pg + 7) + 2 * (int8_t)RB(pg + 8);
        from = RW(0x08A05898u) == 0 ? (int8_t)RB(pg + 9) : -1;
        return 0;
    }
    if (slot < 0 || (int8_t)RB(pg + 2) != 0) return 0;
    entry_link_set(slot, from);
    rt_log("saves: ENTRY slot %d is World Tour slot %d", slot + 1, from + 1);
    slot = -1;
    return 0;
}

void wt_boss_saved(void);                    /* wt_boss.c: a World Tour character's kind (Final Bison, S-ISM) */
void wt_boss_loaded(void);
void wt_boss_slot_cleared(int r);
void wt_boss_edit_saved(int r);              /* wt_boss.c: EDIT MODE's new character's kind into its slot */
/* kind 0 (system data) or 1 (World Tour): 1 when written */
static int save_kind(int kind) {
    int ok;
    if (kind == KIND_WORLD_TOUR) { build(wtr_pieces, 1); WB(SAVE_WRITTEN, 1); ok = store_save(WTR_FILE, SAVE_DATA, WTR_SIZE); }
    else { build(sys_pieces, sizeof sys_pieces / sizeof *sys_pieces); WB(SAVE_WRITTEN, 1); ok = store_save(SYS_FILE, SAVE_DATA, SYS_SIZE); }
    show(SHOW_SAVING);                       /* (a failure goes to the log only: Dan, a tiny file) */
    if (!ok) rt_warn("saves: the %s could not be written", kind == KIND_WORLD_TOUR ? "World Tour data" : "system data");
    else rt_log("saves: %s saved", kind == KIND_WORLD_TOUR ? "World Tour data" : "system data");
    if (ok && kind == KIND_WORLD_TOUR) { wt_boss_saved(); entries_follow_world_tour(); }
    return ok;
}

/* ---------------------------------------------------------------- a load */
/* kind 0 (system data), 1 (World Tour) or 4 (ENTRY MODE's characters, in the system data): 1 loaded
   and in effect, 0 not there, -1 not loaded. With no save yet, savestore.c makes one from the game's
   defaults (as Enhanced saves always has), so a load is always there: World Tour's LOAD GAME and ENTRY
   MODE's WORLD TOUR DATA with nothing saved start from a new World Tour, with no "no data" screen. */
static int load_kind(Cpu *c, int kind) {
    const char *file = kind == KIND_WORLD_TOUR ? WTR_FILE : SYS_FILE;
    if (store_load(file, SAVE_DATA, SAVE_DATA_SZ) < 0) return 0;
    if (RW(SAVE_DATA + MARK_AT) != MARK) return -1;
    sysdata_loaded(file);
    /* the job step as the utility leaves it when a load has finished: not running, state 0, result 0 */
    WW(DIALOG_UP, 0); WW(DIALOG_STATE, 0); WW(SAVE_PARAMS + 28, 0);
    WB(JOB + 6, 0); WB(JOB + 8, 0); WB(JOB + 12, (uint8_t)kind);
    uint32_t keep[32], f12 = c->f[12]; memcpy(keep, c->r, sizeof keep);
    c->r[31] = 0; f_08816FC4(c);
    uint32_t r = c->r[2];
    memcpy(c->r, keep, sizeof keep); c->f[12] = f12;
    if (r != 0) { rt_warn("saves: the game did not take the %s (0x%08X)", file, r); return -1; }
    show(SHOW_LOADING);
    return 1;
}

/* ---------------------------------------------------------------- ENTRY MODE's LOAD
 * What was loaded, for a second under the purple box (Dan, 2026-12-03), drawn with the corner's words
 * (saves_indicator_draw): CHARACTER DATA LOADED (the World Tour file: World Tour's and EDIT MODE's
 * characters, Dan 2026-12-03), in the language. */
#define ENTRY_MODE     4                     /* the game's mode (0x08E75910 +114) */
#define LOADED_FRAMES  60
static const char *const loaded_words[] = { "CHARACTER DATA LOADED", "ENTRY CHARACTER DATA LOADED" };
static int loaded_what = -1;                 /* loaded_words' index while it shows */
static uint64_t loaded_until;
static void entry_loaded(int kind) {
    if ((int8_t)RB(0x08E75910u + 114) != ENTRY_MODE) return;
    loaded_what = kind == KIND_WORLD_TOUR ? 0 : 1;
    loaded_until = rt_vblank_count() + LOADED_FRAMES;
}

/* ENTRY MODE's LOAD (the screen's steps 0x088CC8F4, src/core/task/option_mode.c; a0 the screen, +1 its
 * step): the PSP asks WORLD TOUR DATA or ENTRY CHARACTER DATA. The ENTRY characters are in the system
 * data, loaded at start and saved on every way back to the MODE MENU, so loading them again only reads
 * back what is in memory (Dan, 2026-12-03: the choice removed). The choice's step 0 is made as its
 * confirm on WORLD TOUR DATA makes it (the choice 0x08A05898 cleared, pools 6 and 5 reset, the save
 * task's steps cleared) and the game's step 1 loads at once; WORLD TOUR DATA LOADED follows
 * (entry_loaded). The frame on screen is held while the choice's box would show. */
#define LOAD_CHOICE  0x08A05898u             /* u32: 0 WORLD TOUR DATA, else ENTRY CHARACTER DATA */
void f_0882222C(Cpu *c);
void f_08822444(Cpu *c);
void f_0881781C(Cpu *c);
void rt_hold_display(int frames);           /* main.c: the last frame kept on screen */
#define ENTRY_HOLD   4                       /* frames: the ENTRY menu is drawn again by then */
static int entry_loading;
#define ENTRY_SCREEN 0x08E75914u             /* s16: ENTRY MODE's screen (1 LOAD's), 0 its menu */
/* sysdata.c, each frame before it is shown: the frame LOAD's screen starts is the one that would first
   show the choice's box, so the hold starts there, with the menu as it was kept on screen */
/* ENTRY MODE's DELETE only marks the slot free (+0); its character stays in the record and the save
   kept it until the next save. A slot that goes free in ENTRY MODE is cleared whole and the system
   data saved at once, the corner icon showing (Dan, 2026-12-03: "a hard delete from the slot"). */
#define ENTRY_RECORDS 0x09519588u            /* six records, +0 in use */
#define ENTRY_REC_SIZE 0x354u
static void entry_delete_check(void) {
    static int used = -1;                    /* the slots in use, bit by slot; -1 outside ENTRY MODE */
    if ((int8_t)RB(0x08E75910u + 114) != ENTRY_MODE) { used = -1; return; }
    int now = 0;
    for (uint32_t k = 0; k < 6; k++) if (RB(ENTRY_RECORDS + k * ENTRY_REC_SIZE)) now |= 1 << k;
    int gone = used < 0 ? 0 : used & ~now;
    used = now;
    if (!gone) return;
    for (uint32_t k = 0; k < 6; k++)
        if (gone & (1 << k)) { memset(HOST(ENTRY_RECORDS + k * ENTRY_REC_SIZE), 0, ENTRY_REC_SIZE); entry_link_set((int)k, -1); rt_log("saves: ENTRY slot %u deleted", k + 1); }
    save_kind(KIND_SYSTEM);
}
/* ENTRY MODE's list of the World Tour file's seven slots is titled WORLD TOUR DATA (the string at
   0x08A00084, drawn by 0x088CCC6C); they are World Tour's and EDIT MODE's characters both, so in ENTRY
   MODE it reads CHARACTER DATA (the game centres it by its length) */
#define LIST_TITLE 0x08A00084u
static void entry_list_title(void) {
    static const char ours[16] = "CHARACTER DATA", game[16] = "WORLD TOUR DATA";
    const char *want = (int8_t)RB(0x08E75910u + 114) == ENTRY_MODE ? ours : game;
    if (memcmp(HOST(LIST_TITLE), want, 16)) memcpy(HOST(LIST_TITLE), want, 16);
}
static void box_reset(void);
/* The seven characters as saved, put in memory as ENTRY MODE starts (Dan, 2026-12-03: loaded without
   asking), so ENTRY and DELETE list what is saved; LOAD still loads all of the World Tour data. */
static void characters_in(void) {
    static int was;
    int on = (int8_t)RB(0x08E75910u + 114) == ENTRY_MODE;
    if (on && !was) {
        int n = 0;
        for (int r = 0; r < 7; r++) {
            const uint8_t *w = store_wt_record(r);
            if (w) { memcpy(HOST(0x09517E38u + (uint32_t)r * ENTRY_REC_SIZE), w, ENTRY_REC_SIZE); n++; }
        }
        WW(LOAD_CHOICE, 0);
        if (n) rt_log("saves: ENTRY MODE: the seven characters as saved");
    }
    was = on;
}
void saves_entry_frame(void) {
    static int was;
    characters_in();
    box_reset();
    entry_list_title();
    int on = (int8_t)RB(0x08E75910u + 114) == ENTRY_MODE && (int16_t)RH(ENTRY_SCREEN) == 1;
    if (on && !was) rt_hold_display(ENTRY_HOLD);
    was = on;
    entry_delete_check();
}
int saves_entry_load_choice(Cpu *c, uint32_t s, int after) {
    int step = (int8_t)RB(s + 1);
    if (entry_loading) {                     /* held through the load and until the menu is set up again */
        rt_hold_display(ENTRY_HOLD);
        if (after && step == 0) entry_loading = 0;
    }
    if (after || step != 0 || (int8_t)RB(0x08E75910u + 114) != ENTRY_MODE) return 0;
    WW(LOAD_CHOICE, 0);
    uint32_t keep[32], f12 = c->f[12]; memcpy(keep, c->r, sizeof keep);
    c->r[31] = 0x088CC9ACu; f_0882222C(c);
    c->r[31] = 0x088CC9B4u; f_08822444(c);
    c->r[31] = 0x088CC9BCu; f_0881781C(c);
    memcpy(c->r, keep, sizeof keep); c->f[12] = f12;
    WB(s + 1, 1);
    entry_loading = 1;
    rt_hold_display(ENTRY_HOLD);
    return 0;                                /* (the game's step 1 now: the load) */
}

/* ---------------------------------------------------------------- ENTRY MODE's boxes
 * ENTRY (Dan, 2026-12-03): a box asks ADD ENTRY or REMOVE ENTRY; ADD ENTRY is the game's ENTRY (a
 * character of the seven put in an ENTRY slot), REMOVE ENTRY the game's DELETE (an ENTRY slot emptied);
 * back (O) closes the box. The menu is the game's 0x088CC798 (src/core/task/option_mode.c: the tab by
 * GAME + 6, 0 - 4 LOAD DATA ENTRY DELETE EXIT, and GAME + 4 set while the tab's page runs, by the
 * table at 0x08A3C684). The box is drawn with the corner's words (saves_indicator_draw), in the
 * language, over the screen. */
#define GAME_G        0x08E75910u            /* +4 a tab's page runs, +6 the tab, +10 the file flag (cleared: no card), +114 the mode */
#define TAB_ENTRY     2
#define TAB_DELETE    3
#define REPEAT_WAIT   0x08B02E76u            /* u8: the menu's wait before a held key repeats */
#define PAD0          0x08E75BA0u            /* the pads' records, 0x2C apart: +12 newly pressed */
#define KEY_RIGHT 1u
#define KEY_LEFT  2u
#define KEY_DOWN  4u
#define KEY_UP    8u
#define KEY_OK    0x8080u
#define KEY_BACK  0x100u
#define SOUND_MOVE 0x38
#define SOUND_OK   0x39
#define SOUND_BACK 0x2F
void f_0887C4CC(Cpu *c);
void f_0880A39C(Cpu *c);
void rt_call_indirect(Cpu *c, uint32_t addr);
enum { BOX_NONE, BOX_ENTRY, BOX_DELETE };
enum { W_ADD, W_REMOVE, W_ASK, W_LOST, W_YES, W_NO, BOX_WORDS };
static const char *const box_words[BOX_WORDS] = { "ADD ENTRY", "REMOVE ENTRY", "DELETE THIS CHARACTER?", "IT WILL BE LOST FOR GOOD.", "YES", "NO" };
static int box_open, box_cursor;
int saves_entry_box_open(void) { return box_open == BOX_ENTRY && (int8_t)RB(0x08E75910u + 114) == ENTRY_MODE; }

static void sound(Cpu *c, int n) {
    uint32_t keep[8]; memcpy(keep, &c->r[2], sizeof keep);
    c->r[4] = 0; c->r[5] = (uint32_t)n; c->r[6] = 0xC0; f_0887C4CC(c);
    memcpy(&c->r[2], keep, sizeof keep);
}
static uint32_t keys_new(void) { return RW(PAD0 + 12) | RW(PAD0 + 0x2C + 12); }

/* the box's keys: left / right / up / down move between the two answers, O closes, X answers */
static int box_keys(Cpu *c) {
    uint32_t k = keys_new();
    if (k & (KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN)) { box_cursor ^= 1; sound(c, SOUND_MOVE); return -1; }
    if (k & KEY_BACK) { sound(c, SOUND_BACK); box_open = BOX_NONE; return -1; }
    if (k & KEY_OK) return box_cursor;
    return -1;
}
/* a tab's page started as the game starts it on X */
static void page_start(Cpu *c) {
    sound(c, SOUND_OK);
    uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
    f_0880A39C(c);
    memcpy(c->r, keep, sizeof keep);
    WH(GAME_G + 4, 1);
    WB(REPEAT_WAIT, 0x14);
}

/* DELETE (Dan, 2026-12-03): one of the seven characters (World Tour's or EDIT MODE's) taken away for
 * good. The page is the game's ENTRY list (0x088CCC38: its steps by the page's +1, the list's cursor +9
 * the slot); where ENTRY goes on to the ENTRY slots (+1 2), a box asks DELETE THIS CHARACTER? IT WILL BE
 * LOST FOR GOOD. YES / NO (NO first). YES: the game data kept in a3mx.bak first (not said on screen:
 * Dan), the slot cleared in the World Tour save and in memory, an ENTRY slot that came from it no
 * longer linked to it (its own copy stays), and the save written (the corner shows it). Either answer
 * goes back to the list; O there leaves as ENTRY's does. Only the save's own slot is written, not the
 * rest of World Tour as it is in memory. */
#define ENTRY_PAGE  0x088CCC38u
#define CHARACTER_RECORDS 0x09517E38u        /* the seven, in memory (WT_RECORDS below) */
#define LIST_CURSOR 9                        /* the page's s8: the slot in the middle of the list */
int store_backup(void);
static void world_tour_delete(int r) {
    if (r < 0 || r >= 7) return;
    if (!store_backup()) rt_warn("saves: no a3mx.bak");
    uint8_t *rec = store_wt_record(r);
    if (rec) memset(rec, 0, ENTRY_REC_SIZE);
    memset(HOST(CHARACTER_RECORDS + (uint32_t)r * ENTRY_REC_SIZE), 0, ENTRY_REC_SIZE);
    wt_boss_slot_cleared(r);
    /* an ENTRY slot made from it goes too (Dan, 2026-12-03: "if we delete the underlying character the
       assignment of that slot should also be removed"): cleared here, entry_delete_check unlinks it and
       saves the system data next frame */
    for (int k = 0; k < 6; k++) if (store_entry_links[k] == r) memset(HOST(ENTRY_RECORDS + (uint32_t)k * ENTRY_REC_SIZE), 0, ENTRY_REC_SIZE);
    show(SHOW_SAVING);
    if (store_write()) rt_log("saves: World Tour slot %d deleted", r + 1);
    else rt_warn("saves: World Tour slot %d deleted, not written", r + 1);
}
/* while DELETE's page runs as ENTRY's: the box on the slot ENTRY would go on with */
static int delete_page(Cpu *c, uint32_t arg, int after) {
    static int slot = -1;
    if (after) {
        if (RB(arg + 1) == 2 && box_open != BOX_DELETE) { slot = (int8_t)RB(arg + LIST_CURSOR); box_open = BOX_DELETE; box_cursor = 1; }
        return 0;
    }
    if (box_open != BOX_DELETE) return 0;
    int pick = box_keys(c);
    if (pick < 0 && box_open == BOX_DELETE) return 1;
    if (pick == 0) { sound(c, SOUND_OK); world_tour_delete(slot); }
    else if (pick == 1) sound(c, SOUND_BACK);
    box_open = BOX_NONE;
    WB(arg + 1, 1);                          /* the list again */
    return 1;
}

/* REMOVE ENTRY runs as the DELETE tab's page and DELETE as the ENTRY tab's (GAME + 6 changed while it
   runs, put back after); the tab chosen stays lit (translations_tabs.c asks saves_entry_tab_lit) */
static int lit_tab = -1;                     /* the tab lit while its page runs as another's, or -1 */
static int deleting;                         /* DELETE's page runs (as ENTRY's) */
int saves_entry_tab_lit(int tab) { return lit_tab >= 0 && (int8_t)RB(GAME_G + 114) == ENTRY_MODE ? lit_tab : tab; }
static void page_as(Cpu *c, int shown, int runs) {
    lit_tab = shown;
    WH(GAME_G + 6, (uint32_t)runs);
    page_start(c);
}

int saves_entry_menu(Cpu *c, uint32_t arg, int after) {
    if ((int8_t)RB(GAME_G + 114) != ENTRY_MODE) return 0;
    int tab = (int16_t)RH(GAME_G + 6);
    if ((int16_t)RH(GAME_G + 4) != 0)        /* a page runs */
        return deleting ? delete_page(c, arg, after) : 0;
    /* the page over: the tab put back at once, in the same frame (Dan, 2026-12-03: O out of DELETE showed
       MANAGE's help box for a frame) */
    if (lit_tab >= 0) { WH(GAME_G + 6, (uint32_t)lit_tab); lit_tab = -1; deleting = 0; return 0; }
    if (after) return 0;
    if (box_open == BOX_ENTRY) {
        int pick = box_keys(c);
        if (pick < 0) return 1;
        box_open = BOX_NONE;
        rt_log("saves: ENTRY tab: %s", pick ? "REMOVE ENTRY" : "ADD ENTRY");
        if (pick) page_as(c, TAB_ENTRY, TAB_DELETE);
        else page_start(c);
        return 1;
    }
    if (!(keys_new() & KEY_OK)) return 0;
    if (tab == TAB_ENTRY) {
        box_open = BOX_ENTRY; box_cursor = 0;
        sound(c, SOUND_OK);
        return 1;
    }
    if (tab == TAB_DELETE) { deleting = 1; page_as(c, TAB_DELETE, TAB_ENTRY); return 1; }
    return 0;
}
static void box_reset(void) { if ((int8_t)RB(GAME_G + 114) != ENTRY_MODE) { box_open = BOX_NONE; lit_tab = -1; deleting = 0; } }

/* ---------------------------------------------------------------- the three entry points */
/* The boot's auto-load (0x08816BBC, src/core/task/title.c step 3): 1 = loaded. With no save the game's
   defaults are made one (savestore.c), so it always loads. */
int saves_boot_load(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after) return 0;
    if (load_kind(c, KIND_SYSTEM) != 1) return 0;        /* (the game's own, as on the PSP) */
    rt_log("saves: system data loaded");
    c->r[2] = 1;
    return 1;
}

/* the system data saved now (sysdata.c: the way back to the MODE MENU): 1 when written */
int saves_save_system(void) { return save_kind(KIND_SYSTEM); }

/* The auto-save on the way back to the MODE MENU (0x0881725C, src/core/task/mode_menu.c SAVE_WAIT):
   5 saved, 6 failed (sysdata.c goes on without it). AUTO SAVE is always on: the row is gone. */
int saves_auto_save(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after) return 0;
    c->r[2] = save_kind(KIND_SYSTEM) ? 5 : 6;
    return 1;
}

/* World Tour's LOAD GAME: after the load the game draws a blue screen, then the LOAD DATA plates
   empty for a frame, before the list is filled. The screen is held black until then, the corner icon
   over it (Dan, 2026-12-03). (The frame kept as the hold starts already has the blue: faded out at once.) */
#define WT_LOAD_HOLD 6
void rt_hold_display(int frames);           /* main.c */
void rt_hold_display_fade(int frames);
/* The save task (0x08817834, a0 = 1 to save, a1 = the kind), as it ends after a save or a load that
   worked: step 0, the "completed" message and result 0 (exsetting.c and the game read them). */
int saves_save_task(Cpu *c, uint32_t saving, int after) {
    if (after) return 0;
    int kind = (int8_t)c->r[5];
    if (saving) {
        if (kind != KIND_SYSTEM && kind != KIND_WORLD_TOUR) { rt_log("saves: save of kind %d left to the game", kind); return 0; }
        int ok = save_kind(kind);
        WB(JOB + 8, 1); WB(JOB + 10, (uint8_t)kind);
        WB(JOB + 2, 0); WB(JOB + 4, ok ? MSG_SAVE_DONE : MSG_SAVE_FAIL); WB(JOB + 5, ok ? 0 : 0xFF);
        return 1;
    }
    if (kind != KIND_SYSTEM && kind != KIND_WORLD_TOUR && kind != KIND_ENTRY) { rt_log("saves: load of kind %d left to the game", kind); return 0; }
    if (kind == KIND_WORLD_TOUR && (int8_t)RB(0x08E75910u + 114) == 3)
        { rt_hold_display(WT_LOAD_HOLD); rt_hold_display_fade(1); }   /* World Tour's LOAD GAME: black, not the blue and the empty rows */
    if (load_kind(c, kind) != 1) return 0;               /* (the game's own, kept off screen by sysdata.c) */
    if (kind == KIND_WORLD_TOUR) wt_boss_loaded();       /* (a LOAD GAME: not saves_edit_check's load for SAVE's slot list, which keeps the character being played) */
    entry_loaded(kind);
    WB(JOB + 8, 0); WB(JOB + 10, (uint8_t)kind);
    WB(JOB + 2, 0); WB(JOB + 4, MSG_LOAD_DONE); WB(JOB + 5, 0);
    return 1;
}

/* ---------------------------------------------------------------- EDIT MODE's SAVE
 * EDIT MODE's SAVE card (the game's mode 14) runs a file object of its own (steps from 0x08A123F0): the
 * memory stick checked and the World Tour data loaded through the dialog loop 0x08818094 ("Checking
 * Memory Stick Duo..." / "Loading data..."), the slot list and its Yes / No (0x0883EE34), then the save
 * (0x0883E2AC: "Saving data...", "Save completed." until a press). Here the load and the save are made
 * directly (Dan, 2026-12-02: the transition seamless): the slot list follows the edit screen at once, and
 * after Yes the corner shows the save while the game goes on as after "Save completed.". World Tour's
 * SAVE (the game's mode 3, between fights) runs the same file object and goes the same way (0.289.0,
 * Dan: no memory stick text there either), except that X on "Data Saved" goes back to World Tour as the
 * game does, not to the MODE MENU. PSP original keeps every screen. */
#define MODE_WORLD_TOUR 3
#define MODE_EDIT    14
#define WT_RECORDS   0x09517E38u    /* the World Tour data's characters, 0x354 bytes each */
#define REC_SIZE     0x354u
#define SLOT_SETS    0x08A123D8u    /* a slot's three records, by the slot (+5) */
#define SLOT_COPY    0x09524AF0u    /* the slot's three records, as the slot list shows them */
void f_0880A39C(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void rt_hold_display(int frames);           /* main.c: the last frame kept on screen */
#define EDIT_HOLD    3                       /* frames: the screen the game draws before the next one is up */
#define ENTRY_SLOTS  0x09519588u             /* six 0x354-byte entries (+0 in use, +1 the character) */
#define EDIT_STATE   0x09517A78u             /* +858 the ISM-PLUS bits, +868 six words */
#define REC_ISM_PLUS 37
#define REC_WORDS    60
#define REC_EDITED_MARK 58                   /* s8: made or changed in EDIT MODE (chartags.c's icon) */
#define REC_STATS    38                      /* five s16 */
#define REC_ISM_OWNED 24                     /* u32: the ISM-PLUS bits bought (and again at +28), from the editor's +12 (0x088D4A38) */
#define G_ENTRY      144                     /* s8: the entry last played as */
#define FILE_OBJ     0x08B01FA3u             /* EDIT MODE's file object: +1 its step, +5 the slot */
static int edit_entry = -1;                  /* the ENTRY slot EDIT MODE is editing, or -1 (below) */
static int in_edit_mode(void) { return (int8_t)RB(GAME_G + 114) == MODE_EDIT; }

/* The kinds of character slot a save screen can list (Dan, 2026-12-03: tag them, so a new kind, such as
   one with colour choices, can be added later): where its records are, how many, and the save that
   keeps them. EDIT MODE's SAVE lists one kind; World Tour's is the game's own. */
enum { SLOTS_WORLD_TOUR, SLOTS_ENTRY };
static const struct slot_kind {
    const char *name;
    uint32_t records, count;                 /* 0x354-byte records */
    int save;                                /* KIND_WORLD_TOUR or KIND_SYSTEM */
} slot_kinds[] = {
    [SLOTS_WORLD_TOUR] = { "World Tour", WT_RECORDS, 7, KIND_WORLD_TOUR },
    [SLOTS_ENTRY]      = { "ENTRY",      ENTRY_SLOTS, 6, KIND_SYSTEM },
};

/* The slot list (0x0883EA28) shows the World Tour records, three from the slot (SLOT_SETS: slot k is
   records k, k + 1, k + 2 of seven). To list another kind, its records stand in for the World Tour
   ones while the list is up (the World Tour ones kept here and put back after), the rest cleared, and
   the slots' rows wrap within its own count (ENTRY 6: DATA 6 is followed by DATA 1, not DATA 7). */
static uint8_t wt_kept[7 * REC_SIZE];
static int wt_listing = -1;                  /* the kind standing in, or -1 */
static uint8_t sets_kept[6 * 3];
static void slots_list_kind(int kind) {
    const struct slot_kind *k = &slot_kinds[kind];
    if (kind == SLOTS_WORLD_TOUR || wt_listing >= 0) return;
    memcpy(wt_kept, HOST(WT_RECORDS), sizeof wt_kept);
    memset(HOST(WT_RECORDS), 0, sizeof wt_kept);
    memcpy(HOST(WT_RECORDS), HOST(k->records), k->count * REC_SIZE);
    memcpy(sets_kept, HOST(SLOT_SETS), sizeof sets_kept);   /* the rows wrap within the kind's own count */
    for (uint32_t set = 0; set < 6; set++)
        for (uint32_t r = 0; r < 3; r++) WB(SLOT_SETS + set * 3 + r, (uint8_t)((set + r) % k->count));
    wt_listing = kind;
}
static void slots_list_done(void) {
    if (wt_listing < 0) return;
    memcpy(HOST(WT_RECORDS), wt_kept, sizeof wt_kept);
    memcpy(HOST(SLOT_SETS), sets_kept, sizeof sets_kept);
    wt_listing = -1;
}
void saves_slots_frame(void) { if (wt_listing >= 0 && !in_edit_mode()) slots_list_done(); }   /* (any way out) */
/* the modes whose SAVE runs the file object: EDIT MODE's card and World Tour's SAVE */
static int in_file_save(void) { int m = (int8_t)RB(GAME_G + 114); return m == MODE_EDIT || m == MODE_WORLD_TOUR; }

/* around the dialog loop 0x08818094 (src/core/save/dialog.c): in EDIT MODE and World Tour the World Tour data loaded
   now, the loop's end calls made as it makes them, and its answer 1, "loaded": the file object goes
   straight to the slot list (0x0883E120). An answer of 0 is the PSP's "no data", whose next step
   (0x0883E258) clears the seven records, so the slot list showed NO DATA for every slot and the next
   save wrote over the earlier ones (Dan, 2026-12-03, SAVE-ISSUE.mp4). With no save, savestore.c's
   defaults are loaded, which are those cleared records. */
int saves_edit_check(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after || !in_file_save()) return 0;
    if (edit_entry >= 0 && in_edit_mode()) {            /* an ENTRY slot: nothing to load; the list shows the six ENTRY slots at it */
        slots_list_kind(SLOTS_ENTRY);
        WB(FILE_OBJ + 5, (uint8_t)edit_entry);
        WB(JOB + 2, 0); WB(JOB + 11, 1);
        rt_hold_display(EDIT_HOLD);
        c->r[2] = 1;
        return 1;
    }
    if (load_kind(c, KIND_WORLD_TOUR) != 1) return 0;   /* (the game's own, as on the PSP) */
    WB(JOB + 2, 0); WB(JOB + 11, 1);
    rt_hold_display(EDIT_HOLD);              /* (the edit screen until the slot list is drawn) */
    uint32_t keep[32], f12 = c->f[12]; memcpy(keep, c->r, sizeof keep);
    c->r[31] = 0x08818150u; f_0880A39C(c);
    c->r[31] = 0x08818158u; f_08822934(c);
    c->r[31] = 0x08818160u; f_08823304(c);
    memcpy(c->r, keep, sizeof keep); c->f[12] = f12;
    c->r[2] = 1;
    return 1;
}

/* around the save step 0x0883E2AC (src/core/task/fight_round.c), a0 the file object (+1 its step, +2
   the save's own step, +5 the slot, +12 the result). In EDIT MODE (0.285.0, Dan: no memory stick text,
   the icon while it saves, then "Data Saved" in the purple box until X, then back to the MODE MENU):
     0  the slot's first record marked (as the step does), the World Tour data saved, the corner shown;
        on to 1 with the box empty (saves_edit_saving, for translations_menu.c)
     1  waits while the icon shows (SHOW_FRAMES), then the slot's three records copied for the slot list
        (as a save that worked leaves them) and on to 2, the result 1 ("Data Saved": the box's caption,
        saves_edit_saved for translations_menu.c)
     2  the game's own: X (0x80) closes the file (+1 6); from that frame the picture on screen is held
        and fades to black until the MODE MENU is up (sysdata_edit_back), so the background behind the
        file screen is never seen.
   A failure goes to the log, and on as the game's failure goes (its file flag cleared at the press). */
static int edit_wt_character(void);
static uint32_t edit_wt_earned(void);
enum { EDIT_IDLE, EDIT_SAVING, EDIT_SAVED };
static int edit_phase;
static uint64_t edit_saved_from;
void sysdata_edit_back(void);                /* sysdata.c: the held picture fades to black, then the MODE MENU */
int saves_edit_saved(void) { return edit_phase == EDIT_SAVED && in_file_save(); }

/* translations_menu.c: the box kept empty while the icon shows (the game's "Saving data... Please do
   not turn off the PSP..." is the memory stick's, and its "Save completed." comes too soon) */
int saves_edit_saving(void) { return edit_phase == EDIT_SAVING && in_file_save(); }

int saves_edit_save(Cpu *c, uint32_t m, int after) {
    (void)c;
    if (!in_file_save()) { edit_phase = EDIT_IDLE; return 0; }
    int step = (int8_t)RB(m + 2);
    if (after) {
        if (edit_phase == EDIT_SAVED && (int8_t)RB(m + 1) == 6) { edit_phase = EDIT_IDLE; slots_list_done(); if (in_edit_mode()) sysdata_edit_back(); }
        return 0;
    }
    if (step == 0 && edit_entry >= 0 && in_edit_mode()) {   /* the edited entry back into its ENTRY slot */
        uint32_t side = (RB(GAME_G + 53) & 1) ? 0x092E3EA0u : 0x092E4338u, block = RW(side + 784);
        WB(block + REC_ISM_PLUS, RB(EDIT_STATE + 858));
        for (uint32_t i = 0; i < 6; i++) WW(block + REC_WORDS + 4 * i, RW(EDIT_STATE + 868 + 4 * i));
        /* a World Tour character edited stays one (Dan, 2026-12-03): the edit's mark (+58, set by 0x088D4A38
           as EDIT MODE keeps the stats) as the slot had it */
        WB(block + REC_EDITED_MARK, RB(ENTRY_SLOTS + (uint32_t)edit_entry * REC_SIZE + REC_EDITED_MARK));
        if (edit_wt_character()) {           /* its stats as they were, and what it earned kept in +28 */
            memcpy(HOST(block + REC_STATS), HOST(ENTRY_SLOTS + (uint32_t)edit_entry * REC_SIZE + REC_STATS), 10);
            WW(block + REC_ISM_OWNED + 4, edit_wt_earned());
            rt_log("saves: World Tour character's ISM-PLUS %08X of %08X", RW(block + REC_ISM_OWNED), edit_wt_earned());
        }
        int origin = entry_link_of(edit_entry);   /* (before the slot changes: an old one is found by its record) */
        memcpy(HOST(ENTRY_SLOTS + (uint32_t)edit_entry * REC_SIZE), HOST(block), REC_SIZE);
        if (wt_listing == SLOTS_ENTRY) memcpy(HOST(WT_RECORDS + (uint32_t)edit_entry * REC_SIZE), HOST(block), REC_SIZE);
        if (origin >= 0) {                                  /* and back into its World Tour slot (saved with the system data below: one a3mx.dat) */
            memcpy(store_wt_record(origin), HOST(block), REC_SIZE);
            memcpy(wt_listing >= 0 ? wt_kept + (uint32_t)origin * REC_SIZE : HOST(WT_RECORDS + (uint32_t)origin * REC_SIZE), HOST(block), REC_SIZE);
            rt_log("saves: ENTRY slot %d saved to World Tour slot %d too", edit_entry + 1, origin + 1);
        }
        int ok = save_kind(slot_kinds[SLOTS_ENTRY].save);
        rt_log("saves: EDIT MODE saved ENTRY slot %d", edit_entry + 1);
        edit_saved_from = rt_vblank_count();
        WB(m + 12, ok ? 1 : 0xFF);
        WB(m + 2, ok ? 1 : 2);
        edit_phase = ok ? EDIT_SAVING : EDIT_SAVED;
        return 1;
    }
    if (step == 0) {
        int slot = (int8_t)RB(m + 5);
        WB(WT_RECORDS + (uint32_t)(int8_t)RB(SLOT_SETS + (uint32_t)slot * 3) * REC_SIZE, 1);
        if (in_edit_mode()) wt_boss_edit_saved((int8_t)RB(SLOT_SETS + (uint32_t)slot * 3));
        int ok = save_kind(KIND_WORLD_TOUR);
        edit_saved_from = rt_vblank_count();
        WB(m + 12, ok ? 1 : 0xFF);
        WB(m + 2, ok ? 1 : 2);
        edit_phase = ok ? EDIT_SAVING : EDIT_SAVED;
        return 1;
    }
    if (step == 1 && edit_phase == EDIT_SAVING) {
        if (rt_vblank_count() < edit_saved_from + SHOW_FRAMES) return 1;
        int slot = (int8_t)RB(m + 5);
        for (uint32_t k = 0; k < 3; k++)
            memcpy(HOST(SLOT_COPY + k * REC_SIZE), HOST(WT_RECORDS + (uint32_t)(int8_t)RB(SLOT_SETS + (uint32_t)slot * 3 + k) * REC_SIZE), REC_SIZE);
        WB(m + 2, 2);
        edit_phase = EDIT_SAVED;
        return 1;
    }
    return 0;
}

/* ---------------------------------------------------------------- EDIT MODE and the ENTRY slots
 * (Dan, 2026-12-03: option 1) EDIT MODE's select shows the six ENTRY boxes as the other selects do
 * (row 6: the game hides them in EDIT MODE and World Tour, 0x088A06D8). Picking a filled one copies the
 * entry into the side's block and keeps its number at GAME +144 (0x088A2ED8, as everywhere); the
 * select's end (0x088A2134) would then put the ISM's starting stats back into the block, so for an
 * entry the block is the entry again afterwards, and its ISM-PLUS (+37, six words from +60) is what
 * the edit screen starts from (0x09517A78 +858, +868, as World Tour's load sets them). SAVE then writes
 * the block back into that same ENTRY slot and saves the system data (edit_entry). */
int saves_edit_entries_shown(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after || !in_edit_mode()) return 0;
    c->r[2] = 1;
    return 1;
}
int saves_edit_side_pick(Cpu *c, uint32_t g, int after) {
    (void)g;
    static int k = -1;
    if (!in_edit_mode()) { edit_entry = -1; return 0; }
    uint32_t side = (RB(GAME_G + 53) & 1) ? 0x092E3EA0u : 0x092E4338u, block = RW(side + 784);
    if (!after) {
        k = (int8_t)RB(GAME_G + G_ENTRY);
        uint32_t e = ENTRY_SLOTS + (uint32_t)k * REC_SIZE;
        if (k < 0 || k > 5 || !block || !RB(e) || memcmp(HOST(block), HOST(e), REC_SIZE)) k = -1;
        return 0;
    }
    edit_entry = k;
    if (k < 0) return 0;
    memcpy(HOST(block), HOST(ENTRY_SLOTS + (uint32_t)k * REC_SIZE), REC_SIZE);
    WB(EDIT_STATE + 858, RB(block + REC_ISM_PLUS));
    for (uint32_t i = 0; i < 6; i++) WW(EDIT_STATE + 868 + 4 * i, RW(block + REC_WORDS + 4 * i));
    rt_log("saves: EDIT MODE edits ENTRY slot %d", k + 1);
    return 0;
}
/* around the stat editor's start (0x088D4430, a0 its object: +6 0 on its first frame). Its first frame
   puts the ISM's starting stats in the editor (0x09525DA0: +20 the five stats, +30 their floor, +4 the
   points) and in the block (+38). For an ENTRY slot the entry's own stats go back on top, paid for as
   the editor charges a raise (2 points a step to 100, 3 to 120, 4 above: 0x088D465C), so the points
   left are those the entry had and lowering a stat gives them back. The ISM-PLUS bought (record +24,
   the editor's +12 and its count +44) come back too, their costs taken off the points the same way. */
#define STAT_EDITOR  0x09525DA0u
#define ISM_CELLS    26                      /* the ISM-PLUS grid's cells (0x088D5310) */
#define ISM_CELL_BITS  0x08A3E850u           /* u8 by cell: its bit */
#define ISM_CELL_COSTS 0x08A3E810u           /* s16 by cell: its cost */
static uint32_t stat_cost(int v) { return v < 101 ? 2 : v < 121 ? 3 : 4; }
static int bit_count(uint32_t v) { int n = 0; for (; v; v &= v - 1) n++; return n; }

/* A World Tour character in EDIT MODE (Dan, 2026-12-03: 0.294.0): only its ISM-PLUS setup changes, so
   it need not go back into World Tour to change it. It is an ENTRY slot without EDIT MODE's mark (+58).
   Its stats stay (the stat editor's floors at them and no points), and the ISM-PLUS grid offers only the
   ISM-PLUS it has earned (record +24, and +28), free: switched off ones stay earned in +28, which the
   save keeps (saves_edit_save), while +24 is the setup it fights with. */
static int edit_wt_character(void) {
    return edit_entry >= 0 && in_edit_mode() && RB(ENTRY_SLOTS + (uint32_t)edit_entry * REC_SIZE) &&
           !RB(ENTRY_SLOTS + (uint32_t)edit_entry * REC_SIZE + REC_EDITED_MARK);
}
/* chartags.c: the level of the character EDIT MODE is editing (record +4, the level less 1), and whether
   EDIT MODE made it (+58); a new character is level 1, EDIT MODE's own (Dan, 2026-12-04) */
int saves_edit_character(int *edit_made) {
    if (edit_entry >= 0 && in_edit_mode() && RB(ENTRY_SLOTS + (uint32_t)edit_entry * REC_SIZE)) {
        uint32_t e = ENTRY_SLOTS + (uint32_t)edit_entry * REC_SIZE;
        *edit_made = (int8_t)RB(e + REC_EDITED_MARK) != 0;
        return RB(e + 4) + 1;
    }
    *edit_made = 1;
    return 1;
}
/* chartags.c, wt_boss_view.c: the ENTRY slot EDIT MODE is editing (from ENTRY MODE or after World Tour),
   0 for a new character */
uint32_t saves_edit_record(void) {
    if (edit_entry < 0 || !in_edit_mode()) return 0;
    uint32_t e = ENTRY_SLOTS + (uint32_t)edit_entry * REC_SIZE;
    return RB(e) ? e : 0;
}
static uint32_t edit_wt_earned(void) {
    uint32_t e = ENTRY_SLOTS + (uint32_t)edit_entry * REC_SIZE;
    return RW(e + REC_ISM_OWNED) | RW(e + REC_ISM_OWNED + 4);
}

/* around the ISM-PLUS grid (0x088D5310): for a World Tour character a cell switches on or off without
   points or the grid's limit of 12 (the points it had and the count put back after), and only its
   earned cells can be on */
int saves_edit_ism_grid(Cpu *c, uint32_t a0, int after) {
    (void)c; (void)a0;
    static uint32_t points;
    if (!edit_wt_character()) return 0;
    if (!after) {
        points = RW(STAT_EDITOR + 4);
        WW(STAT_EDITOR + 4, 0x7FFFFFFFu);
        WB(STAT_EDITOR + 44, 0);
        return 0;
    }
    uint32_t owned = RW(STAT_EDITOR + 12) & edit_wt_earned();
    WW(STAT_EDITOR + 12, owned);
    WB(STAT_EDITOR + 44, (uint8_t)bit_count(owned));
    WW(STAT_EDITOR + 4, points);
    return 0;
}
int saves_edit_stats(Cpu *c, uint32_t a0, int after) {
    (void)c;
    static int first;
    if (!after) {
        first = RH(a0 + 6) == 0;
        if (edit_entry < 0 && in_edit_mode()) {   /* a new S-ISM character: on its panel before the editor reads its ISM */
            void wt_sism_record_panel(uint32_t rec);       /* wt_boss.c */
            uint32_t side = (RB(GAME_G + 53) & 1) ? 0x092E3EA0u : 0x092E4338u;
            if (RW(side + 784)) wt_sism_record_panel(RW(side + 784));
        }
        return 0;
    }
    if (!first || edit_entry < 0 || !in_edit_mode()) return 0;
    uint32_t side = (RB(GAME_G + 53) & 1) ? 0x092E3EA0u : 0x092E4338u, block = RW(side + 784);
    uint32_t e = ENTRY_SLOTS + (uint32_t)edit_entry * REC_SIZE;
    int32_t points = (int32_t)RW(STAT_EDITOR + 4);
    for (uint32_t i = 0; i < 5; i++) {
        int v = (int16_t)RH(e + REC_STATS + 2 * i), floor = (int16_t)RH(STAT_EDITOR + 30 + 2 * i);
        if (v < floor && !edit_wt_character()) v = floor;
        for (int s = floor + 1; s <= v; s++) points -= (int32_t)stat_cost(s);
        WH(STAT_EDITOR + 20 + 2 * i, (uint16_t)v);
        WH(block + REC_STATS + 2 * i, (uint16_t)v);
    }
    if (edit_wt_character()) {               /* a World Tour character: stats as World Tour made them, no points */
        for (uint32_t i = 0; i < 5; i++) WH(STAT_EDITOR + 30 + 2 * i, RH(STAT_EDITOR + 20 + 2 * i));
        uint32_t owned = RW(e + REC_ISM_OWNED);
        WW(STAT_EDITOR + 12, owned);
        WW(STAT_EDITOR + 16, edit_wt_earned());             /* the grid offers only what it has earned */
        WB(STAT_EDITOR + 44, (uint8_t)bit_count(owned));
        WW(STAT_EDITOR + 4, 0);
        rt_log("saves: EDIT MODE: ENTRY slot %d is a World Tour character (ISM-PLUS only)", edit_entry + 1);
        return 0;
    }
    uint32_t owned = RW(e + REC_ISM_OWNED), counted = 0;   /* the ISM-PLUS cells bought, paid as 0x088D5310 does */
    int n = 0;
    for (uint32_t cell = 0; cell < ISM_CELLS; cell++) {
        uint32_t bit = 1u << (RB(ISM_CELL_BITS + cell) & 31);
        if (!(owned & bit) || (counted & bit)) continue;
        counted |= bit; n++;
        points -= (int16_t)RH(ISM_CELL_COSTS + 2 * cell);
    }
    WW(STAT_EDITOR + 12, owned);
    WB(STAT_EDITOR + 44, (uint8_t)n);
    WW(STAT_EDITOR + 4, (uint32_t)(points < 0 ? 0 : points));
    return 0;
}

/* EDIT MODE's slot list (0x0883EE34, a0 the file object: +1 its step, +2 the list's): editing an ENTRY
   slot there is nothing to pick, so the file goes on to its save step (4, 0x0883E2AC) at once */
int saves_edit_slot_list(Cpu *c, uint32_t o, int after) {
    (void)c;
    if (after || edit_entry < 0 || !in_edit_mode()) return 0;
    WB(o + 1, 4); WB(o + 2, 0);
    rt_hold_display(EDIT_HOLD);
    return 1;
}

/* ---------------------------------------------------------------- drawing the corner
 * Textured quads through the game's 2D library, as padicons.c draws the MODE MENU's: our 16-bit
 * texture on page 0x3B only while drawing, layer 22. The words are in the game's own font (font 1, as
 * translations_menu.c draws its captions) and in the language chosen (assets/translations, section
 * [saves]: SAVING..., LOADING..., SAVE FAILED). */
void f_089E0CF4(Cpu *c);
void f_089E1618(Cpu *c);
const char *translations_text_of(const char *english);   /* translations.c (the English when it is off) */
int translations_generation(void);
#define PAGES      0x08B0C334u
#define TEXT_TEXTURES 0x08A05080u
#define OUR_PAGE   0x3B                      /* a page of its own (0x3C - 0x3E are translations_menu.c, padicons.c, selectscreen.c) */
#define LAYER      22
#define TEX_W      256
#define TEX_H      256
#define GLYPH_W    8
#define GLYPH_H    16
#define FONT_SET_H 144                       /* font 1's sheet: a colour set every 144 rows; colour 9's shapes */
#define FONT1_Y    32
#define WORD_MAX   (TEX_W / GLYPH_W)         /* letters a word can have */
#define EDGE       4                         /* from the bottom right, in the 2D library's units */
#define GRID_W     384
#define GRID_H     224

static const char *const words[] = { "SAVING...", "LOADING..." };   /* without the icon, by SHOW_ - 1, v = GLYPH_H * i */
static int word_w[4 + BOX_WORDS];            /* (2, 3: loaded_words, at v = GLYPH_H * (2 + i); 4 on: box_words) */


static uint16_t c5551(uint32_t rgb) { return (uint16_t)(0x8000 | ((rgb >> 19) & 31) | (((rgb >> 11) & 31) << 5) | (((rgb >> 3) & 31) << 10)); }
static void texel(uint32_t m, int u, int v, uint16_t px) { if (u >= 0 && u < TEX_W && v >= 0 && v < TEX_H) WH(m + (uint32_t)((v * TEX_W + u) * 2), px); }

/* a texel of font 1's glyph for ch (as translations_menu.c reads it: colour 9's shapes) */
static uint16_t font1(int ch, int x, int y) {
    int i = ch - '!';
    if (i < 0 || i >= 96) return 0;
    int v = FONT_SET_H * 9 + FONT1_Y + (i / 32) * GLYPH_H + y, u = (i % 32) * GLYPH_W + x;
    uint32_t l = RW(TEXT_TEXTURES), pg = RW(l + 12u * (uint32_t)(v >> 8) + 8), t = RW(PAGES + 0x18u * pg);
    return t ? (uint16_t)RH(t + (uint32_t)(((v & 255) * 256 + u) * 2)) : 0;
}
/* the word in the language, white on a dark outline, at v: its width in texels; 0 while the font is not
   loaded yet (made again next time) */
static int word(uint32_t m, const char *english, int v) {
    const char *w = translations_text_of(english);
    int n = (int)strlen(w);
    if (n > WORD_MAX) n = WORD_MAX;
    for (int y = 0; y < GLYPH_H; y++) for (int u = 0; u < TEX_W; u++) texel(m, u, v + y, 0);
    int drawn = 0;
    for (int i = 0; i < n; i++) for (int y = 0; y < GLYPH_H; y++) for (int x = 0; x < GLYPH_W; x++) {
        uint16_t p = font1((unsigned char)w[i], x, y);
        if (!(p >> 15)) continue;
        drawn = 1;
        int r = p & 31, g = (p >> 5) & 31, b = (p >> 10) & 31, l = (r * 77 + g * 150 + b * 29) >> 8;
        texel(m, i * GLYPH_W + x, v + y, l >= 14 ? c5551(0xFFFFFF) : c5551(0x404050));
    }
    return drawn ? n * GLYPH_W : 0;
}

static uint32_t tex, desc, list, prim;
static int words_for = -1;        /* the language generation the words were made in */
static int make(void) {
    if (!tex) {
        uint32_t m = rt_alloc_ext(TEX_W * TEX_H * 2 + 0x100, 256, "save corner");
        if (!m) return 0;
        memset(HOST(m), 0, TEX_W * TEX_H * 2);
        tex = m;
        desc = m + TEX_W * TEX_H * 2;
        list = desc + 0x48; prim = list + 0x18;
        memcpy(HOST(desc), HOST(RW(PAGES + 0x14)), 0x44);   /* like page 0's (16-bit 5551) */
        WW(desc, OUR_PAGE); WW(desc + 4, 0); WW(desc + 0x18, 0x01000000); WW(desc + 0x24, TEX_W); WW(desc + 0x28, TEX_H);
        uint32_t d0 = RW(TEXT_TEXTURES);
        WW(list + 8, RW(d0)); WW(list + 12, RW(d0 + 4)); WW(list + 16, OUR_PAGE);
        WW(list, list + 8); WW(list + 4, 1);
    }
    int gen = FEATURE(TRANSLATIONS) ? translations_generation() : 0;
    if (gen != words_for) {
        int ok = 1;
        for (int i = 0; i < 2; i++) ok &= (word_w[i] = word(tex, words[i], GLYPH_H * i)) > 0;
        for (int i = 0; i < 2; i++) ok &= (word_w[2 + i] = word(tex, loaded_words[i], GLYPH_H * (2 + i))) > 0;
        for (int i = 0; i < BOX_WORDS; i++) ok &= (word_w[4 + i] = word(tex, box_words[i], GLYPH_H * (4 + i))) > 0;
        if (ok) words_for = gen;
    }
    return 1;
}

static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float ffrom(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
/* texels u0, v0 (w x h) drawn at x0, y0 on screen, dw x dh */
static void quad(Cpu *c, int x0, int y0, int dw, int dh, int u0, int v0, int w, int h) {
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x1 = x0 + dw, y1 = y0 + dh, u1 = u0 + w, v1 = v0 + h;
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, 0xFFFFFFFFu);
    WH(uv + 0, u0); WH(uv + 2, v0); WH(uv + 4, u1); WH(uv + 6, v0); WH(uv + 8, u1); WH(uv + 0xA, v1); WH(uv + 0xC, u0); WH(uv + 0xE, v1);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(LAYER);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

/* ENTRY MODE's box, over the tab's purple help box (92 - 387 across and 129 - 232 down on the 480 x 272
   screen for ENTRY's; on this screen the 2D library's units are a pixel across, 48 from the left, and
   1.13 pixels down): a purple box with a pink edge, its words in rows, the answer chosen on pink */
#define BOX_MID_X  192
#define BOX_MID_Y  151
#define BOX_MIN_W  296
#define BOX_MIN_H  91
#define BOX_ROW    20                        /* a row of words, in the 2D library's units */
#define BOX_PAD    12
/* a plain quad in one colour (ABGR, its alpha see-through), untextured */
static void solid(Cpu *c, float sx, float sy, float ox, float oy, int x, int y, int w, int h, uint32_t abgr) {
    int X0 = (int)(x * sx + ox + 0.5f), Y0 = (int)(y * sy + oy + 0.5f), X1 = (int)((x + w) * sx + ox + 0.5f), Y1 = (int)((y + h) * sy + oy + 0.5f);
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    WH(xy + 0, X0); WH(xy + 2, Y0); WH(xy + 4, X1); WH(xy + 6, Y0); WH(xy + 8, X1); WH(xy + 0xA, Y1); WH(xy + 0xC, X0); WH(xy + 0xE, Y1);
    for (int i = 0; i < 4; i++) { WW(col + 4u * (uint32_t)i, abgr); WW(uv + 4u * (uint32_t)i, 0); }
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x00000060u; c->f[12] = fbits(LAYER);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}
#define BOX_FILL   0x80840084u               /* ABGR: the help boxes' purple, half see-through as theirs */
#define BOX_LIT    0xFFAD009Cu               /* the chosen tab's pink */
#define BAR_EDGE   24                        /* a list answer's bar: the box's width less this each side */
/* word i centred at (mx, my) in the 2D library's units */
static void box_word(Cpu *c, float sx, float sy, float ox, float oy, int i, int mx, int my) {
    int ww = word_w[4 + i];
    int X = (int)(mx * sx + ox + 0.5f) - ww / 2, Y = (int)(my * sy + oy + 0.5f) - GLYPH_H / 2;
    quad(c, X, Y, ww, GLYPH_H, 0, GLYPH_H * (4 + i), ww, GLYPH_H);
}
static int units(int texels, float sx) { return (int)(texels / sx + 0.5f); }
static void box_draw(Cpu *c, float sx, float sy, float ox, float oy) {
    int lines[4], n = 0, answers[2], side = 0;          /* side: the answers side by side */
    if (box_open == BOX_ENTRY) { answers[0] = W_ADD; answers[1] = W_REMOVE; }
    else { lines[n++] = W_ASK; lines[n++] = W_LOST; answers[0] = W_YES; answers[1] = W_NO; side = 1; }
    int widest = 0;
    for (int i = 0; i < n; i++) if (units(word_w[4 + lines[i]], sx) > widest) widest = units(word_w[4 + lines[i]], sx);
    int aw = 0;
    for (int i = 0; i < 2; i++) if (units(word_w[4 + answers[i]], sx) > aw) aw = units(word_w[4 + answers[i]], sx);
    aw += 16;
    if ((side ? aw * 2 + 16 : aw) > widest) widest = side ? aw * 2 + 16 : aw;
    int rows = n + (side ? 1 : 2) + (n ? 1 : 0);       /* a gap row between the question and the answers */
    int w = widest + BOX_PAD * 2, h = rows * BOX_ROW + BOX_PAD * 2;
    if (w < BOX_MIN_W) w = BOX_MIN_W;
    if (h < BOX_MIN_H) h = BOX_MIN_H;
    int x = BOX_MID_X - w / 2, y = BOX_MID_Y - h / 2;
    if (box_open != BOX_ENTRY) solid(c, sx, sy, ox, oy, x, y, w, h, BOX_FILL);   /* (ENTRY's sits on the help box itself, its words hidden) */
    /* the pink bars long enough for any language's words (Dan, 2026-12-03) */
    int bar = side ? (w - BAR_EDGE * 2 - 16) / 2 : w - BAR_EDGE * 2;
    if (bar > aw) aw = bar;
    int row_y = BOX_MID_Y - (rows * BOX_ROW) / 2 + BOX_ROW / 2;
    for (int i = 0; i < n; i++, row_y += BOX_ROW) box_word(c, sx, sy, ox, oy, lines[i], BOX_MID_X, row_y);
    if (n) row_y += BOX_ROW;
    for (int i = 0; i < 2; i++) {
        int mx = side ? BOX_MID_X + (i ? 1 : -1) * (aw / 2 + 8) : BOX_MID_X, my = side ? row_y : row_y + i * BOX_ROW;
        if (i == box_cursor) solid(c, sx, sy, ox, oy, mx - aw / 2, my - BOX_ROW / 2 + 1, aw, BOX_ROW - 2, BOX_LIT);
        box_word(c, sx, sy, ox, oy, answers[i], mx, my);
    }
}

/* selectscreen.c, after the text pass, every frame: the corner while a save or a load is showing */
#define LOADED_MID_X 192                     /* on the 2D library's 384 x 224: centred, between the purple box */
#define LOADED_MID_Y 176                     /* and the tabs */
void saves_indicator_draw(Cpu *c) {
    int loaded = loaded_what >= 0 && rt_vblank_count() <= loaded_until && (int8_t)RB(0x08E75910u + 114) == ENTRY_MODE;
    if (!loaded) loaded_what = -1;
    int corner = !rt_overlay_has_picture() && saves_showing();               /* the icon: the overlay, below */
    int boxed = box_open != BOX_NONE && (int8_t)RB(0x08E75910u + 114) == ENTRY_MODE;
    if ((!loaded && !corner && !boxed) || !make()) return;
    uint32_t keep_r[32], keep_f12 = c->f[12]; memcpy(keep_r, c->r, sizeof keep_r);
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
    WW(e, tex); WW(e + 4, tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, desc);
    c->r[4] = list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    int right = (int)((GRID_W - EDGE) * sx + ox + 0.5f), bottom = (int)((GRID_H - EDGE) * sy + oy + 0.5f);   /* the 2D library's 384 x 224, as padicons.c */
    if (corner) {
        int i = show_what - 1, ww = word_w[i];
        quad(c, right - ww, bottom - GLYPH_H, ww, GLYPH_H, 0, GLYPH_H * i, ww, GLYPH_H);
    }
    if (loaded) {
        int i = 2 + loaded_what, ww = word_w[i];
        int mx = (int)(LOADED_MID_X * sx + ox + 0.5f), my = (int)(LOADED_MID_Y * sy + oy + 0.5f);
        quad(c, mx - ww / 2, my - GLYPH_H / 2, ww, GLYPH_H, 0, GLYPH_H * i, ww, GLYPH_H);
    }
    if (boxed) box_draw(c, sx, sy, ox, oy);
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int k = 0; k < 6; k++) WW(e + 4u * (uint32_t)k, keep_page[k]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}

/* ---------------------------------------------------------------- the icon, as an overlay
 * The save / load icon is Dan's gold V-sign hand (0.280.0, in place of the fight's V win mark, which the
 * game uses everywhere): assets/extensions/saves/save_icon.png, beside assets/<region>: Dan's 16 x 16
 * pixel art, each pixel 4 wide and 5 high (64 x 80), as he shows it (0.285.0: redone from his picture,
 * without the stray red pixel the first one had between the fingers). It is drawn by the platform over each frame as it is shown (overlay.h), not by
 * the game, so it stays up through fades, black screens and held frames while a save or a load
 * happens. Growing a little and back once a second. Without the picture the corner shows the words. */
#define ICON_FILE  "extensions/saves/save_icon.png"
#define ICON_SIZE  28.0f                     /* its height on the 480 x 272 screen, before the pulse */
#define ICON_PULSE 0.15f                     /* it grows by this much and back, once a second */
#define ICON_X     (480.0f - 17.0f)          /* its centre, bottom right, with room to grow */
#define ICON_Y     (272.0f - 18.0f)
extern char rt_assets_root[1024];

static float place_x, place_y, place_size, place_alpha;   /* saves_icon_place: elsewhere for a while (bootmsg.c) */
static uint64_t place_until;

static int overlay_state(RtOverlay *o) {
    if (!FEATURE(SAVES) || !saves_showing()) return 0;
    float t = (float)(rt_vblank_count() - show_from) / 60.0f;
    float s = 1.0f + ICON_PULSE * 0.5f * (1.0f - cosf(t * 6.2831853f));   /* from its own size, never smaller */
    int placed = rt_vblank_count() <= place_until;
    o->x = placed ? place_x : ICON_X;
    o->y = placed ? place_y : ICON_Y;
    o->size = (placed ? place_size : ICON_SIZE) * s;
    o->alpha = placed ? place_alpha : 1.0f;
    return 1;
}

static void overlay_start(void) {
    static int tried;
    if (tried || !rt_assets_root[0]) return;
    tried = 1;
    char base[1024], path[1200], err[128];
    snprintf(base, sizeof base, "%s", rt_assets_root);
    char *slash = strrchr(base, '/'), *back = strrchr(base, '\\');
    if (back > slash) slash = back;
    if (!slash) return;
    *slash = 0;                                                       /* assets/ */
    snprintf(path, sizeof path, "%s/%s", base, ICON_FILE);
    PngImage img;
    if (png_decode_file(path, &img, err, sizeof err) != 0) { rt_log("saves: no icon (%s: %s): the words instead", path, err); return; }
    rt_overlay_picture(img.rgba, img.w, img.h);
    png_free(&img);
    rt_overlay_source(overlay_state);
}

/* bootmsg.c: the icon at X, Y (its centre on the 480 x 272 screen), SIZE high, ALPHA solid, for FRAMES */
void saves_icon_place(float x, float y, float size, float alpha, int frames) {
    overlay_start();
    place_x = x; place_y = y; place_size = size; place_alpha = alpha;
    place_until = rt_vblank_count() + (uint64_t)frames;
}
