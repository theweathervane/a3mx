/* The launcher's own text in the language chosen (lang.h). */
#include "lang.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <unordered_map>
#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#endif

static std::string current = "ENGLISH";
static std::unordered_map<std::string, std::string> table;    /* English -> the language */
static std::unordered_map<std::string, std::string> labels;   /* "English##id" -> "Lingua##id", made as asked */

static std::unordered_map<const void *, std::vector<const char *>> lists;   /* tr_list's */

static std::string upper(std::string s) { for (char &c : s) c = (char)std::toupper((unsigned char)c); return s; }

/* the .txt files in DIR, without the extension */
static std::vector<std::string> txt_files(const std::string &dir) {
    std::vector<std::string> out;
#ifdef _WIN32
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA((dir + "\\*.txt").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return out;
    do { if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) out.push_back(fd.cFileName); } while (FindNextFileA(h, &fd));
    FindClose(h);
#else
    DIR *d = opendir(dir.c_str());
    if (!d) return out;
    for (struct dirent *e; (e = readdir(d)) != NULL; ) out.push_back(e->d_name);
    closedir(d);
#endif
    std::vector<std::string> names;
    for (const std::string &f : out)
        if (f.size() > 4 && f[0] != '.' && f.compare(f.size() - 4, 4, ".txt") == 0) names.push_back(f.substr(0, f.size() - 4));
    std::sort(names.begin(), names.end());
    return names;
}

/* a quoted string from P (at its opening quote): its text, P after the closing quote; false if unclosed */
static bool quoted(const char *&p, std::string &out) {
    out.clear();
    if (*p != '"') return false;
    for (p++; *p && *p != '"'; p++) {
        if (*p == '\\' && p[1]) {
            p++;
            out += *p == 'n' ? '\n' : *p == 't' ? '\t' : *p;
        } else out += *p;
    }
    if (*p != '"') return false;
    p++;
    return true;
}

/* reads FILE: its name and flag, and (if TABLE) its strings */
static bool read_file(const std::string &file, Language &lang, std::unordered_map<std::string, std::string> *strings) {
    FILE *f = fopen(file.c_str(), "rb");
    if (!f) return false;
    std::string line;
    int c;
    auto one = [&]() {
        const char *p = line.c_str();
        while (*p == ' ' || *p == '\t') p++;
        if (!*p || *p == '#' || *p == '[') return;
        std::string key, val;
        if (*p == '"') { if (!quoted(p, key)) return; }
        else { while (*p && *p != '=' && *p != ' ' && *p != '\t') key += *p++; }
        while (*p == ' ' || *p == '\t') p++;
        if (*p++ != '=') return;
        while (*p == ' ' || *p == '\t') p++;
        if (!quoted(p, val)) return;
        if (line.c_str()[0] != '"' && key == "name") lang.name = val;
        else if (line.c_str()[0] != '"' && key == "flag") lang.flag = val;
        else if (strings && !val.empty()) (*strings)[key] = val;
    };
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') { if (!line.empty() && line.back() == '\r') line.pop_back(); one(); line.clear(); }
        else line += (char)c;
    }
    if (!line.empty()) one();
    fclose(f);
    return true;
}

static std::string sep(const std::string &dir) {
#ifdef _WIN32
    return dir + "\\";
#else
    return dir + "/";
#endif
}

std::vector<Language> lang_list(const std::vector<std::string> &dirs) {
    std::vector<Language> out = { { "ENGLISH", "English", "us" } };
    for (const std::string &d : dirs) {
        std::vector<std::string> names = txt_files(d);
        if (names.empty()) continue;
        for (const std::string &n : names) {
            Language l = { upper(n), n, "" };
            if (l.id == "ENGLISH" || l.id == "README") continue;
            if (read_file(sep(d) + n + ".txt", l, NULL)) out.push_back(l);
        }
        break;
    }
    return out;
}

bool lang_load(const std::vector<std::string> &dirs, const std::string &id) {
    table.clear();
    labels.clear();
    lists.clear();
    current = "ENGLISH";
    std::string want = upper(id);
    if (want.empty() || want == "ENGLISH") return true;
    for (const std::string &d : dirs)
        for (const std::string &n : txt_files(d))
            if (upper(n) == want) {
                Language l;
                if (!read_file(sep(d) + n + ".txt", l, &table)) return false;
                current = want;
                return true;
            }
    return false;
}

const std::string &lang_current() { return current; }

const char *tr(const char *english) {
    if (table.empty() || !english) return english;
    const char *hash = std::strstr(english, "##");
    if (!hash) {
        auto it = table.find(english);
        return it == table.end() ? english : it->second.c_str();
    }
    auto done = labels.find(english);
    if (done != labels.end()) return done->second.c_str();
    std::string text(english, (size_t)(hash - english));
    auto it = table.find(text);
    if (it == table.end()) return labels.emplace(english, english).first->second.c_str();
    return labels.emplace(english, it->second + hash).first->second.c_str();
}

std::string tr(const std::string &english) { return tr(english.c_str()); }

const char *const *tr_list(const char *const *items, int n) {
    std::vector<const char *> &l = lists[items];
    if ((int)l.size() != n) { l.clear(); for (int i = 0; i < n; i++) l.push_back(tr(items[i])); }
    return l.data();
}
