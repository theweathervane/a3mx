/* Translations: the game's text from per-language tables, keyed by a stable id (0.241.0).
 *
 * Two tables, in the same format (docs/TRANSLATIONS.md):
 *   assets/<region>/strings.txt          the game's own English, id = text, written from your disc by
 *                                        tools/strings.py (never committed)
 *   assets/translations/<language>.txt   a translation: the same ids, each with its text in that
 *                                        language (committed; anyone can add one)
 * No address is written anywhere: an id says which English string it replaces, and the English string
 * is matched by its text when the game asks for it to be drawn. So a table keeps working wherever the
 * string lives (the program's data, an archive loaded anywhere), and the same translation fits any
 * region whose English is the same.
 *
 * The language is EX. DISPLAY's LANGUAGE (exsetting.c; 0.242.0), kept as a3mx.cfg's language= ([ex
 * setting], settings.c), or A3MX_LANGUAGE for one run. Empty or ENGLISH: nothing is loaded and every
 * hook hands the game its own string (parity identical).
 *
 * The hooks are one line each in the decompiled code: a function that takes a string is declared
 * SFA_FUNC_WRAPPED with translations_text (or another translations_ wrapper), which swaps the string
 * argument for the translated copy before the game's own code runs. Today:
 *   0x0880A6CC game_text (text/queue.c): every text a screen asks for this frame, menus and HUD
 * Adding a site: docs/TRANSLATIONS.md, "Hooking a place that draws text".
 *
 * The translated strings are copied once into memory of our own past the PSP's 32 MB (rt_alloc_ext), so
 * the game's text pass can read them as it reads its own, until the language changes.
 */
#include "rt.h"
#include "ext_features.h"
#include <ctype.h>
#include <string.h>

extern char rt_assets_root[1024];          /* hle_io.c: assets/<region>, or empty */
char rt_language[32];                      /* a3mx.cfg language= (settings.c); "" or ENGLISH: the game's own */
char rt_language_arg[32];                  /* --language (main.c; the launcher's LANGUAGE, 0.258.0): wins over a3mx.cfg's, and is kept there */

#define MAX_TEXT 1024                      /* longest string looked up or loaded */

typedef struct { uint32_t hash, guest; char *english; } Entry;
static Entry *table;                       /* open addressing, a power of two long; english NULL: empty */
static uint32_t table_size, guest_block;
static char loaded[32];                    /* the language the table holds (or failed to load) */
static int tried;                          /* a language has been asked for once */

static uint32_t fnv(const uint8_t *s, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; i++) h = (h ^ s[i]) * 16777619u;
    return h;
}

static int is_english(const char *lang) {
    if (!lang[0]) return 1;
    char low[32]; size_t i;
    for (i = 0; lang[i] && i < sizeof low - 1; i++) low[i] = (char)tolower((unsigned char)lang[i]);
    low[i] = 0;
    return !strcmp(low, "english") || !strcmp(low, "en");
}

/* ---- the table files ----
 * # a comment
 * [section]                      ids below are section.id
 * id = "text"                    \" \\ \n and \xNN inside the quotes; anything after them is ignored
 */
typedef struct { char *id; char *text; size_t len; } Line;
typedef struct { Line *v; size_t n, cap; } Lines;

static int unquote(const char *p, char *out, size_t *len) {
    if (*p != '"') return 0;
    size_t n = 0;
    for (p++; *p && *p != '"'; p++) {
        int ch = (unsigned char)*p;
        if (ch == '\\' && p[1]) {
            p++;
            if (*p == 'n') ch = '\n';
            else if (*p == 'x' && isxdigit((unsigned char)p[1]) && isxdigit((unsigned char)p[2])) {
                char hex[3] = { p[1], p[2], 0 };
                ch = (int)strtol(hex, NULL, 16); p += 2;
            } else ch = (unsigned char)*p;
        }
        if (ch == 0 || n >= MAX_TEXT - 1) return 0;       /* a string ends at its first zero */
        out[n++] = (char)ch;
    }
    if (*p != '"') return 0;
    out[n] = 0; *len = n;
    return 1;
}

static void lines_free(Lines *l) {
    for (size_t i = 0; i < l->n; i++) { free(l->v[i].id); free(l->v[i].text); }
    free(l->v); memset(l, 0, sizeof *l);
}

static int read_table(const char *path, Lines *out) {
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    char line[MAX_TEXT * 4 + 256], section[128] = "", text[MAX_TEXT];
    int number = 0;
    while (fgets(line, sizeof line, f)) {
        number++;
        char *p = line;
        if (number == 1 && (uint8_t)p[0] == 0xEF && (uint8_t)p[1] == 0xBB && (uint8_t)p[2] == 0xBF) p += 3;   /* a UTF-8 mark */
        while (isspace((unsigned char)*p)) p++;
        if (!*p || *p == '#') continue;
        if (*p == '[') {
            char *e = strchr(p, ']');
            if (e) { *e = 0; snprintf(section, sizeof section, "%s", p + 1); }
            continue;
        }
        char *eq = strchr(p, '=');
        if (!eq) { rt_warn("translations: %s:%d: no '='", path, number); continue; }
        char *ke = eq;
        while (ke > p && isspace((unsigned char)ke[-1])) ke--;
        *ke = 0;
        char *v = eq + 1;
        while (isspace((unsigned char)*v)) v++;
        size_t len;
        if (!*p || !unquote(v, text, &len)) { rt_warn("translations: %s:%d: not id = \"text\"", path, number); continue; }
        if (out->n == out->cap) {
            out->cap = out->cap ? out->cap * 2 : 256;
            out->v = realloc(out->v, out->cap * sizeof *out->v);
        }
        char id[256];
        snprintf(id, sizeof id, "%s%s%s", section, section[0] ? "." : "", p);
        Line *l = &out->v[out->n++];
        l->id = strdup(id);
        l->text = malloc(len + 1); memcpy(l->text, text, len + 1); l->len = len;
    }
    fclose(f);
    return 1;
}

static const Line *find_id(const Lines *l, const char *id) {
    for (size_t i = 0; i < l->n; i++) if (!strcmp(l->v[i].id, id)) return &l->v[i];
    return NULL;
}

static Lines kept;                         /* the translation's lines, by id (translations_id) */
static int generation;                     /* counts the loads (translations_menu.c redraws on a change) */

static void unload(void) {
    lines_free(&kept);
    for (uint32_t i = 0; i < table_size; i++) free(table[i].english);
    free(table); table = NULL; table_size = 0;
    if (guest_block) rt_free(guest_block);
    guest_block = 0; loaded[0] = 0;
}

/* assets/translations/, beside assets/<region> */
static int translations_folder(char *out, size_t n) {
    char base[1024]; snprintf(base, sizeof base, "%s", rt_assets_root);
    char *slash = strrchr(base, '/'), *back = strrchr(base, '\\');
    if (back > slash) slash = back;
    if (!slash) return 0;
    *slash = 0;
    return snprintf(out, n, "%s/translations", base) < (int)n;
}

static void load(const char *lang) {
    unload();
    generation++;
    snprintf(loaded, sizeof loaded, "%s", lang);
    if (is_english(lang)) return;
    char path[1200], folder[1100], low[32]; size_t i;
    for (i = 0; lang[i] && i < sizeof low - 1; i++) low[i] = (char)tolower((unsigned char)lang[i]);
    low[i] = 0;
    Lines english = { 0 }, theirs = { 0 };
    snprintf(path, sizeof path, "%s/strings.txt", rt_assets_root);
    if (!rt_assets_root[0] || !read_table(path, &english)) {
        rt_warn("translations: no %s (python tools/extract_assets.py writes it from your disc): the game's own text", path);
        return;
    }
    if (!translations_folder(folder, sizeof folder)) return;
    snprintf(path, sizeof path, "%s/%s.txt", folder, low);
    if (!read_table(path, &theirs)) {
        rt_warn("translations: no %s: the game's own text", path);
        lines_free(&english);
        return;
    }
    /* each id both tables have: the English text, the translation's text */
    size_t n = 0, bytes = 0, unknown = 0;
    for (size_t k = 0; k < theirs.n; k++) {
        if (find_id(&english, theirs.v[k].id)) { n++; bytes += theirs.v[k].len + 1; }
        else if (unknown++ < 10) rt_warn("translations: %s: %s is not in strings.txt", path, theirs.v[k].id);
    }
    if (n) guest_block = rt_alloc_ext((uint32_t)bytes, 16, "translations");
    if (n && !guest_block) rt_warn("translations: no memory for %u bytes of text", (unsigned)bytes);
    if (n && guest_block) {
        table_size = 64;
        while (table_size < n * 2) table_size *= 2;
        table = calloc(table_size, sizeof *table);
        uint32_t at = guest_block;
        for (size_t k = 0; k < theirs.n; k++) {
            const Line *en = find_id(&english, theirs.v[k].id);
            if (!en) continue;
            uint32_t h = fnv((const uint8_t *)en->text, en->len), j = h & (table_size - 1);
            while (table[j].english && strcmp(table[j].english, en->text)) j = (j + 1) & (table_size - 1);
            if (table[j].english) continue;                /* the same English twice: the first id's text */
            memcpy(HOST(at), theirs.v[k].text, theirs.v[k].len + 1);
            table[j].hash = h; table[j].guest = at; table[j].english = strdup(en->text);
            at += (uint32_t)theirs.v[k].len + 1;
        }
    }
    rt_log("translations: %s, %u of %u strings (%u ids not in strings.txt)", lang, (unsigned)n,
           (unsigned)english.n, (unsigned)unknown);
    lines_free(&english);
    kept = theirs;
}

/* The string the game should draw in place of the one at guest address s: its translation, or s. */
uint32_t translations_string(uint32_t s) {
    static const char *env;                                /* A3MX_LANGUAGE: one run in a language, whatever a3mx.cfg says */
    if (!tried) { env = getenv("A3MX_LANGUAGE"); if (env && !*env) env = NULL; }
    const char *want = env ? env : rt_language;
    if (!tried || strncmp(loaded, want, sizeof loaded - 1)) {
        tried = 1;
        load(want);
    }
    if (!table || s == 0) return s;
    const uint8_t *p = (const uint8_t *)HOST(s);
    size_t n = 0;
    while (n < MAX_TEXT && p[n]) n++;
    if (n == MAX_TEXT) return s;
    uint32_t h = fnv(p, n), j = h & (table_size - 1);
    for (; table[j].english; j = (j + 1) & (table_size - 1))
        if (table[j].hash == h && !memcmp(table[j].english, p, n) && table[j].english[n] == 0) return table[j].guest;
    return s;
}

/* An id's text in the language chosen, or NULL (ENGLISH, or the id isn't translated): for text the game
   draws as pictures, where there is no English string to match (translations_menu.c). */
const char *translations_id(const char *id) {
    translations_string(0);                                /* the language as chosen now */
    const Line *l = find_id(&kept, id);
    if (l) return l->text;
    /* not translated, or ENGLISH: the English (0.245.0, Dan: the pictures' text as text in English too,
       the pictures only with the extensions off), read from strings.txt once */
    static Lines english;
    static int read;
    if (!read) {
        read = 1;
        char path[1200]; snprintf(path, sizeof path, "%s/strings.txt", rt_assets_root);
        if (rt_assets_root[0]) read_table(path, &english);
    }
    l = find_id(&english, id);
    return l ? l->text : NULL;
}
/* an id's line in the language chosen, or NULL (not translated, or ENGLISH): the pictures that stay
   pictures in English (translations_menu.c's captions) */
const char *translations_id_own(const char *id) {
    translations_string(0);
    const Line *l = find_id(&kept, id);
    return l ? l->text : NULL;
}
/* Our own code's English (a menu of ours) as the language has it, or as it is: to lay out text by its
   translated length (preview.c's PRESS (SELECT) TO JOIN). */
const char *translations_text_of(const char *english) {
    if (!FEATURE(TRANSLATIONS)) return english;
    translations_string(0);
    if (!table) return english;
    size_t n = strnlen(english, MAX_TEXT);
    uint32_t h = fnv((const uint8_t *)english, n), j = h & (table_size - 1);
    for (; table[j].english; j = (j + 1) & (table_size - 1))
        if (table[j].hash == h && !strcmp(table[j].english, english)) return (const char *)HOST(table[j].guest);
    return english;
}
int translations_generation(void) { translations_string(0); return generation; }

/* ---- EX. DISPLAY > LANGUAGE (exsetting.c) ---- */

#define MAX_LANGUAGES 12
static char language_names[MAX_LANGUAGES][32];
const char *translations_language_list[MAX_LANGUAGES + 1];   /* ENGLISH, then each assets/translations/<name>.txt, upper case (exsetting.c) */

static void add_language(const char *file) {
    size_t n = strlen(file);
    if (n < 5 || n - 4 >= sizeof language_names[0]) return;
    char low[5]; for (int i = 0; i < 4; i++) low[i] = (char)tolower((unsigned char)file[n - 4 + i]); low[4] = 0;
    if (strcmp(low, ".txt")) return;
    int k = 0; while (translations_language_list[k]) k++;
    if (k >= MAX_LANGUAGES) return;
    for (size_t i = 0; i < n - 4; i++) language_names[k][i] = (char)toupper((unsigned char)file[i]);
    language_names[k][n - 4] = 0;
    if (is_english(language_names[k])) return;
    translations_language_list[k] = language_names[k];
}

#ifdef _WIN32
#include <windows.h>
static void list_folder(const char *folder) {
    char pattern[1200]; snprintf(pattern, sizeof pattern, "%s/*.txt", folder);
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do { if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) add_language(fd.cFileName); } while (FindNextFileA(h, &fd));
    FindClose(h);
}
#else
#include <dirent.h>
static void list_folder(const char *folder) {
    DIR *d = opendir(folder);
    if (!d) return;
    for (struct dirent *e; (e = readdir(d)) != NULL; ) if (e->d_name[0] != '.') add_language(e->d_name);
    closedir(d);
}
#endif

/* The LANGUAGE row's values (NULL-terminated; read once): ENGLISH and the translations there are. */
const char *const *translations_languages(void) {
    static int listed;
    if (!listed) {
        listed = 1;
        translations_language_list[0] = "ENGLISH";
        char folder[1100];
        if (rt_assets_root[0] && translations_folder(folder, sizeof folder)) list_folder(folder);
    }
    return translations_language_list;
}

/* The row's value: where a3mx.cfg's language= is in that list (0, ENGLISH, if it isn't there). */
int translations_index(void) {
    const char *const *l = translations_languages();
    for (int k = 1; l[k]; k++) {
        size_t i = 0;
        while (l[k][i] && rt_language[i] && toupper((unsigned char)rt_language[i]) == l[k][i]) i++;
        if (!l[k][i] && !rt_language[i]) return k;
    }
    return 0;
}

/* The row changed: the language from the next text on (ENGLISH: none, and nothing more is written). */
void translations_choose(int k) {
    const char *const *l = translations_languages();
    int n = 0; while (l[n]) n++;
    if (k == translations_index() || k < 0 || k >= n) return;
    if (k == 0) rt_language[0] = 0;
    else snprintf(rt_language, sizeof rt_language, "%s", l[k]);
}

/* ---- the hooks (SFA_FUNC_WRAPPED in the decompiled code; feature: translations) ---- */

/* A3MX_TEXT_LOG=FILE: each string a hook sees, once per address and caller (tools/strings.py reads
 * these to find the strings the game draws): hook, address, return address, font, x, then the text
 * escaped. Once per address and caller, and once per text for our own strings (menu_str's ring). */
static void text_log(const char *hook, uint32_t s, uint32_t ra, int font, int x) {
    static FILE *f;
    static int opened;
    static uint64_t seen[8192];
    static unsigned n_seen;
    if (!opened) { opened = 1; const char *p = getenv("A3MX_TEXT_LOG"); if (p && *p) f = fopen(p, "a"); }
    if (!f || s < 0x08800000u || s >= 0x0A000000u) return;
    uint64_t key = (uint64_t)s << 32 | ra;
    if (s >= 0x09F00000u) {                                /* (menu_str's ring: by the text) */
        const uint8_t *t = (const uint8_t *)HOST(s); size_t n = 0;
        while (n < MAX_TEXT && t[n]) n++;
        key = (uint64_t)fnv(t, n) << 32 | 0xFFFFFFFFu;
    }
    for (unsigned i = 0; i < n_seen; i++) if (seen[i] == key) return;
    if (n_seen < sizeof seen / sizeof *seen) seen[n_seen++] = key;
    fprintf(f, "%s\t%08X\t%08X\t%d\t%d\t", hook, s, ra, font, x);
    const uint8_t *p = (const uint8_t *)HOST(s);
    for (int i = 0; i < MAX_TEXT && p[i]; i++) {
        if (p[i] == '\\' || p[i] == '"') fprintf(f, "\\%c", p[i]);
        else if (p[i] < 0x20 || p[i] >= 0x7F) fprintf(f, "\\x%02X", p[i]);
        else fputc(p[i], f);
    }
    fputc('\n', f);
    fflush(f);
}

/* the middle of the first run of three spaces or more after a letter in s (n letters), in letters (x2,
   so a gap of odd length still has a whole middle); -1 when there is none */
static int icon_gap(const char *s, int n) {
    for (int i = 1; i < n; i++) {
        if (s[i] != ' ' || s[i - 1] == ' ') continue;
        int j = i; while (j < n && s[j] == ' ') j++;
        if (j - i >= 3 && j < n) return i + j;
        i = j;
    }
    return -1;
}

/* The START MENU (World Tour's LOAD GAME / NEW GAME / EXIT, 0x0883A6E0 in task/fight_round.c): its
   highlight is a piece (kind 0x11, type 3, in the 0x94-byte list at 0x092E2B88) 176 wide at x 104 (+6,
   +14, in the 384-wide screen), which NUOVA PARTITA overruns. Drawn each frame after the three rows, the
   title widens it to the longest row (16 a letter) and two letters more, kept centred (Dan, 2026-12-01:
   "Extend highlight"); never narrower than the game's. */
#define START_TITLE  0x089FE5B0u
#define START_ROWS   0x08A12244u            /* three of 12 bytes: the text, +4 font, +6 x, +8 y */
#define PIECES_3     0x092E2B88u
static void start_menu_highlight(void) {
    int most = 0;
    for (uint32_t i = 0; i < 3; i++) {
        uint32_t s = RW(START_ROWS + 12 * i);
        int n = (int)strnlen((const char *)HOST(translations_string(s)), MAX_TEXT);
        if (n > most) most = n;
    }
    int w = 16 * (most + 2);
    if (w < 176) w = 176;
    if (w > 384) w = 384;
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t p = PIECES_3 + 0x94u * i;
        if (!RB(p + 90) || RB(p + 91) != 0x11 || RB(p + 92) != 3) continue;
        WH(p + 14, (uint32_t)w);
        WH(p + 6, (uint32_t)(0xC0 - w / 2));
    }
}

/* The pause's title says the number of the pad that paused (hooks.c, hooks_pause_pad): 2X's pad 4 pauses
   as 3P (the game's pause knows three slots) and says 4P (Dan, 5 Dec); a pad that plays another's slot
   (PLAYER CONFIG's preview, pad 3 playing as pad 1: Dan, 9 Dec) says its own. The slot's title (as the
   language has it) with its number made the pad's. */
static const uint32_t pause_titles[3] = { 0x089FE360u, 0x089FE36Cu, 0x089FE378u };   /* "1P PAUSE" - "3P PAUSE", menu_screen.c's */
int hooks_pause_pad(int k);
static uint32_t pause_title(uint32_t a0, uint32_t t) {
    int k = 0;
    while (k < 3 && pause_titles[k] != a0) k++;
    if (k == 3) return t;
    int pad = hooks_pause_pad(k);
    if (pad == k || pad < 0 || pad > 8) return t;
    static uint32_t buf;
    if (!buf) buf = rt_alloc_ext(32, 4, "pause title");
    if (!buf) return t;
    size_t n = strnlen((const char *)HOST(t), 31);
    memcpy(HOST(buf), HOST(t), n); WB(buf + (uint32_t)n, 0);
    char *digit = memchr(HOST(buf), '1' + k, n);
    if (digit) *digit = (char)('1' + pad);
    return buf;
}

/* game_text(string, font, x, y, colour), 0x0880A6CC (text/queue.c): the string is a0 */
int translations_text(Cpu *c, uint32_t a0, int after) {
    if (after) return 0;
    { int freeplus_title_text(Cpu *c, uint32_t s); if (freeplus_title_text(c, a0)) return 0; }   /* freeplus.c: FREE BATTLE MODE+ */
    { int twox_clear_text(Cpu *c, uint32_t s); if (twox_clear_text(c, a0)) return 0; }   /* twox.c: 2X DRAMATIC BATTLE's ALL CLEAR */
    { int ism_presentation_wt_results_text(Cpu *c, uint32_t s); if (ism_presentation_wt_results_text(c, a0)) return 0; }   /* wt_boss_view.c: BOSS EXP, BOSS LEVEL */
    text_log("game_text", a0, c->r[31], (int)c->r[5], (int16_t)c->r[6]);
    /* the character slots' "DATA" before their number (the two record panels' titles, 0x089FEA60 and
       0x089FEA98, and ENTRY MODE's list's, 0x08A000C8): with Enhanced saves only the number shows (Dan, 2026-12-03: "DATA7 > 7"; in Italian
       DATI7 read as 17). The text is still queued, as its end: the game marks the record it gets back. */
    if ((a0 == 0x089FEA60u || a0 == 0x089FEA98u || a0 == 0x08A000C8u) && FEATURE(SAVES)) { c->r[4] = a0 + (uint32_t)strnlen((const char *)HOST(a0), 8); return 0; }
    /* (ENTRY MODE's list, 0x08A000C8 "DATA" then the number at x 47, " 1" to " 7" from 0x088CF218: the
       number moved to where DATA began) */
    if (c->r[31] == 0x088CF218u && a0 >= 0x08A3C700u && a0 < 0x08A3C800u && FEATURE(SAVES)) { c->r[6] -= 20; return 0; }
    /* (the save screens' slots: the number, " 1" at x 39 / 40 from 0x0884715C and 0x08845020, moved left
       into DATA's place, Dan 2026-12-03) */
    if ((c->r[31] == 0x0884715Cu || c->r[31] == 0x08845020u) && FEATURE(SAVES)) { c->r[6] -= 26; return 0; }
    uint32_t t = translations_string(a0);
    if (FEATURE(MULTIPLAYER) || FEATURE(MENUS)) t = pause_title(a0, t);
    /* ENTRY MODE's list title, CHARACTER DATA with Enhanced saves (saves.c, in place of the 15 letters of
       WORLD TOUR DATA): centred by its own length in English too */
    if (t == a0 && a0 == 0x08A00084u && c->r[5] == 2) {
        int n = (int)strnlen((const char *)HOST(a0), 16);
        c->r[6] = (uint32_t)(int32_t)((2 * 0xC0 - 16 * n) / 2);
        return 0;
    }
    if (t == a0) return 0;
    c->r[4] = t;
    if (a0 == START_TITLE) start_menu_highlight();
    /* text centred on the screen (x 0xC0) by its English's length stays centred with the translation's
       (Dan, 2026-12-01: "centre alignment of headings always"): headings (font 2, 16 wide a letter), the
       pause menu's rows (font 3, 12 wide), and the like. The letters' widths by font (the cells of the
       table at 0x08A04C80); text placed anywhere else is left where the game puts it. */
    static const int letter_w[6] = { 8, 8, 16, 12, 16, 16 };
    if (c->r[5] < 6) {
        int w = letter_w[c->r[5]];
        int en = (int)strnlen((const char *)HOST(a0), MAX_TEXT), tr = (int)strnlen((const char *)HOST(t), MAX_TEXT);
        int twice_mid = 2 * (int16_t)c->r[6] + w * en;               /* (in half pixels) */
        /* a gap of three spaces or more is where the game draws a button's picture (PRESS    TO EXIT):
           the translation's gap is put where the English one is, so the button lands in it */
        int gen = icon_gap((const char *)HOST(a0), en), gtr = icon_gap((const char *)HOST(t), tr);
        if (gen >= 0 && gtr >= 0)
            c->r[6] = (uint32_t)(int32_t)((int16_t)c->r[6] + w * (gen - gtr) / 2);
        else if (twice_mid >= 2 * 0xC0 - w && twice_mid <= 2 * 0xC0 + w)
            c->r[6] = (uint32_t)(int32_t)((2 * 0xC0 - w * tr) / 2);
    }
    return 0;
}

/* ---- the story text: win quotes, dialogue, endings, intros (0.256.0) ----
 * Typed a letter at a time by an object whose +44 points at a 128-byte record of the archives' text: the
 * record's first byte its letters' count, then each line's x and letters up to a zero (two lines at most).
 * 0x08886EE4 (object/screen_steps.c, counter_start) starts it, reading the count and keeping its place
 * in the record from there. The English key is the record's lines joined by a new line, as
 * tools/strings.py writes them (ids story.<folder>.<entry>.<n>). In a translation, +44 is pointed at a
 * record of ours before it starts, each line kept centred where the English one was (8 a letter); the
 * object then types ours. Our records stay put (one per cache slot) while the object reads them. */
#define STORY_RECORD   128
#define STORY_CACHE    256
static struct { uint32_t hash, tr; char en[STORY_RECORD + 2]; } story[STORY_CACHE];
static int story_gen = -1;
static uint32_t story_block;

/* the record at r as its key ("line
line"), its first line's x and letters; 0 if it doesn't parse */
static int story_key(uint32_t r, char *key, size_t n, int *x0, int *len0) {
    const uint8_t *p = (const uint8_t *)HOST(r);
    int total = p[0], got = 0, at = 1, k = 0, line = 0;
    if (!total) return 0;
    while (got < total && at < STORY_RECORD - 1 && line < 2) {
        int x = p[at++], start = at;
        while (at < STORY_RECORD && p[at]) at++;
        if (at >= STORY_RECORD) return 0;
        if (line == 0) { *x0 = x; *len0 = at - start; }
        if (line && k < (int)n - 1) key[k++] = '\n';
        for (int i = start; i < at && k < (int)n - 1; i++) key[k++] = (char)p[i];
        got += at - start; at++; line++;
    }
    key[k] = 0;
    return got == total;
}

/* our record (in slot) for the translation tr (lines joined by a new line), each line centred on the
   English first line's middle */
static uint32_t story_record(int slot, const char *tr, int x0, int len0) {
    if (!story_block && !(story_block = rt_alloc_ext(STORY_RECORD * STORY_CACHE, 16, "translations: story"))) return 0;
    uint32_t r = story_block + STORY_RECORD * (uint32_t)slot;
    uint8_t *p = (uint8_t *)HOST(r);
    memset(p, 0, STORY_RECORD);
    int at = 1, total = 0, mid2 = 2 * x0 + 8 * len0;           /* the English first line's middle, twice */
    for (const char *line = tr; *line && at < STORY_RECORD - 2; ) {
        const char *end = strchr(line, '\n');
        int len = end ? (int)(end - line) : (int)strlen(line);
        if (len > STORY_RECORD - at - 2) len = STORY_RECORD - at - 2;
        int x = (mid2 - 8 * len) / 2;
        p[at++] = (uint8_t)(x < 1 ? 1 : x > 127 ? 127 : x);     /* (never 0: a 0 count byte means "the next") */
        memcpy(p + at, line, (size_t)len); at += len; p[at++] = 0;
        total += len;
        if (!end) break;
        line = end + 1;
    }
    p[0] = (uint8_t)(total > 255 ? 255 : total);
    return r;
}

/* counter_start(object): before, +44 to our record when the language has the English one */
int translations_story(Cpu *c, uint32_t o, int after) {
    (void)c;
    if (after) return 0;
    int gen = translations_generation();
    if (gen != story_gen) { memset(story, 0, sizeof story); story_gen = gen; }
    uint32_t r = RW(o + 44);
    if (r < 0x08800000u || r >= 0x0A000000u) return 0;
    char key[STORY_RECORD + 2];
    int x0 = 0, len0 = 0;
    if (!story_key(r, key, sizeof key, &x0, &len0)) return 0;
    text_log("story", r, 0, 0, x0);
    if (!table) return 0;
    uint32_t h = fnv((const uint8_t *)key, strlen(key));
    int k = (int)(h % STORY_CACHE);
    if (story[k].hash != h || strcmp(story[k].en, key)) {
        story[k].hash = h; story[k].tr = 0;
        snprintf(story[k].en, sizeof story[k].en, "%s", key);
        const char *tr = translations_text_of(key);
        if (tr != key) story[k].tr = story_record(k, tr, x0, len0);
    }
    if (story[k].tr) WW(o + 44, story[k].tr);
    return 0;
}
