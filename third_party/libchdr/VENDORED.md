# Vendored: libchdr (reads CHD disc images)

- Source: https://github.com/rtissera/libchdr, commit 72db197125ab29f1ef3bec4066884ec0e10851c8
  (28 Nov 2026), files copied unchanged.
- Files: `src/` (the library and its codecs, without `libchdr_flac_microflac.cpp`, the optional
  Apache-2.0 FLAC backend libchdr fetches at build time), `include/` (with `dr_libs/dr_flac.h`, the default
  FLAC decoder), and from `deps/` only the decoders: `lzma-26.02/` (`include/`, `src/`, `LICENSE`; not its
  assembly), `miniz-3.1.2/miniz.[ch]`, `zstd-1.6.0/` (the single-file decompressor `zstddeclib.c`, `zstd.h`,
  `zstd_errors.h`). libchdr's own CMake files, tests and tools are left out: `cmake/libchdr.cmake` builds
  the files above with libchdr's default settings (every hunk's CRC checked).
- Licences, all compatible with this project's GPL-3.0-or-later:
  - libchdr: **BSD-3-Clause** (`LICENSE.txt`; Romain Tisserand, and Aaron Giles for the code from MAME)
  - LZMA SDK: **public domain** (`deps/lzma-26.02/LICENSE`; Igor Pavlov)
  - miniz: **MIT** (the notice at the top of `deps/miniz-3.1.2/miniz.c`)
  - zstd: **BSD** (dual BSD / GPLv2, the BSD chosen; `deps/zstd-1.6.0/LICENSE`, added here from
    https://github.com/facebook/zstd, as libchdr's copy of the decompressor carries none)
  - dr_flac: **public domain or MIT-0** (the notice at the end of `include/dr_libs/dr_flac.h`; David Reid)
- Used by `src/platform/disc_image.c`, linked into the launcher (`a3mx-launcher`: its disc check) and
  `a3mx-chd` (`tools/a3mx_chd.c`: what the Python tools read a .chd through). Never by the game.
- To update: copy the same files from a newer commit (keep the folder names libchdr's sources include),
  change the commit above and in `cmake/libchdr.cmake` if files were added, then `tools/pins.py --write`.
- Credited, with the project's other sources, in [ACKNOWLEDGMENTS.md](../../ACKNOWLEDGMENTS.md).
