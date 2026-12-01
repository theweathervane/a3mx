# Translations

Status: **the pattern is built (0.241.0); no strings yet.** The game can draw its text from a table in
another language. The tables are plain text files, keyed by a stable id, with no address or offset in
them. Nothing is loaded and nothing changes while the language is English (the default), so a normal
run is the PSP game frame for frame. The English table is written from your own disc by the tools (to
come: `tools/extract_assets.py`), and translations sit beside it as files anyone can add.

## The files

```
assets/
  us/strings.txt                  the game's own English, from your disc (never committed)
  translations/                   committed: one file per language
    README.md
    french.txt                    the same ids, each with its text in that language
```

Both use the same format:

```
# A comment.
[menu]                            # a section: the ids below are menu.<id>
option_mode = "OPTION MODE"       # id = "text"
screen_setting = "SCREEN SETTING"

[ryu.win]
1 = "One fight. One more step on the\x00\x08path to becoming a true warrior!"
```

- **An id** is a section plus a name, `menu.option_mode`, and never changes once given out: the tools
  make them from what a string is (its screen, its character, its number in its list), never from where
  it is in memory or on the disc. A translation names the ids it translates and leaves out the rest,
  which stay in English.
- **The text** is in double quotes. Inside them, `\"` is a quote, `\\` a backslash, `\n` a new line and
  `\xNN` any other byte, as the game's control bytes in the story text (`\x0B` is a position, see
  [docs/PAC_FORMAT.md](PAC_FORMAT.md)). A string ends at its first `\x00` as far as the lookup goes;
  a record of several lines is split by the tools into one id per line.
- **The characters** are the game's fonts': upper and lower case A - Z, the digits and the usual
  punctuation. Letters the fonts don't have (accents) are drawn as whatever glyph that byte is, until
  the fonts are extended (see "Still to do").
- Files are UTF-8; a byte-order mark is allowed.

## Choosing a language

`a3mx.cfg`, `[ex setting]`:

```
language=FRENCH                   # assets/translations/french.txt; empty or ENGLISH: the game's own
```

`A3MX_LANGUAGE=FRENCH` (an environment variable) does the same for one run without touching the file.
The log says what was loaded (`translations: FRENCH, 120 of 140 strings`) and warns about an id the
English table doesn't have. EX. DISPLAY's LANGUAGE row is still greyed at ENGLISH (0.198.2); it will
list the files in `assets/translations/` once there are some.

The whole thing is one feature, `translations` (built in, on by default: `--features
default,-translations` takes it out, and `--no-extensions` has none of it).

## How it works

The game asks for text by handing a function the address of a string. A hook in front of that function
looks the string up and, if the language has it, hands the function the translated copy instead. The
game's own code then draws it exactly as it draws its own.

1. **Loading** (`src/extensions/translations.c`, the first time text is asked for, and again whenever
   the language changes): both tables are read, and each id they share gives a pair, the English text
   and its translation. The translations are copied into memory of our own past the PSP's 32 MB
   (`rt_alloc_ext`), where the game can read them as it reads its own, and the pairs go into a hash
   table keyed by the English text.
2. **Looking up** (`translations_string`): the string the game asked for is read (up to its zero) and
   looked for in that table. Found: the address of the translated copy. Not found: the game's own
   address, unchanged.

So an id decides *which* English string a line translates, and the English is matched by its text.
No address appears in a table or in the code: the same table works wherever the string lives (the
program's data, an archive loaded anywhere in memory) and in any region whose English is the same.
The cost is a hash of each string asked for, and only while a language other than English is chosen.

Two different strings with the same English get the same translation (the first id's). If that's ever
wrong for a language, the place drawing one of them can be hooked with its own wrapper that looks up
by id instead (`translations_by_id`, to come when it's needed).

## Hooking a place that draws text

The hooks are one line in the decompiled code each, like the other extensions'. A function that takes
a string is declared with `SFA_FUNC_WRAPPED` and a wrapper named `translations_...` (its feature comes
from the name: `src/platform/ext_features.c`). The wrapper runs before the game's code and swaps the
string argument:

```c
/* src/core/text/queue.c */
SFA_FUNC_WRAPPED(0880A6CC, game_text, translations_text) {      /* was SFA_FUNC(0880A6CC, game_text) */
    ...the game's own code, unchanged...
}

/* src/extensions/translations.c */
int translations_text(Cpu *c, uint32_t a0, int after) {
    if (!after) c->r[4] = translations_string(a0);               /* the string is the first argument */
    return 0;
}
```

To add a site:
1. Find the function that receives the string (an argument or a record's field), and declare it
   `SFA_FUNC_WRAPPED(<address>, <name>, translations_<what>)`. Nothing else in the file changes. If the
   file is in the middle of the readable pass, wait for that batch to be merged.
2. Write `translations_<what>` in `translations.c`: before the call, swap the string for
   `translations_string(string)`. When the string is a field of a record, swap a copy of the record or
   restore the field after the call (`after` = 1), so the game's memory stays as it was.
3. List the site in the table below.

Keep the hooks thin: look up and swap, nothing more. Where the text is laid out (centred, wrapped,
boxed) the game's own code does it from the new string's length, so a longer translation moves as
the English would.

### The sites

| Function | What draws through it | Hooked |
|---|---|---|
| 0x0880A6CC `game_text` (`text/queue.c`) | every text a screen asks for in a frame: the menus, their descriptions, the HUD's words, the staff credits | 0.241.0 |
| 0x088E40D8 `game_text_8` (`network/state.c`) | the network screens' own requests | not yet |
| the story text (bios, win quotes, intros, endings: the archives' text entries, type 0x00010000) | drawn from the loaded record, not through `game_text` | not yet |

## Still to do

- The English table from your disc (`tools/extract_assets.py` writing `assets/us/strings.txt`), with
  the ids made from what each string is, and the sites above it needs.
- The project's own text (EX. SETTING and the other new menus) as an English table of its own,
  committed, since it isn't on the disc.
- EX. DISPLAY's LANGUAGE row listing the files in `assets/translations/`.
- Letters the fonts don't have: new glyphs in the font sheets (assets/extensions/fonts/).
- Text that is a picture (the MODE MENU's descriptions are sprites): drawn as text instead, so it can
  be translated (Dan, 2026-11-30: "The boxes should always be text").
