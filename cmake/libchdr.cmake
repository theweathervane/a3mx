# libchdr (third_party/libchdr, BSD-3-Clause): reads CHD disc images, MAME's compressed format, so a
# player can keep their own disc as a .chd instead of an .iso (0.334.0, GitHub issue 28). Its decoders
# come with it: LZMA (public domain), miniz for zlib (MIT), zstd's decompressor (BSD), dr_flac (public
# domain / MIT-0). Built here from a fixed list of files rather than libchdr's own CMakeLists, so nothing
# is fetched, nothing is installed and no assembly is needed on any system (Windows, Linux, macOS, Android).
# Used by the launcher (src/launcher/disc_check.cpp) and by a3mx-chd (tools/a3mx_chd.c), never by the game:
# the game reads the files tools/extract_assets.py copied into work/iso/, whichever image they came from.
if(NOT TARGET chdr)
  set(CHDR_DIR "${CMAKE_CURRENT_LIST_DIR}/../third_party/libchdr")
  add_library(chdr STATIC
    "${CHDR_DIR}/src/libchdr_bitstream.c"   "${CHDR_DIR}/src/libchdr_cdrom.c"        "${CHDR_DIR}/src/libchdr_chd.c"
    "${CHDR_DIR}/src/libchdr_codec_avhuff.c" "${CHDR_DIR}/src/libchdr_codec_cdfl.c"  "${CHDR_DIR}/src/libchdr_codec_cdlz.c"
    "${CHDR_DIR}/src/libchdr_codec_cdzl.c"  "${CHDR_DIR}/src/libchdr_codec_cdzs.c"   "${CHDR_DIR}/src/libchdr_codec_flac.c"
    "${CHDR_DIR}/src/libchdr_codec_huff.c"  "${CHDR_DIR}/src/libchdr_codec_lzma.c"   "${CHDR_DIR}/src/libchdr_codec_zlib.c"
    "${CHDR_DIR}/src/libchdr_codec_zstd.c"  "${CHDR_DIR}/src/libchdr_flac.c"         "${CHDR_DIR}/src/libchdr_huffman.c"
    "${CHDR_DIR}/deps/lzma-26.02/src/LzmaDec.c"   "${CHDR_DIR}/deps/miniz-3.1.2/miniz.c"         "${CHDR_DIR}/deps/zstd-1.6.0/zstddeclib.c")
  target_include_directories(chdr PUBLIC "${CHDR_DIR}/include")
  target_include_directories(chdr PRIVATE "${CHDR_DIR}/deps/lzma-26.02/include" "${CHDR_DIR}/deps/miniz-3.1.2" "${CHDR_DIR}/deps/zstd-1.6.0")
  # libchdr's own defaults: whole sectors and subcode, so every hunk's CRC is checked as it is read
  target_compile_definitions(chdr PRIVATE WANT_RAW_DATA_SECTOR=1 WANT_SUBCODE=1 VERIFY_BLOCK_CRC=1 LOWRAM_TARGET=0
    MINIZ_NO_ARCHIVE_APIS MINIZ_NO_DEFLATE_APIS MINIZ_NO_STDIO MINIZ_NO_TIME
    ZSTDLIB_VISIBLE=ZSTDLIB_HIDDEN ZSTDERRORLIB_VISIBLE=ZSTDERRORLIB_HIDDEN)
  if(MSVC)
    target_compile_definitions(chdr PRIVATE _CRT_SECURE_NO_WARNINGS)
  else()
    target_compile_options(chdr PRIVATE -w)       # vendored code, built unchanged
  endif()
  set_target_properties(chdr PROPERTIES POSITION_INDEPENDENT_CODE ON C_STANDARD 99)
endif()
