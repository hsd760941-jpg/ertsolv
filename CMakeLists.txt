# Configure with [fxsdk build-cg], which provides the toolchain file and
# module path of the fxSDK for the Casio fx-CG50.
cmake_minimum_required(VERSION 3.15)
project(ERTSOLV C)

include(GenerateG3A)
include(Fxconv)
find_package(Gint 2.9 REQUIRED)

set(SOURCES
    src/main.c
    src/utf8.c
    src/arabic.c
    src/render.c
    src/numfmt.c
    src/earth_solver.c
    src/refs.c
    src/cards.c
    src/calc_launcher.c
)

set(ASSETS_cg
    assets-cg/cards/e01_ch1_astro1.png
    assets-cg/cards/e02_ch1_astro2.png
    assets-cg/cards/e03_ch1_galaxies.png
    assets-cg/cards/e04_ch1_stages1.png
    assets-cg/cards/e05_ch1_stages2.png
    assets-cg/cards/e06_ch2_kepler.png
    assets-cg/cards/e07_ch2_orbits.png
    assets-cg/cards/e08_ch3_minerals.png
    assets-cg/cards/e09_ch4_rocks1.png
    assets-cg/cards/e10_ch4_rocks2.png
    assets-cg/cards/e11_ch4_rocks3.png
    assets-cg/cards/e12_ch5_plates1.png
    assets-cg/cards/e13_ch5_plates2.png
    assets-cg/cards/e14_ch6_volcanoes.png
    assets-cg/cards/e15_ch6_waves.png
    assets-cg/cards/e16_ch6_scales.png
)

fxconv_declare_assets(${ASSETS_cg} WITH_METADATA)

add_executable(ertsolv ${SOURCES} ${ASSETS_cg})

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
