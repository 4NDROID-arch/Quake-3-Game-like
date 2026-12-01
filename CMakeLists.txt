
cmake_minimum_required(VERSION 3.21)

project(
    NITRO_ARENA
    LANGUAGES C CXX ASM
    VERSION 0.1.0
)

psn00bsdk_add_executable(nitro GPREL
    src/main.c
)

psn00bsdk_add_cd_image(
    iso
    nitro
    iso.xml
    DEPENDS nitro system.cnf
)
