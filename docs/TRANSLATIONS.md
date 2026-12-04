# Translations

Status: **the whole game in ITALIANO, except what stays English on purpose (0.274.0); the pattern since
0.241.0.** The game can draw its text from a table in another language. The tables are plain text files,
keyed by a stable id, with no address or offset in them. The English table is written from your own disc
by the tools, and translations sit beside it as files anyone can add. The first one is **ITALIANO**
(`assets/translations/italiano.txt`), the reference translation. In ENGLISH (the default) no translation
is loaded and the game's strings are its own; the one change is the MODE MENU's descriptions, drawn as
text instead of pictures (see "Text that is a picture"). With the extensions off (PSP original)
everything is as on the PSP.

See "What is translated" for every area, how each is done, and what is left in English on purpose.

## The files

```
assets/
  us/strings.txt                  the game's own English, from your disc (never committed)
  translations/                   committed: one file per language
    README.md
    italiano.txt                  the same ids, each with its text in that language
tools/
  strings.py                      writes us/strings.txt from your disc
  data/strings.txt                where in the program each section's strings are
  data/pictures.txt               what the pictures with words say (transcribed: no text on the disc)
```

Both tables use the same format:

```
# A comment.
[title]                           # a section: the ids below are title.<name>
press_start_button = "PRESS START BUTTON"
all_rights_reserved = "ALL RIGHTS RESERVED."
```

and in `italiano.txt`:

```
[title]
press_start_button = "PREMI START"
```

- **An id** is a section plus a name, `title.press_start_button`. The section says which screen the
  string belongs to, and the name is made from the English (lower case, words joined by `_`; a second
  string with the same name in a section gets `_2`). Ids don't depend on where a string is in memory or
  on the disc, so they stay the same as long as `tools/data/strings.txt`'s sections do.
- **A translation** names the ids it translates and leaves out the rest, which stay in English. The
  same English is the same string to the game: one line for `EXIT` translates every EXIT, wherever it is
  drawn. So `italiano.txt` has one line per distinct English string, under the first id that has it.
- **The text** is in double quotes. Inside them, `\"` is a quote, `\\` a backslash, `\n` a new line
  and `\xNN` any other byte (the game's own symbols and control bytes). A string ends at its first
  `\x00` as far as the lookup goes.
- **Spaces count.** Several strings leave a gap for a button picture (`PRESS    BUTTON TO EXIT`: the
  picture is drawn over the four spaces), and the modes' names are 18 wide, centred with spaces. Keep
  the gap where the English has it (`PREMI    PER USCIRE`) and the width where it is padded.
- **Room.** Labels with a value beside them (GAME OPTION's rows) have a fixed column for the value:
  keep them about as long as the English, or they run into it.
- **Check it fits:** `python tools/strings.py --check ITALIANO` lists the lines that won't: over 32
  letters (the widest our menus and the MODE MENU's bar take), or longer than their box allows, or with a
  character their font hasn't, for the places `tools/data/limits.txt` lists (a place with `wrap N` joins a
  text's lines and wraps them again at its width: they must fit in N lines). The pause menu is one: 14
  letters for its box and highlight, and its big font has only capitals, digits and spaces (a full stop
  there is drawn as an arrow). Add a place there when a translation is found not to fit it.
- **The characters** are the game's fonts': no accented letters. An accent is written as the
  apostrophe Italian uses in capitals (`DIFFICOLTA'`), until the fonts are extended.
- Files are UTF-8; a byte-order mark is allowed.

## Choosing a language

**OPTION MODE > EX. SETTING > EX. DISPLAY > LANGUAGE**: ENGLISH and each file in
`assets/translations/`, by its name in capitals (ITALIANO). It takes effect at once, and EXIT saves it
in `a3mx.cfg`, `[ex setting]`:

```
language=ITALIANO                 # assets/translations/italiano.txt; none or ENGLISH: the game's own
```

The row is greyed while there is no translation, or with the `translations` feature off.
`A3MX_LANGUAGE=ITALIANO` (an environment variable) chooses one for one run without touching the file.
The log says what was loaded (`translations: ITALIANO, 242 of 461 strings`) and warns about an id the
English table doesn't have.

The whole thing is one feature, `translations` (built in, on by default: `--features
default,-translations` takes it out, and `--no-extensions` has none of it).

The launcher's **Build / Run > Language** chooses it too (0.258.0): it starts the game with
`--language ITALIANO`, which is as if LANGUAGE had been set to it, so `a3mx.cfg` keeps it. A language
chosen in the game is read back from `a3mx.cfg` when the game closes.

### The launcher

The launcher has its own text, in `assets/translations/launcher/<language>.txt` (`src/launcher/lang.h`),
named as the game's file is, so one choice sets both. Each line is the launcher's English, exactly as
`src/launcher/launcher.cpp` has it, and its translation; the file also gives the language's own name
and flag for the list:

```
name = "Italiano (beta)"
flag = "it"
"Full screen" = "Schermo intero"
```

What a file leaves out stays in English. Unlike the game's fonts the launcher's has accents (Unicode).
`python tests/launcher_strings_test.py --missing` (ctest `launcher_strings`) checks every line's English
is still the launcher's and its `%s` / `%d` are kept, and lists what is left out. The launcher's
console (build.py's and the game's output) stays in English.

## The English table

`python tools/strings.py` writes `assets/us/strings.txt` from the program on your disc
(`work/boot.elf`). `tools/extract_assets.py` runs it after extracting, and `tools/build.py` runs it
again whenever `tools/data/strings.txt` is newer than the table. It reads every string in the ranges
`tools/data/strings.txt` gives for each section: a zero-terminated string with two letters in a row and
no lower case, `%`, `/`, `\` or `_` (those are file names, the OS's names and format strings).

The ranges were found from the decompiled code (the strings it hands `game_text`) and by running the
test scenarios with `A3MX_TEXT_LOG=FILE`, which makes the game write each string a translation hook
sees, its address and its caller, once each. `python tools/strings.py --survey FILE...` then lists the
program's strings that no range covers yet. Left out on purpose: the fighters' and stages' names, the
staff credits' names, and the title's STREET FIGHTER ALPHA3 / MAX.

These ranges are the one place addresses appear, and they are the tool's map of the US program (as
`tools/asset_layout.py` is of the disc's archives). The game itself never uses them. The Japanese disc's
program is another build, so it will need its own ranges.

## The project's own text

Our menus' words aren't on the disc either, but they are in our source: a `source FILE` line in a
section of `tools/data/strings.txt` makes `tools/strings.py` read that C file's string literals (two
capitals in a row, no lower case, `%`, backslash or `_`; not on log, file or setting-name lines) into
the section, so EX. SETTING's rows and descriptions are `ex_setting.<name>` and so on. GAME OPTION's
descriptions (0.253.0) are `game_option.<name>` (`src/extensions/gameoption.c`), SCREEN SETTING's
`screen_setting.<name>`, and SAVE LOAD's, drawn by `exsetting.c`, `ex_setting.<name>`. Each
description is two lines of at most 32 letters, as `tools/strings.py --check` holds a translation to. They are drawn
through `game_text` like the game's (menulist.c's `menu_str`), so the same hook swaps them. A row whose
text is put together at run time (`1` + `P HEALTH`) has no single string to match yet.

Two layout rules follow the text's length: text the game centres on x 0xC0 by its English (headings
in font 2, the pause menu's rows in font 3, any font whose letter width is known) is centred again by
its translation's length, and code of ours
that lays words out by their length asks for the translation's (`translations_text_of`, as PREVIEW's
PRESS (SELECT) TO JOIN does).

## The story text

The win quotes, the Arcade intros, the pre-fight dialogue, the endings and the network's messages are
the archives' text entries (`assets/us/.../text/*_text_*.bin`): 128-byte records, each its letters' count,
then each line's x and its letters up to a zero, two lines at most. `tools/strings.py` writes them into
`strings.txt` as `story.<folder>.<entry>.<n>`, the two lines joined by `\n`:

```
[story.characters.00_ryu.win.05]
1      = "One fight. One more step on the\npath to becoming a true warrior!"
```

and a translation gives the same id its own one or two lines, each at most 32 letters (`--check` says
so). The profiles (PERSONAL DATA, HEIGHT and so on: 18-byte lines drawn through `game_text`) are
`profile.<folder>.<n>`, each line at most 17 letters.

The game types a record a letter at a time from an object whose +44 points at it; 0x08886EE4
(`object/screen_steps.c`, counter_start) starts it. Its hook (`translations_story`) points +44 at a
record of ours when the language has the text: the translation's lines, each centred where the English
first line's middle was (8 a letter), with their own count, so the typing follows the translation's
length. The scene's timing doesn't change: a record is still one page of up to two lines. (A page break
for a translation that needs four lines would mean an extra page inside the scene's time: not done.)

## Text that is a picture

Some of the game's words are pictures, with no string to swap: the MODE MENU's two-line descriptions
("Experience all the action and / story of the arcade hit !") are one picture per mode. Their English is
transcribed in `tools/data/pictures.txt` (the only English typed into the repo, since the disc has it
only as pixels) and copied into `strings.txt` under `[mode_menu]`, ids `mode_menu.<mode>_1` / `_2`.

Text is the standard (Dan, 2026-12-01), in English too: the game's picture is moved out of sight and the
description's lines are drawn in its place as text (`src/extensions/translations_menu.c`), in the
language chosen, or in English from `strings.txt` (ENGLISH, or a line the language leaves out): font 1's
letters (8 x 16, the text's own font sheet), white with a dark grey edge as the pictures' letters are,
the two lines starting together and centred, as the 2X DRAMATIC BATTLE bar was first drawn, a pixel
lower than the pictures' lines. Up to 32 letters a line. The game's own picture is shown only with the
translations feature off (PSP original, `--no-extensions`) or without `strings.txt` (nothing extracted,
`--no-assets`, which the parity tests use).

NETWORK's own menu (VS MODE, TEAM BATTLE, VARIABLE BATTLE, DRAMATIC BATTLE) has its descriptions the
same way, pictures 15 - 18 of the same run (`mode_menu.net_*`). Its bar has no box of the MODE MENU's
kind to make a row taller, so its lines sit a pixel higher, where the pictures' are.

Some more pictures are drawn as text only in a language that has their lines; in English the pictures
stay (`translations_menu.c`'s captions, looked up by id with `translations_id_own`):

- The ENTRY MODE's help lines and questions (`[entry_mode]`: "This loads the WORLD TOUR / or the ENTRY
  CHARACTER DATA.", "Would you like to delete this data?" and the rest): pictures 9 - 15 and 21 - 23 of
  the menus' sprite set (18), shown by kind-0x85 objects. Up to 29 letters a line (the purple box).
- The ENTRY DATA view's "You do not have / ISM-PLUS." (`[entry_data]`): picture 100 of sprite set 29,
  in the picture's yellow-to-red, a little smaller than font 1.
- WORLD TOUR's LOAD DATA help line (`[world_tour_load]`): picture 87 of sprite set 33.
- World Tour's ISM PLUS gain screen's YOU GOT, KEEP IT and ARE YOU SURE? (`[ism_plus_gain]`) are
  strings of the program (0x08A12DF0, 0x08A12E20, 0x08A12E28), translated as the others; the YES / NO
  under them are `world_tour.yes_2` / `no_2`.
- The ISM PLUS descriptions (`[ism_plus]`, `desc_NN_1` - `_3`): pictures 66 - 90 and 116 - 118 of sprite
  set 29, on EDIT MODE's ISM PLUS EDIT (kind-0x9B objects) and the record screen (ENTRY MODE's VIEW, World
  Tour's SET UP: kind 0x7E). A text's lines are joined and wrapped again in as few lines of up to 32
  letters as it takes, evened out, all at one size, centred in the box: write the sentence across the
  lines as you like; it must fit in 3 lines of 32 (`limits.txt`'s `[ism_plus] ... wrap 3`). The options' names
  (pictures 41 - 65, 113 - 115) stay English: they are the game's terms.
  World Tour's ISM PLUS gain screen (after a fight, beside YOU GOT) shows the same descriptions (kind-0x80
  objects of type 3) and takes the same lines.
- World Tour's condition lines in the INFO box before a fight (`[world_tour_info]`, `info_NNN_1` / `_2`):
  pictures 216 - 230 and 18 - 27 of sprite set 29, kind-0x80 objects. Drawn as text in English too (our
  font for every language), centred on the picture, made smaller to fit the box when a line is long (232
  of the text grid). The box holds its own two objects (0x08B01F80's +40 / +44): a line it no longer holds
  is not drawn.
- The ENTRY screen's tabs (`[entry_tabs]`) and EDIT MODE's SAVE / EXIT (`[edit_buttons]`):
  `translations_tabs.c`, in a blocky letter of ours like the pictures' (A - Z), the chosen tab's
  highlight as wide as its word.
- The MODE MENU's title: the game's MODE MENU text in font 2, as NETWORK's menu draws its title.
- The MODE MENU's tiles, which NETWORK's menu shares, and SURVIVAL's square tiles and EXIT
  (`[mode_menu_tiles]`, `src/extensions/tiles.c`), with EX. DISPLAY's ORIGINAL TILES OFF (ON, the
  default, keeps the game's tiles in every language; OFF letters them in English too): lettered onto the
  tile pages themselves (0x30 - 0x33, and the copy in video memory the game draws from). Inside its frame the tile is a gradient of its own
  light and mid tones (0.264.0: the art wiped and smeared looked bad), and the name is drawn in the tiles'
  own letters (A-Z, 0-9, `.`, `/`, `-`, lifted from the tiles), centred, in the tile's fill colour: closed
  up to fit a 176-wide tile, squeezed across on a 56-wide square (a new line, `\n`, gives two lines). The
  game's tile is kept and put back for ENGLISH; a page loaded afresh is lettered again.
- Any new tile of this kind: `tiles_make` (gradient from / to, text, `TILE_ROW` or `TILE_SQUARE`, icons),
  with its letters per line in `limits.txt` (`[tile_row]` 14, `[tile_square]` 7, by id); a line too long is
  cut short with a full stop.
- The MODE MENU's FRAME TIMING badge (`padicons.c`): FRAME TIMING's words in the language, by their English
  (`translations_text_of`).
- NETWORK's menu bar: a MODE MENU box is made in place of its picture, so it has the same extra row.

`A3MX_DUMP_DESC=FOLDER` writes each description picture the MODE MENU shows as `FOLDER/desc_NN.pgm`,
which is how they were matched to their modes, and every picture of each sprite set an object on
screen uses as `FOLDER/set_SS_NNN.pgm` (how the ENTRY screens' were found).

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
No address appears in a table or in the game's code: the same table works wherever the string lives
(the program's data, an archive loaded anywhere in memory, a menu of ours) and in any region whose
English is the same. The cost is a hash of each string asked for, and only while a language other than
English is chosen.

Two different strings with the same English get the same translation. If that's ever wrong for a
language, the place drawing one of them can be hooked with its own wrapper that looks up by id instead
(`translations_by_id`, to come when it's needed).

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
    if (after) return 0;
    text_log("game_text", a0, c->r[31]);                          /* A3MX_TEXT_LOG */
    c->r[4] = translations_string(a0);                            /* the string is the first argument */
    return 0;
}
```

To add a site:
1. Find the function that receives the string (an argument or a record's field), and declare it
   `SFA_FUNC_WRAPPED(<address>, <name>, translations_<what>)`. Nothing else in the file changes. If the
   file is in the middle of the readable pass, wait for that batch to be merged.
2. Write `translations_<what>` in `translations.c`: before the call, log the string (`text_log`) and
   swap it for `translations_string(string)`. When the string is a field of a record, swap a copy of
   the record or restore the field after the call (`after` = 1), so the game's memory stays as it was.
3. Give its strings ids: a range in `tools/data/strings.txt` for the program's, or (to come) a reader
   in `tools/strings.py` for an archive's.
4. List the site in the table below.

Keep the hooks thin: look up and swap, nothing more. Where the text is laid out (centred, wrapped,
boxed) the game's own code does it from the new string's length, so a longer translation moves as
the English would.

### The sites

| Function | What draws through it | Hooked |
|---|---|---|
| 0x0880A6CC `game_text` (`text/queue.c`) | every text a screen asks for in a frame: the menus, their values, the HUD's words, the staff credits, the bios' lines (`PERSONAL DATA`, from the bio archives) | 0.241.0 |
| 0x088E40D8 `game_text_8` (`network/state.c`) | the network screens' own requests | not yet |
| the MODE MENU's descriptions (pictures; the bar's words object, kind 0x82) | drawn as text over them, at the end of the text pass (`translations_menu.c`, called from `selectscreen.c`) | 0.245.0 |
| the ENTRY screens' pictures (kind-0x85 and kind-0x7E objects) and the MODE MENU's tiles (texture pages 0x30, 0x31, 0x33) | drawn as text over them / lettered into the pages, at the same place | 0.260.0 |
| 0x08886EE4 `counter_start` (`object/screen_steps.c`) | the story text: win quotes, intros, dialogue, endings (the archives' 128-byte records, typed a letter at a time) | 0.257.0 |

## What is translated

The audit of 2026-12-02 (0.274.0), screen by screen. "Text" is the game's own strings through the
game_text hook; "story" the archives' records through the story hook; "caption" a picture moved out of
sight and its words drawn as text (`translations_menu.c`); "tiles" the tile pages lettered (`tiles.c`,
`tiles_make`); "tabs" our blocky letter (`translations_tabs.c`); "ours" the project's own menus.

| Area | Translated | How |
|---|---|---|
| Title, PRESS START, NOW LOADING | yes (the logo and copyright stay) | text |
| MODE MENU: title, tiles, descriptions | yes (tiles with ORIGINAL TILES off) | text, tiles, caption |
| NETWORK's menu: title, tiles, descriptions, messages | yes | text, tiles, caption, story |
| SURVIVAL's menu | yes (tiles with ORIGINAL TILES off) | tiles |
| WORLD TOUR: START MENU, LOAD DATA help, map texts | yes (region and stage names stay) | text, caption |
| ENTRY MODE: tabs, help lines, questions, slots | yes | tabs, caption, text |
| ENTRY DATA view: ISM-PLUS message, exit prompt | yes (the panels' headings stay) | caption, text |
| EDIT MODE: descriptions, SAVE / EXIT, highlights | yes (the panels' headings and the options' names stay) | caption, tabs |
| OPTION MODE and its pages, BUTTON CONFIG, SCREEN SETTING, SAVE LOAD | yes | text, ours |
| EX. SETTING's pages, PLAYER CONFIG, FILTER, PREVIEW, pause menu | yes | ours |
| Character select, battle setup, training menu | yes (names, ISM letters, TURBO n stay) | text |
| Story: win quotes, intros, profiles, dialogue, endings | yes | story, text |
| Score rankings, results, credits' headings | yes (staff names stay) | text |
| The launcher | yes | `tr()` (launcher/lang.cpp) |

## Left in English on purpose

Some of the game stays as it is in every language (Dan, 2026-12-02: they are part of the core game):

- The fight and everything around it drawn as pictures: ROUND n, FIGHT, K.O., PERFECT, TIME OVER, the
  win marks, the super finish and combo banners, the HUD's words and logos (X-ISM / A-ISM / V-ISM, LV,
  MAX), the VS screen, the character select's names and the title and logos.
- Names: the characters', the modes' names where the game spells them out in its own art (WORLD TOUR,
  ARCADE on the tiles), Street Fighter's own terms (Alpha Combo, Super Guard, ISM-PLUS and the like as
  names), the filters' names and categories.
- Abbreviations and numbers: TURBO1 - 7, S.COMBO1 LV1, PPP / KKK, the profiles' measurements in feet.
- Headings painted into a panel's own picture, which can't be swapped without patching over the art:
  EDIT MODE's (EDIT MODE, STATUS EDIT, ISM PLUS EDIT, YOUR ISM PLUS, Available Points, Required Points)
  and the ENTRY DATA view's (ISM PLUS, STATUS, SPEED SELECT).
- Credits' staff names, the world map's regions and stages, network codes (XL, HT, PE ...).

A translation can still translate any of these by id if a language wants to: the exemptions are what
ITALIANO, the reference translation, keeps in English.

## Still to do

- Letters the fonts don't have: new glyphs in the font sheets (assets/extensions/fonts/).
- The 2X DRAMATIC BATTLE description (EX. MODE MENU, on its own branch) as `mode_menu` lines too, once
  that branch is merged.
