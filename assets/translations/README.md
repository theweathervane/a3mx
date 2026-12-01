# assets/translations/

One file per language, `<language>.txt` in lower case (`italiano.txt`). Each one shows up on OPTION MODE
> EX. SETTING > EX. DISPLAY > LANGUAGE, by its name in capitals (ITALIANO), and is kept in `a3mx.cfg`
as `language=ITALIANO`. Each line gives an id from the English table and its text in that language:

```
[title]
press_start_button = "PREMI START"
```

The ids, and the English each one stands for, are in `assets/us/strings.txt`, which
`python tools/strings.py` writes from your own disc (`tools/extract_assets.py` and `tools/build.py` run
it for you). Copy the lines you translate from there, change the text in quotes, and leave out any you
don't: those stay in English.

| File | Language | Strings | Notes |
|---|---|---|---|
| `launcher/italiano.txt` | Italian | the launcher's own text (334 strings): its Language list on Build / Run, "Italiano (beta)" | `"English" = "Italiano"` lines, keyed by the launcher's English ([TRANSLATIONS.md](../../docs/TRANSLATIONS.md#the-launcher)) |
| `italiano.txt` | Italian | 242 (every distinct English string of the menus) and the MODE MENU's 15 descriptions | the first one, for testing; translated by the project from the English ids |

The format, keeping the spacing and lengths, the characters the fonts can draw, and how the game finds
the strings: [docs/TRANSLATIONS.md](../../docs/TRANSLATIONS.md).
