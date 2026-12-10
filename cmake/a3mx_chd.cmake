# a3mx-chd (tools/a3mx_chd.c): a disc image's data for the Python tools, .chd or .iso. Needs cmake/libchdr.cmake.
set(_A3MX_ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
add_executable(a3mx-chd "${_A3MX_ROOT}/tools/a3mx_chd.c" "${_A3MX_ROOT}/src/platform/disc_image.c")
target_include_directories(a3mx-chd PRIVATE "${_A3MX_ROOT}/src/platform")
target_link_libraries(a3mx-chd PRIVATE chdr)
if(MINGW)
  target_link_options(a3mx-chd PRIVATE -static)
endif()
