cmake_minimum_required(VERSION 3.14)
project(PolyChip8_RANDRIANTSOA_MANAMBITSOA VERSION 0.0.1 LANGUAGES C)
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_executable(PolyChip8_RANDRIANTSOA_MANAMBITSOA
    ${CMAKE_SOURCE_DIR}/src/ram/chip8_ram.c
    ${CMAKE_SOURCE_DIR}/src/example.c
    ${CMAKE_SOURCE_DIR}/src/main.c
    ${CMAKE_SOURCE_DIR}/src/chip8_cpu.c
    ${CMAKE_SOURCE_DIR}/src/chip8_asm.c
)

target_include_directories(PolyChip8_RANDRIANTSOA_MANAMBITSOA PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/ram
    ${CMAKE_SOURCE_DIR}/lib/include
    # ${CMAKE_SOURCE_DIR}/lib/lib/SDL2-32-10/SDL2-2.32.10_Mingw32/x86_64-w64-mingw32/include
)

# Using pkg-config to find SDL2
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)

# Using vcpkg to find SDL2
# find_package(SDL2 REQUIRED)

target_link_libraries(PolyChip8_RANDRIANTSOA_MANAMBITSOA PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/lib/mingw64/libprovided.a
    PkgConfig::SDL2
    # SDL2::SDL2 #use this if you are using vcpkg to find SDL2
)

target_compile_options(PolyChip8_RANDRIANTSOA_MANAMBITSOA PRIVATE
    -Wall
    -Wextra
    -fdiagnostics-color=always
    -g
)