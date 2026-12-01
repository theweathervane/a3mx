/* Translations: the game's text from per-language tables, keyed by a stable id (0.241.0).
 *
 * Two tables, in the same format (docs/TRANSLATIONS.md):
 *   assets/<region>/strings.txt          the game's own English, id = text, extracted from your disc by
 *                                        tools/extract_assets.py (never committed)
 *   assets/translations/<language>.txt   a translation: the same ids, each with its text in that
 *                                        language (committed; anyone can add one)
 * No address is written anywhere: an id says which English string it replaces, and the English string
 * is matched by its text when the game asks for it to be drawn. So a table keeps working wherever the
 * string lives (the program's data, an archive loaded anywhere), and the same translation fits any
 * region whose English is the same.
 *
 * The language is a3mx.cfg's language= ([ex setting], settings.c), or A3MX_LANGUAGE for one run. Empty
 * or ENGLISH: nothing is loaded and every hook hands the game its own string (parity identical).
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
#include <ctype.h>
#include <string.h>

extern char rt_assets_root[1024];          /* hle_io.c: assets/<region>, or empty */
char rt_language[32];                      /* a3mx.cfg language= (settings.c); "" or ENGLISH: the game's own */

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

static void unload(void) {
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
    lines_free(&english); lines_free(&theirs);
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

/* ---- the hooks (SFA_FUNC_WRAPPED in the decompiled code; feature: translations) ---- */

/* game_text(string, font, x, y, colour), 0x0880A6CC (text/queue.c): the string is a0 */
int translations_text(Cpu *c, uint32_t a0, int after) {
    if (!after) c->r[4] = translations_string(a0);
    return 0;
}
