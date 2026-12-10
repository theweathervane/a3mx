/* a3mx.cfg: every setting, by name, in sections. Written by the program (OPTION MODE screens, the
 * game's saves, closing); it can also be edited by hand while the program is closed.
 *
 *   [ex setting]     the project's own options (OPTION MODE > EX. SETTING; PRIORITY: docs/PLAYERS.md), and
 *                    the extensions switched there (EX. GAME, EX. DISPLAY: ext_features.h's keys)
 *   [cheats and unlocks]  EX. SETTING's UNLOCKS, FIGHTERS and EXP pages (cheats_unlocks.c)
 *   [game option]    OPTION MODE > GAME OPTION
 *   [screen setting] OPTION MODE > SCREEN SETTING
 *   [p1 config] .. [p4 config]   OPTION MODE > PLAYER CONFIG: each button's attack (names as on the
 *                    screen, or 0-54), COMMAND, TYPE and RAPID. L2 / R2 and player 4 are the project's own
 *   [progress]       unlock bits as the save earned them (cheats_unlocks.c forces more without saving them)
 *
 * The game keeps the settings in its options block (0x08A058A0, the system data's first piece:
 * savestore.c); here each one is a byte (or two) in it:
 *   +0x3C difficulty 0-7   +0x3D time (30 60 99 INFINITE)   +0x3E rounds (1 3 5)
 *   +0x40 damage 0-3 (and +0x42)   +0x43 speed TURBO1-7 (0: NORMAL / FREE1 / FREE2 by +0x44)
 *   +0x45 S.C. gauge (0 MAX)   +0x58 screen size (NORMAL WIDE, and +0x62)   +0x1FC BGM volume 0-15
 *   +0x1FD S.E. volume   +0x1FE wallpaper (NONE 01-10)   +0x1FF player side (1P 2P)
 *   +0x204 mode select (OFF ON)   +0x52 unlocks   +0x200 ISM-Pluses   +20 * p: player p's buttons
 */
#include "rt.h"
#include "ext_features.h"
#define SHADER_TABLE_ONLY
#include "shader.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int rt_vsync = 1;                             /* [screen setting] vsync: wait for the monitor (no tearing); ON when missing */
int rt_filter = 0;                            /* [screen setting] filter: filter_get's index (shader.h); OFF when missing */
static char filter_kept[1100];                /* a filter= not offered this run (its catalogue or folder gone): written back as it was while FILTER stays OFF */
int rt_hud_edges = 1;                         /* [screen setting] hud_messages: WIDE NATIVE's fight messages and Survival timer at the 16:9 edges (EDGES: 1) or on the 4:3 picture (4:3: 0); EDGES when missing */
int rt_frame_timing = 2;                     /* [screen setting] frame_timing: 2 AUTO (pacing.c picks), 1 SMOOTH (60.00 Hz), 0 ORIGINAL (59.94 Hz); AUTO when missing */
int rt_original_tiles = 1;                    /* [ex setting] original_tiles: EX. DISPLAY's ORIGINAL TILES (ON: the game's menu tiles; OFF: ours, tiles.c, in the language) */
int rt_fps_counter = 0;                       /* [ex setting] fps_counter: EX. DISPLAY's FPS COUNTER (fpscounter.c: the frames shown each second, above the clock) */
int rt_health_gradient = 1;                   /* [ex setting] health_gradient: EX. DISPLAY's HEALTH GRADIENT (ON: the PSP's shading; OFF: solid, hud_health_solid) */
int rt_health_bars = 2;                       /* [ex setting] health_bars: EX. MODES's HEALTH BARS (2X DRAMATIC BATTLE, twox.c): 0 NORMAL, one a side, switching as DRAMATIC BATTLE's; 1 MULTI, a bar for each fighter; 2 MULTI NARROW, the same, thinner (Dan, 7 Dec; separated_bars OFF / ON before 0.297.2); MULTI NARROW by default from 0.311.0 (Dan: the new modes want it) */
extern const char *const health_bars_names[];   /* exsetting.c: NORMAL, MULTI, MULTI NARROW */
int rt_join_in[4] = { 0, 0, 0, 0 }, rt_virtual_psps = 1;   /* EX. SETTING: 1P - 4P PRIORITY (4P: 2X DRAMATIC BATTLE's fourth fighter), PLAYER (1) or COM (0): docs/PLAYERS.md */
extern int rt_wt_final_bison;              /* wt_boss.c: EX. WORLD TOUR > FINAL M.BISON */
extern int rt_edit_final_bison;            /* wt_boss.c: EX. EDIT MODE > FINAL M.BISON */
extern int rt_hawk_walkback;              /* anthology.c: EX. SETTING > T.HAWK WALKBACK */
extern int rt_alpha_select, rt_sism_select, rt_sism_presentation, rt_alpha_presentation;   /* anthology_select.c: ALPHA SELECT, S-ISM SELECT, S-ISM / ALPHA PRESENTATION */
extern int rt_l2[8], rt_r2[8];
extern uint8_t rt_pad_config[5][20];         /* playercfg.c: P4 - P8 CONFIG */
extern int rt_cheat_health[4], rt_cheat_guard[4], rt_cheat_super[4], rt_cheat_mash[4], rt_cheat_wt[5], rt_cheat_edit[5];   /* cheats_unlocks.c */
#include "unlocks.h"
extern int rt_unlock[UNLOCK_COUNT];
static const char *const unlock_keys[UNLOCK_COUNT] = { "shin_akuma", "final_m_bison", "ex_balrog", "shin_akuma_battle", "battle_variants", "edit_mode_points", "ism_plus" };
static const char *const unlock_notes[UNLOCK_COUNT] = { "SELECT on Akuma", "SELECT on M. Bison", "SELECT on Balrog", "L + R on FINAL BATTLE",
    "L + R on DRAMATIC, VARIABLE, R.DRAMATIC", "every mode clear's points (9999)", "all 26 ISM-Pluses" };
static const char *const cheat_edit_keys[5] = { "edit_exp", "edit_x_ism_exp", "edit_a_ism_exp", "edit_v_ism_exp", "edit_boss_exp" };
extern const char *const cheat_health_names[], *const cheat_guard_names[], *const cheat_super_names[], *const cheat_wt_names[], *const cheat_mash_names[];
static const char *const cheat_wt_keys[5] = { "wt_exp", "wt_x_ism_exp", "wt_a_ism_exp", "wt_v_ism_exp", "wt_boss_exp" };

void store_path(char *out, size_t n, const char *name);
void store_load_files(void);
uint8_t *store_options(void);
void store_sync_live(void);
int store_is_live(void);

/* ---------------------------------------------------------------- names */
static const char *const off_on[] = { "OFF", "ON", NULL };
static const char *const v_human[] = { "COM", "PLAYER", NULL };
static const char *const v_human_old[] = { "CPU", "HUMAN", NULL };   /* before 0.86.0 */
static const char *const v_time[] = { "30", "60", "99", "INFINITE", NULL };
static const char *const v_rounds[] = { "1", "3", "5", NULL };
static const char *const v_gauge[] = { "0", "MAX", NULL };
static const char *const v_side[] = { "1P", "2P", NULL };
static const char *const v_size[] = { "NORMAL", "WIDE", "WIDE NATIVE", NULL };
static const char *const v_wall[] = { "NONE", "01", "02", "03", "04", "05", "06", "07", "08", "09", "10", NULL };
static const char *const v_speed[] = { "NORMAL", "FREE1", "FREE2", "TURBO1", "TURBO2", "TURBO3", "TURBO4", "TURBO5", "TURBO6", "TURBO7", NULL };
static const char *const v_command[] = { "ARCADE", "NORMAL", "LONG", NULL };
static const char *const v_type[] = { "NORMAL", "EASY", NULL };
#define N_ATTACKS 55
static char attack_name[N_ATTACKS][16];
static void make_names(void) {
    static const char *const first[15] = { "L PUNCH", "M PUNCH", "H PUNCH", "L KICK", "M KICK", "H KICK", "PPP", "KKK", "PP", "KK",
        "LP + LK", "MP + MK", "HP + HK", "NO USE", "TAUNT" };
    for (int i = 0; i < 15; i++) strcpy(attack_name[i], first[i]);
    for (int i = 0; i < 24; i++) snprintf(attack_name[15 + i], 16, "SPECIAL%d %c", i / 3 + 1, "LMH"[i % 3]);
    for (int i = 0; i < 15; i++) snprintf(attack_name[39 + i], 16, "S.COMBO%d LV%d", i / 3 + 1, i % 3 + 1);
    strcpy(attack_name[54], "VARIABLE 1");
}
/* a value: one of NAMES (any case, spaces ignored), or its number */
static int squash_eq(const char *a, const char *b) {
    for (;;) {
        while (*a == ' ') a++;
        while (*b == ' ') b++;
        if (toupper((unsigned char)*a) != toupper((unsigned char)*b)) return 0;
        if (!*a) return 1;
        a++; b++;
    }
}
static int lookup(const char *v, const char *const *names, int n) {
    for (int i = 0; i < n && names[i]; i++) if (squash_eq(v, names[i])) return i;
    char *end; long x = strtol(v, &end, 0);
    while (*end == ' ') end++;
    return (end != v && !*end && x >= 0 && x < n) ? (int)x : -1;
}
static int count(const char *const *names) { int n = 0; while (names[n]) n++; return n; }

/* ---------------------------------------------------------------- the settings in the options block */
enum { K_ENUM, K_STARS, K_NUM, K_SPEED, K_HEX16, K_HEX32, K_SIZE };
extern int rt_widescreen;                    /* widescreen.c: WIDE NATIVE */
typedef struct { const char *section, *key; int off, mirror, kind; const char *const *names; int max; const char *note; } Field;
static const Field fields[] = {
    { "game option", "difficulty", 0x3C, -1, K_STARS, NULL, 8, "stars, 1 - 8" },
    { "game option", "time", 0x3D, -1, K_ENUM, v_time, 0, "30, 60, 99 or INFINITE" },
    { "game option", "rounds", 0x3E, -1, K_ENUM, v_rounds, 0, "1, 3 or 5" },
    { "game option", "damage", 0x40, 0x42, K_STARS, NULL, 4, "stars, 1 - 4" },
    { "game option", "speed", 0x43, 0x44, K_SPEED, v_speed, 0, "NORMAL, FREE1, FREE2, TURBO1 - TURBO7" },
    { "game option", "sc_gauge", 0x45, -1, K_ENUM, v_gauge, 0, "0 or MAX" },
    { "game option", "mode_select", 0x204, -1, K_ENUM, off_on, 0, "OFF or ON" },
    { "game option", "player_side", 0x1FF, -1, K_ENUM, v_side, 0, "1P or 2P" },
    { "game option", "bgm_volume", 0x1FC, -1, K_NUM, NULL, 15, "0 - 15" },
    { "game option", "se_volume", 0x1FD, -1, K_NUM, NULL, 15, "0 - 15" },
    { "screen setting", "screen_size", 0x58, 0x62, K_SIZE, v_size, 0, "NORMAL, WIDE or WIDE NATIVE (16:9, 4:3 play area)" },
    { "screen setting", "wallpaper", 0x1FE, -1, K_ENUM, v_wall, 0, "NONE or 01 - 10" },
    { "progress", "unlocks", 0x52, -1, K_HEX16, NULL, 0, "modes cleared (hex), as earned: Cheats and Unlocks forces more without saving them" },
    { "progress", "ism_pluses", 0x200, -1, K_HEX32, NULL, 0, "ISM-Pluses earned, a bit each (hex), as earned" },
};
#define N_FIELDS (sizeof fields / sizeof *fields)
static const char *const button_key[9] = { "square", "triangle", "l", "cross", "circle", "r", "select", "l2", "r2" };

static int field_get(const uint8_t *o, const Field *f) {
    switch (f->kind) {
    case K_SPEED: return o[f->off] ? 2 + o[f->off] : o[f->mirror];
    case K_HEX16: return o[f->off] | o[f->off + 1] << 8;
    case K_HEX32: return (int)((uint32_t)o[f->off] | (uint32_t)o[f->off + 1] << 8 | (uint32_t)o[f->off + 2] << 16 | (uint32_t)o[f->off + 3] << 24);
    case K_SIZE: return o[f->off] ? 1 : rt_widescreen ? 2 : 0;
    default: return o[f->off];
    }
}
static void field_set(uint8_t *o, const Field *f, int v) {
    switch (f->kind) {
    case K_SPEED: if (v > 2) { o[f->off] = (uint8_t)(v - 2); o[f->mirror] = 0; } else { o[f->off] = 0; o[f->mirror] = (uint8_t)v; } return;
    case K_HEX16: o[f->off] = (uint8_t)v; o[f->off + 1] = (uint8_t)(v >> 8); return;
    case K_HEX32: for (int i = 0; i < 4; i++) o[f->off + i] = (uint8_t)((uint32_t)v >> (8 * i)); return;
    case K_SIZE: rt_widescreen = v == 2; o[f->off] = o[f->mirror] = (uint8_t)(v == 1); return;
    default: o[f->off] = (uint8_t)v; if (f->mirror >= 0) o[f->mirror] = (uint8_t)v; return;
    }
}
static void field_text(const Field *f, int v, char *out, size_t n) {
    switch (f->kind) {
    case K_STARS: snprintf(out, n, "%d", v + 1); break;
    case K_NUM: snprintf(out, n, "%d", v); break;
    case K_HEX16: snprintf(out, n, "%04X", v & 0xFFFF); break;
    case K_HEX32: snprintf(out, n, "%08X", (uint32_t)v); break;
    default: { int c = count(f->names); snprintf(out, n, "%s", v >= 0 && v < c ? f->names[v] : "?"); }
    }
}
static int field_parse(const Field *f, const char *s) {
    char *end;
    switch (f->kind) {
    case K_STARS: { long x = strtol(s, &end, 10); return end != s && x >= 1 && x <= f->max ? (int)x - 1 : -1; }
    case K_NUM: { long x = strtol(s, &end, 10); return end != s && x >= 0 && x <= f->max ? (int)x : -1; }
    case K_HEX16: case K_HEX32: { unsigned long x = strtoul(s, &end, 16); return end != s ? (int)x : -1; }
    case K_SIZE: return squash_eq(s, "WIDE FORCED") ? 2 : lookup(s, f->names, count(f->names));   /* WIDE NATIVE's name before 0.99.21 */
    default: return lookup(s, f->names, count(f->names));
    }
}

/* settings read before there is an options block (no save yet): applied when there is one */
static struct { int field_v[N_FIELDS]; int btn[3][9]; int cmd[3][3]; } pend;
static int pending;

/* ---------------------------------------------------------------- reading */
static void trim(char *s) {
    char *e = s + strlen(s);
    while (e > s && (e[-1] == '\n' || e[-1] == '\r' || e[-1] == ' ' || e[-1] == '\t')) *--e = 0;
    char *b = s; while (*b == ' ' || *b == '\t') b++;
    if (b != s) memmove(s, b, strlen(b) + 1);
}
static int is_on(const char *v) { int i = lookup(v, off_on, 2); return i < 0 ? atoi(v) != 0 : i; }

static void set_button(int p, int b, int v) {             /* pad p (0-7), button b (0-8), attack v */
    if (v < 0) return;
    if (b == 7) { rt_l2[p] = v; return; }
    if (b == 8) { rt_r2[p] = v; return; }
    if (p >= 3) { rt_pad_config[p - 3][2 * b] = (uint8_t)v; rt_pad_config[p - 3][2 * b + 1] = 0; return; }
    uint8_t *o = store_options();
    if (o) { o[20 * p + 2 * b] = (uint8_t)v; o[20 * p + 2 * b + 1] = 0; } else { pend.btn[p][b] = v; pending = 1; }
}
static void set_cmd(int p, int k, int v) {                /* COMMAND / TYPE / RAPID */
    if (v < 0) return;
    if (p >= 3) { rt_pad_config[p - 3][0x10 + k] = (uint8_t)v; return; }
    uint8_t *o = store_options();
    if (o) o[20 * p + 0x10 + k] = (uint8_t)v; else { pend.cmd[p][k] = v; pending = 1; }
}

void cfg_apply_pending(void) {
    uint8_t *o = store_options();
    if (!o || !pending) return;
    for (size_t i = 0; i < N_FIELDS; i++) if (pend.field_v[i] >= 0) field_set(o, &fields[i], pend.field_v[i]);
    for (int p = 0; p < 3; p++) {
        for (int b = 0; b < 7; b++) if (pend.btn[p][b] >= 0) { o[20 * p + 2 * b] = (uint8_t)pend.btn[p][b]; o[20 * p + 2 * b + 1] = 0; }
        for (int k = 0; k < 3; k++) if (pend.cmd[p][k] >= 0) o[20 * p + 0x10 + k] = (uint8_t)pend.cmd[p][k];
    }
    pending = 0;
}

static void write_favourite(const char *key, void *f) { fprintf((FILE *)f, "favourite=%s\n", key); }

void settings_load(void) {
    make_names();
    memset(&pend, 0xFF, sizeof pend);
    store_load_files();
    char path[1100]; store_path(path, sizeof path, "a3mx.cfg");
    FILE *f = fopen(path, "r");
    if (f) {
        char line[1400], section[64] = "ex setting";
        int fav_read = 0;                         /* a favourite= line seen: FAVOURITES is the file's list */
        while (fgets(line, sizeof line, f)) {
            /* before 0.49.0 SMOOTH was the default and fell back by itself where it couldn't keep in step:
               that is AUTO now. Those files have this note on the line (ours since then has another) */
            int old_smooth_note = strstr(line, "in step with the monitor (no repeated frames") != NULL;
            char *hash = strchr(line, '#'); if (hash) *hash = 0;
            trim(line);
            if (!line[0]) continue;
            if (line[0] == '[') {
                char *e = strchr(line, ']'); if (e) *e = 0;
                snprintf(section, sizeof section, "%.63s", line + 1); trim(section);
                for (char *s = section; *s; s++) *s = (char)tolower((unsigned char)*s);
                continue;
            }
            char *eq = strchr(line, '='); if (!eq) continue;
            *eq = 0; char *key = line, *val = eq + 1; trim(key); trim(val);
            for (char *s = key; *s; s++) *s = (char)tolower((unsigned char)*s);
            /* the project's options (and the flat names of the first versions) */
            if (key[0] == 'p' && key[1] >= '1' && key[1] <= '4' && (!strcmp(key + 2, "_priority") || !strcmp(key + 2, "_join_in") || !strcmp(key + 2, "_override"))) {   /* (_join_in: before 0.86.0; _override: older still) */
                int v = lookup(val, v_human, 2);              /* PLAYER / COM (HUMAN / CPU before 0.86.0; the first versions' ON / OFF) */
                if (v < 0) v = lookup(val, v_human_old, 2);
                rt_join_in[key[1] - '1'] = v >= 0 ? v : is_on(val);
                continue;
            }
            if (!strcmp(key, "virtual_psps")) { rt_virtual_psps = is_on(val); continue; }
            if (!strcmp(key, "language")) { extern char rt_language[32]; snprintf(rt_language, sizeof rt_language, "%s", val); continue; }   /* translations.c */
            if (!strcmp(key, "hawk_walkback")) { rt_hawk_walkback = is_on(val); continue; }
            if (!strcmp(key, "wt_final_bison")) { rt_wt_final_bison = is_on(val); continue; }
            if (!strcmp(key, "edit_final_bison")) { rt_edit_final_bison = is_on(val); continue; }
            if (!strcmp(key, "save_notice_seen")) { extern int rt_save_notice_seen; rt_save_notice_seen = is_on(val); continue; }   /* saves.c / bootmsg.c */
            if (!strcmp(key, "alpha_select")) { rt_alpha_select = is_on(val); continue; }
            if (!strcmp(key, "sism_select")) { rt_sism_select = is_on(val); continue; }
            if (!strcmp(key, "sism_presentation")) { rt_sism_presentation = is_on(val); continue; }
            if (!strcmp(key, "alpha_presentation")) { rt_alpha_presentation = is_on(val); continue; }
            if (!strcmp(key, "health_gradient")) { rt_health_gradient = is_on(val); continue; }
            if (!strcmp(key, "fps_counter")) { rt_fps_counter = is_on(val); continue; }
            if (!strcmp(key, "health_bars")) { int v = lookup(val, health_bars_names, 3); rt_health_bars = v >= 0 ? v : 0; continue; }
            if (!strcmp(key, "separated_bars")) { rt_health_bars = is_on(val); continue; }   /* (before 0.297.2: OFF / ON, now NORMAL / MULTI) */
            if (!strcmp(key, "original_tiles")) { rt_original_tiles = is_on(val); continue; }
            { int done_feat = 0;                          /* EX. GAME / EX. DISPLAY: the extensions (ext_features.h) */
              for (int k = 0; k < FEAT_COUNT; k++) if (FEATURES[k].key && !strcmp(key, FEATURES[k].key)) { rt_feature_setting[k] = is_on(val); done_feat = 1; }
              if (!strcmp(key, "mode_menu_shortcut") && !strcmp(val, "ALL")) rt_feature_setting[FEAT_QUITKEY] = 2;   /* (0.335.0: ON is P1 ONLY, ALL any pad) */
              if (!strcmp(key, "mode_menu_icons")) { rt_feature_setting[FEAT_PAD_ICONS] = is_on(val); done_feat = 1; }   /* (its name before 0.335.0) */
              if (done_feat) continue; }
            if (key[0] == 'p' && key[1] >= '1' && key[1] <= '4' && key[2] == '_') {    /* cheats: p1_health ... p4_super (p4 from 0.311.0), p1_mash ... p4_mash (0.312.0) */
                int k = key[1] - '1', *v = !strcmp(key + 3, "health") ? &rt_cheat_health[k] : !strcmp(key + 3, "guard") ? &rt_cheat_guard[k] :
                                            !strcmp(key + 3, "super") ? &rt_cheat_super[k] : !strcmp(key + 3, "mash") ? &rt_cheat_mash[k] : NULL;
                if (v) {
                    const char *const *names = v == &rt_cheat_super[k] ? cheat_super_names : v == &rt_cheat_guard[k] ? cheat_guard_names :
                                               v == &rt_cheat_mash[k] ? cheat_mash_names : cheat_health_names;
                    int x = lookup(val, names, count(names));
                    if (x < 0) rt_warn("settings: %s = %s not understood", key, val); else *v = x;
                    continue;
                }
            }
            { int done_wt = 0;
              for (int i = 0; i < 5; i++) if (!strcmp(key, cheat_wt_keys[i])) { int x = lookup(val, cheat_wt_names, 2); if (x >= 0) rt_cheat_wt[i] = x; done_wt = 1; }
              for (int i = 0; i < 5; i++) if (!strcmp(key, cheat_edit_keys[i])) { int x = lookup(val, cheat_wt_names, 2); if (x >= 0) rt_cheat_edit[i] = x; done_wt = 1; }
              for (int i = 0; i < UNLOCK_COUNT; i++) if (!strcmp(key, unlock_keys[i])) { rt_unlock[i] = is_on(val); done_wt = 1; }
              if (done_wt) continue; }
            if (!strcmp(key, "vsync")) { rt_vsync = is_on(val); continue; }
            if (!strcmp(key, "hud_messages")) {      /* SCREEN SETTING > HUD MESSAGES: EDGES or 4:3 */
                for (char *s = val; *s; s++) *s = (char)toupper((unsigned char)*s);
                rt_hud_edges = !strcmp(val, "EDGES");
                continue;
            }
            if (!strcmp(key, "favourite") || !strcmp(key, "favourites")) {   /* FILTER's FAVOURITES: one line each (favourites=NONE: none) */
                if (!fav_read) { filter_favourites_clear(); fav_read = 1; }
                if (!strcmp(key, "favourite")) filter_favourite_add_key(val);
                continue;
            }
            if (!strcmp(key, "filter")) {            /* SCREEN SETTING > FILTER: a favourite by name, others by path (shader.h); unknown: OFF */
                int k = filter_find(val);
                rt_filter = k > 0 ? k : 0;
                filter_kept[0] = 0;
                if (k < 0 && *val) { snprintf(filter_kept, sizeof filter_kept, "%s", val); rt_log("settings: filter=%s is not offered this run: OFF (kept in a3mx.cfg)", val); }
                continue;
            }
            if (!strcmp(key, "frame_timing")) {
                for (char *s = val; *s; s++) *s = (char)toupper((unsigned char)*s);
                rt_frame_timing = !strcmp(val, "ORIGINAL") ? 0 : !strcmp(val, "SMOOTH") && !old_smooth_note ? 1 : 2;
                continue;
            }
            if ((!strncmp(key, "l2_p", 4) || !strncmp(key, "r2_p", 4)) && key[4] >= '1' && key[4] <= '8' && !key[5]) {
                int v = atoi(val); if (v >= 0 && v < N_ATTACKS) set_button(key[4] - '1', key[0] == 'l' ? 7 : 8, v);
                continue;
            }
            if (!strcmp(key, "p4_config")) {
                for (int i = 0; i < 20 && val[2 * i] && val[2 * i + 1]; i++) { char h[3] = { val[2 * i], val[2 * i + 1], 0 }; rt_pad_config[0][i] = (uint8_t)strtol(h, NULL, 16); }
                continue;
            }
            /* the game's settings */
            int done = 0;
            for (size_t i = 0; i < N_FIELDS && !done; i++) if (!strcmp(section, fields[i].section) && !strcmp(key, fields[i].key)) {
                int v = field_parse(&fields[i], val); done = 1;
                if (v < 0 && fields[i].kind != K_HEX32) { rt_warn("settings: %s = %s not understood", key, val); break; }
                uint8_t *o = store_options();
                if (o) field_set(o, &fields[i], v); else { pend.field_v[i] = v; pending = 1; }
            }
            if (done) continue;
            if (strlen(section) == 9 && section[0] == 'p' && section[1] >= '1' && section[1] <= '8' && !strcmp(section + 2, " config")) {
                int p = section[1] - '1';
                for (int b = 0; b < 9 && !done; b++) if (!strcmp(key, button_key[b])) {
                    const char *names[N_ATTACKS + 1]; for (int i = 0; i < N_ATTACKS; i++) names[i] = attack_name[i]; names[N_ATTACKS] = NULL;
                    int v = lookup(val, names, N_ATTACKS);
                    if (v < 0 && squash_eq(val, "CHOUHATU")) v = 14;
                    if (v < 0) rt_warn("settings: [%s] %s = %s not understood", section, key, val);
                    set_button(p, b, v); done = 1;
                }
                if (!strcmp(key, "command")) { set_cmd(p, 0, lookup(val, v_command, 3)); done = 1; }
                if (!strcmp(key, "type")) { set_cmd(p, 1, lookup(val, v_type, 2)); done = 1; }
                if (!strcmp(key, "rapid")) { set_cmd(p, 2, lookup(val, off_on, 2)); done = 1; }
            }
            if (!done) rt_warn("settings: [%s] %s not known", section, key);
        }
        fclose(f);
    } else {
        /* a new save (no a3mx.cfg yet): WIDE NATIVE is the default screen size (since 0.99.21) */
        for (size_t i = 0; i < N_FIELDS; i++) if (fields[i].kind == K_SIZE) {
            uint8_t *o = store_options();
            if (o) field_set(o, &fields[i], 2); else { pend.field_v[i] = 2; pending = 1; }
        }
    }
    { extern char rt_language[32], rt_language_arg[32];   /* --language (the launcher's LANGUAGE): as if chosen on EX. DISPLAY */
      if (rt_language_arg[0]) memcpy(rt_language, rt_language_arg, sizeof rt_language); }
    features_from_settings();                  /* EX. GAME / EX. DISPLAY's extensions, as read */
    rt_log("settings: 1P %s, 2P %s, 3P %s, 4P %s, virtual PSPs %d", v_human[!!rt_join_in[0]], v_human[!!rt_join_in[1]], v_human[!!rt_join_in[2]], v_human[!!rt_join_in[3]], rt_virtual_psps);
}

/* ---------------------------------------------------------------- writing */
static void write_fields(FILE *f, const uint8_t *o, const char *only, int not) {
    const char *sect = "";
    for (size_t i = 0; i < N_FIELDS; i++) {
        if ((strcmp(fields[i].section, only) == 0) == not) continue;
        int v = o ? field_get(o, &fields[i]) : pend.field_v[i];
        if (!o && v < 0) continue;
        if (strcmp(sect, fields[i].section)) { fprintf(f, "\n[%s]\n", fields[i].section); sect = fields[i].section; }
        char t[32]; field_text(&fields[i], v, t, sizeof t);
        char line[64]; snprintf(line, sizeof line, "%s=%s", fields[i].key, t);
        fprintf(f, "%-24s # %s\n", line, fields[i].note);
    }
}
static void cfg_body(FILE *f) {
    const uint8_t *o = store_options();
    fprintf(f, "# A3MX decomp settings. Written by the program; it can be edited while the program is closed.\n"
               "# The game's own data (records, World Tour, ...) is in a3mx.dat; these settings win over it.\n"
               "# Button settings: see docs/PLAYER_CONFIG.md.\n");
    fprintf(f, "\n[ex setting]\n");
    for (int k = 0; k < 3; k++) { char l[48]; snprintf(l, sizeof l, "p%d_priority=%s", k + 1, v_human[!!rt_join_in[k]]); fprintf(f, "%-24s # PLAYER: pad %d plays a fighter nobody started with; COM: the computer does\n", l, k + 1); }
    { char l[48]; snprintf(l, sizeof l, "p4_priority=%s", v_human[!!rt_join_in[3]]); fprintf(f, "%-24s # PLAYER: pad 4 takes 2X DRAMATIC BATTLE's fourth fighter with Start; COM: the computer plays it\n", l); }
    { char l[48]; snprintf(l, sizeof l, "virtual_psps=%s", off_on[!!rt_virtual_psps]); fprintf(f, "%-24s # ON: NETWORK finds pads 2 and 3 (or the computer) as other PSPs, on this PC; OFF: no other PSPs\n", l); }
    { char l[48]; snprintf(l, sizeof l, "original_tiles=%s", off_on[!!rt_original_tiles]); fprintf(f, "%-24s # EX. DISPLAY: Original tiles. ON: the game's MODE MENU, NETWORK and SURVIVAL tiles; OFF: ours, a gradient with the names in the language\n", l); }
    { char l[48]; snprintf(l, sizeof l, "fps_counter=%s", off_on[!!rt_fps_counter]); fprintf(f, "%-24s # EX. DISPLAY: FPS counter. ON: the frames that reached the screen in the last second, above the fight's clock (top centre on every screen)\n", l); }
    { char l[48]; snprintf(l, sizeof l, "health_gradient=%s", off_on[!!rt_health_gradient]); fprintf(f, "%-24s # EX. DISPLAY: Health gradient. ON: the PSP's green-to-yellow health bars; OFF: solid yellow, as the arcade\n", l); }
    { char l[48]; snprintf(l, sizeof l, "health_bars=%s", health_bars_names[rt_health_bars >= 0 && rt_health_bars <= 2 ? rt_health_bars : 0]); fprintf(f, "%-24s # EX. MODES: Health bars. NORMAL: 2X DRAMATIC BATTLE shows one a side, switching between the pair as DRAMATIC BATTLE's; MULTI: every fighter's health bar; MULTI NARROW: the same, thinner\n", l); }
    { extern char rt_language[32];              /* translations.c: written only once a language is chosen */
      if (rt_language[0]) { char l[48]; snprintf(l, sizeof l, "language=%s", rt_language); fprintf(f, "%-24s # the game's text from assets/translations/<language>.txt (docs/TRANSLATIONS.md); ENGLISH: the game's own\n", l); } }
    for (int k = 0; k < FEAT_COUNT; k++) if (FEATURES[k].key) {   /* EX. GAME / EX. DISPLAY */
        char l[48]; snprintf(l, sizeof l, "%s=%s", FEATURES[k].key, k == FEAT_QUITKEY && rt_feature_setting[k] == 2 ? "ALL" : off_on[!!rt_feature_setting[k]]);
        fprintf(f, "%-24s # %s: %s%s\n", l, FEATURES[k].where == WHERE_EX_GAME ? "EX. GAME" : FEATURES[k].where == WHERE_EX_ANTHOLOGY ? "EX. ANTHOLOGY" : FEATURES[k].where == WHERE_EX_MODES ? "EX. MODES" : "EX. DISPLAY", FEATURES[k].title,
                k == FEAT_BOOTMENU ? " (from the next start)" : k == FEAT_QUITKEY ? " (ON: pad 1's SELECT + START; ALL: any pad's)" : "");
    }
    { extern int rt_save_notice_seen; char l[48]; snprintf(l, sizeof l, "save_notice_seen=%s", off_on[!!rt_save_notice_seen]); fprintf(f, "%-24s # ON once the first start has shown what SAVING... / LOADING... in the corner means\n", l); }
    { char l[48]; snprintf(l, sizeof l, "hawk_walkback=%s", off_on[!!rt_hawk_walkback]); fprintf(f, "%-24s # EX. ANTHOLOGY. ON: T. Hawk walks back as in Hyper Street Fighter Alpha (once the Anthology disc is imported); OFF: as on the PSP\n", l); }
    { char l[48]; snprintf(l, sizeof l, "alpha_select=%s", off_on[!!rt_alpha_select]); fprintf(f, "%-24s # EX. ANTHOLOGY. ON: pick ALPHA, ALPHA2, ALPHA2G, ALPHA2GC or ALPHA3 after the character (once the Anthology disc is imported)\n", l); }
    { char l[48]; snprintf(l, sizeof l, "sism_select=%s", off_on[!!rt_sism_select]); fprintf(f, "%-24s # EX. ANTHOLOGY. ON: MODE SELECT also offers the four S-ISMs (once the Anthology disc is imported)\n", l); }
    { char l[48]; snprintf(l, sizeof l, "alpha_presentation=%s", off_on[!!rt_alpha_presentation]); fprintf(f, "%-24s # EX. ANTHOLOGY. ON: an ALPHA version's super finish in Hyper's yellow (an ALPHA2 / ALPHA2G custom combo's in Hyper's blue); OFF: A-ISM's green (V-ISM's purple)\n", l); }
    { char l[48]; snprintf(l, sizeof l, "sism_presentation=%s", off_on[!!rt_sism_presentation]); fprintf(f, "%-24s # EX. ANTHOLOGY. ON: the S-ISMs' own wipes into the fight, their super finish colours (A red, B blue, C green) and S-ISM D's pink (once the Anthology disc is imported); OFF: the wipe of the ISM they play as, A-ISM's green finish\n", l); }
    fprintf(f, "\n[cheats and unlocks]      # EX. SETTING's UNLOCKS, FIGHTERS and EXP pages (Extra menus). Unlocks: ON forced, OFF as your save earned them (forced ones are never saved)\n");
    for (int i = 0; i < UNLOCK_COUNT; i++) { char l[48]; snprintf(l, sizeof l, "%s=%s", unlock_keys[i], off_on[!!rt_unlock[i]]); fprintf(f, "%-24s # %s\n", l, unlock_notes[i]); }
    fprintf(f, "%-24s # the fighter slots 1 - 3, every mode but network battles; 4: 2X DRAMATIC BATTLE's fourth fighter\n", "");
    for (int k = 0; k < 4; k++) {
        fprintf(f, "p%d_health=%-14s # NORMAL, INFINITE, HALF or NONE (one hit knocks out)\n", k + 1, cheat_health_names[rt_cheat_health[k] & 3]);
        fprintf(f, "p%d_guard=%-15s # NORMAL, INFINITE, HALF, NONE (the next guard crushes) or OFF (no guard gauge, as before Alpha 3)\n", k + 1, cheat_guard_names[rt_cheat_guard[k] >= 0 && rt_cheat_guard[k] <= 4 ? rt_cheat_guard[k] : 0]);
        fprintf(f, "p%d_super=%-15s # NORMAL, INFINITE, LV1, LV2, LV3 or NONE\n", k + 1, cheat_super_names[rt_cheat_super[k] >= 0 && rt_cheat_super[k] < 6 ? rt_cheat_super[k] : 0]);
        fprintf(f, "p%d_mash=%-16s # NORMAL (mashing as a hit lands cuts its damage and stun, red flash) or OFF (full damage)\n", k + 1, cheat_mash_names[!!rt_cheat_mash[k]]);
    }
    for (int i = 0; i < 5; i++) { char l[48]; snprintf(l, sizeof l, "%s=%s", cheat_wt_keys[i], cheat_wt_names[!!rt_cheat_wt[i]]); fprintf(f, "%-24s # NORMAL or MAX (World Tour: EXP and Lv 32)\n", l); }
    for (int i = 0; i < 5; i++) { char l[48]; snprintf(l, sizeof l, "%s=%s", cheat_edit_keys[i], cheat_wt_names[!!rt_cheat_edit[i]]); fprintf(f, "%-24s # NORMAL or MAX (EDIT MODE: EXP and Lv 32)\n", l); }
    { char l[48]; snprintf(l, sizeof l, "wt_final_bison=%s", off_on[!!rt_wt_final_bison]); fprintf(f, "%-24s # EX. WORLD TOUR. ON: SELECT on M. Bison makes a Final Bison World Tour character; OFF: as on the PSP\n", l); }
    { char l[48]; snprintf(l, sizeof l, "edit_final_bison=%s", off_on[!!rt_edit_final_bison]); fprintf(f, "%-24s # EX. EDIT MODE. ON: SELECT on M. Bison makes a Final Bison EDIT MODE character; OFF: as on the PSP\n", l); }
    write_fields(f, o, "progress", 1);         /* ends with [screen setting] */
    { char l[48]; snprintf(l, sizeof l, "vsync=%s", off_on[!!rt_vsync]); fprintf(f, "%-24s # ON: wait for the monitor, no tearing; OFF: never wait\n", l); }
    { static const char *const ft[] = { "ORIGINAL", "SMOOTH", "AUTO" };
      char l[48]; snprintf(l, sizeof l, "frame_timing=%s", ft[rt_frame_timing >= 0 && rt_frame_timing <= 2 ? rt_frame_timing : 2]);
      fprintf(f, "%-24s # AUTO: SMOOTH on a 60 / 120 / 240 Hz screen, else ORIGINAL; SMOOTH: 60.00 Hz; ORIGINAL: 59.94 Hz, as the PSP\n", l); }
    { char k[1100], l[1200];
      if (rt_filter > 0 && rt_filter < filter_count()) { filter_key(rt_filter, k, sizeof k); filter_kept[0] = 0; }
      else snprintf(k, sizeof k, "%s", filter_kept[0] ? filter_kept : "OFF");
      snprintf(l, sizeof l, "filter=%s", k);
      fprintf(f, "%-24s # OFF, CRT CURVED / LOTTES / ROYALE / GUEST / LIGHT, SCAN LIGHT / STRONG / OSSC / DARK, XBRZ, SCALEFX, or a preset's path (docs/DISPLAY.md)\n", l); }
    fprintf(f, "# FILTER's FAVOURITES (Triangle on the FILTER screen): one favourite= line each, named as filter= names them; favourites=NONE for none\n");
    if (!filter_favourites_each(write_favourite, f)) fprintf(f, "favourites=NONE\n");
    { char l[48]; snprintf(l, sizeof l, "hud_messages=%s", rt_hud_edges ? "EDGES" : "4:3");
      fprintf(f, "%-24s # WIDE NATIVE: EDGES puts the fight's messages (combo, COUNTER HIT ...) and Survival's timer at the 16:9 edges; 4:3 as the game\n", l); }
    for (int p = 0; p < 8; p++) {                 /* P1 - P8 CONFIG (5 - 8 since 0.332.0) */
        const uint8_t *c = p >= 3 ? rt_pad_config[p - 3] : o ? o + 20 * p : NULL;
        fprintf(f, "\n[p%d config]\n", p + 1);
        for (int b = 0; b < 9; b++) {
            int a = b == 7 ? rt_l2[p] : b == 8 ? rt_r2[p] : c ? c[2 * b] : pend.btn[p][b];
            if (a >= 0 && a < N_ATTACKS) fprintf(f, "%s=%s\n", button_key[b], attack_name[a]);
        }
        int cm = c ? c[0x10] : pend.cmd[p][0], ty = c ? c[0x11] : pend.cmd[p][1], ra = c ? c[0x12] : pend.cmd[p][2];
        if (cm >= 0 && cm < 3) fprintf(f, "command=%s\n", v_command[cm]);
        if (ty >= 0 && ty < 2) fprintf(f, "type=%s\n", v_type[ty]);
        if (ra >= 0 && ra < 2) fprintf(f, "rapid=%s\n", off_on[ra]);
    }
    write_fields(f, o, "progress", 0);
}
static int write_cfg(const char *path) {
    char tmp[1300]; snprintf(tmp, sizeof tmp, "%s.tmp", path);
    FILE *f = fopen(tmp, "w");
    if (!f) { rt_warn("settings: cannot write %s", tmp); return 0; }
    cfg_body(f);
    int ok = !ferror(f); fclose(f);
    if (!ok) { remove(tmp); return 0; }
    remove(path);
    return rename(tmp, path) == 0;
}
void settings_write(void) { char p[1100]; store_path(p, sizeof p, "a3mx.cfg"); write_cfg(p); }

/* our screens changed something: the game's current settings and ours */
void pcfg_swap_hold(int hold);              /* playercfg.c: PLAYER CONFIG > PREVIEW's pad config, as it lives while written */
void settings_save(void) { pcfg_swap_hold(1); store_sync_live(); settings_write(); pcfg_swap_hold(0); }
