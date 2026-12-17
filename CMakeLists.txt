cmake_minimum_required(VERSION 3.14)
project(PolyChip8_RANDRIANTSOA_MANAMBITSOA VERSION 0.0.1 LANGUAGES C)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Set lib path
set(PROVIDED_BIN_LIB_MINGW64 "${CMAKE_SOURCE_DIR}/lib/lib/mingw64/libprovided.a")
set(PROVIDED_BIN_LIB_ARM64 "${CMAKE_SOURCE_DIR}/lib/lib/arm64/libprovided.a")
set(PROVIDED_BIN_LIB_MSCV "${CMAKE_SOURCE_DIR}/lib/lib/msvc/libprovided.lib")
set(PROVIDED_BIN_LIB_X86_64 "${CMAKE_SOURCE_DIR}/lib/lib/x86_64/libprovided.a")

if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    set(PROVIDED_BIN_LIB ${PROVIDED_BIN_LIB_X86_64})
elseif(${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
    set(PROVIDED_BIN_LIB ${PROVIDED_BIN_LIB_MINGW64})
else()
    set(PROVIDED_BIN_LIB ${PROVIDED_BIN_LIB_MINGW64}) #assuming using windows mingw as default
endif()

set(MY_ROM_PATH ${CMAKE_CURRENT_SOURCE_DIR})

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/config/config.h.in
    ${PROJECT_BINARY_DIR}/include/config.h
)


set(ROMS ${CMAKE_SOURCE_DIR}/static/rom/*)
file(GLOB SRC_LIST ${CMAKE_SOURCE_DIR}/src/*.c ${ROMBINARY})
add_executable(${PROJECT_NAME} ${SRC_LIST})
# add_executable(PolyChip8_RANDRIANTSOA_MANAMBITSOA
#     ${CMAKE_SOURCE_DIR}/src/chip8_ram.c
#     ${CMAKE_SOURCE_DIR}/src/chip8_cpu.c
#     ${CMAKE_SOURCE_DIR}/src/chip8_asm.c
#     ${CMAKE_SOURCE_DIR}/src/example.c
#     ${CMAKE_SOURCE_DIR}/src/main.c
# )

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/lib/include
    ${PROJECT_BINARY_DIR}/include
    # ${CMAKE_SOURCE_DIR}/lib/lib/SDL2-32-10/SDL2-2.32.10_Mingw32/x86_64-w64-mingw32/include
)

# Using pkg-config to find SDL2
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)

# Using vcpkg to find SDL2
# find_package(SDL2 REQUIRED)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROVIDED_BIN_LIB_MINGW64}
    PkgConfig::SDL2
    # SDL2::SDL2 #use this if you are using vcpkg to find SDL2
)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -fdiagnostics-color=always
    -g
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/static/rom
    ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/rom
)
