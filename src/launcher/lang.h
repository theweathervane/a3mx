/* The launcher's own text in the language chosen (0.258.0).
 *
 * The launcher is written in English. Each other language is a file in
 * assets/translations/launcher/<language>.txt, named as the game's own translation is
 * (assets/translations/<language>.txt), so one choice sets both: the launcher's LANGUAGE row passes the
 * same name to the game (--language ITALIANO), which keeps it in a3mx.cfg as EX. DISPLAY's LANGUAGE does.
 *
 *   # a comment
 *   name = "Italiano (beta)"          the language's own name, shown in the LANGUAGE list
 *   flag = "it"                       the flag drawn beside it (icons.cpp: us, it; anything else: none)
 *   "Full screen" = "Schermo intero"  the English, exactly as the launcher has it, and its translation
 *
 * In quotes, \n is a new line, \" a quote and \\ a backslash. An English string the file leaves out stays
 * in English; a format's %s and %d must stay, in the same order. The lines' English is checked against
 * the launcher's by tests/launcher_strings_test.py.
 *
 * tr() looks a string up: anything after "##" in an ImGui label is its id and is kept as it is. */
#pragma once
#include <string>
#include <vector>

struct Language {
    std::string id;      /* ENGLISH, or the file's name in capitals (ITALIANO): what the game's --language takes */
    std::string name;    /* its own name: English, Italiano (beta) */
    std::string flag;    /* a country code for icons.cpp's draw_country_flag: us, it */
};

/* English first, then each <language>.txt found in the first of DIRS that has any, by name. */
std::vector<Language> lang_list(const std::vector<std::string> &dirs);
/* Loads ID's table from DIRS (ENGLISH, or one not found: none). Returns false if it wasn't found. */
bool lang_load(const std::vector<std::string> &dirs, const std::string &id);
const std::string &lang_current();                       /* ENGLISH, ITALIANO, ... */
const char *tr(const char *english);                      /* the text in the language, or ENGLISH as it is */
std::string tr(const std::string &english);
/* a list of N for an ImGui::Combo, each item through tr(); kept until the language changes */
const char *const *tr_list(const char *const *items, int n);
