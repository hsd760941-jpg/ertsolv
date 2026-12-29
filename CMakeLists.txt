# Configure with [fxsdk build-cg], which provides the toolchain file and
# module path of the fxSDK for the Casio fx-CG50.
cmake_minimum_required(VERSION 3.15)
project(ERTSOLV C)

include(GenerateG3A)
find_package(Gint 2.9 REQUIRED)

set(SOURCES
    src/main.c
    src/utf8.c
    src/arabic.c
    src/render.c
    src/numfmt.c
    src/earth_solver.c
    src/refs.c
    src/calc_launcher.c
)

add_executable(ertsolv ${SOURCES})

target_include_directories(ertsolv PRIVATE src)
target_compile_options(ertsolv PRIVATE -std=c11 -Wall -Wextra -Os -Wstack-usage=512 -Werror -fstack-usage)
target_link_libraries(ertsolv Gint::Gint m)

if("${FXSDK_PLATFORM_LONG}" STREQUAL "fxCG50")
    generate_g3a(
        TARGET ertsolv
        OUTPUT "ERTSOLV.g3a"
        NAME "ERTSOLV"
        ICONS assets-cg/icon-uns.png assets-cg/icon-sel.png
    )
else()
    message(FATAL_ERROR "This project targets fx-CG50. Build with: fxsdk build-cg")
endif()
