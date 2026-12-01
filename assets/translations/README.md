# assets/translations/

One file per language, `<language>.txt` in lower case (`french.txt`, `spanish.txt`), chosen with
`language=FRENCH` in `a3mx.cfg` (`[ex setting]`). Each line gives an id from the English table and its
text in that language:

```
[menu]
option_mode = "MODE OPTIONS"
```

The ids, and the English each one stands for, are in `assets/us/strings.txt`, which
`python tools/extract_assets.py` writes from your own disc. Copy the lines you translate from there,
change the text in quotes, and leave out any you don't: those stay in English.

The format, the characters the fonts can draw, and how the game finds the strings:
[docs/TRANSLATIONS.md](../../docs/TRANSLATIONS.md).
