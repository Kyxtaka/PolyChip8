#include <stdio.h>
#include "config.h"
#include "chip8_ram.h"
#include "chip8_cpu.h"
#include "chip8_display.h"

// comment this section depending you run (vs code debug or just the .exe)
#ifndef MY_ROM_PATH
#define MY_ROM_PATH "."
#endif

int main(int argc, char *argv[])
{
    SDL_Log("argc: %d and argv ptr: %p", argc, argv); // added this to avoid -Wunused parametter in compilation process

    // ********************** RAM + CPU ini **********************
    chip8_ram_t *ram = chip8_ram_init();
    chip8_cpu_t *cpu = chip8_cpu_init(ram);
    SDL_Log("CPU and RAM initiated");
    // ***********************************************************

    // ********************** use it if you use vscode debugger *************************
    // char *rom_path = strdup(MY_ROM_PATH);
    // chip8_load_rom(ram, strcat(rom_path, "/static/rom/1-chip8-logo.ch8"));
    // **********************************************************************************

    // ********************** use it if you use vscode debugger *************************
    chip8_load_rom(ram, "./rom/1-chip8-logo.ch8");
    // **********************************************************************************

    // ********************** DISPLAY INIT + Main Loop **********************
    Color black_component_color = {0, 0, 0};
    Color white_component_color = {0, 255, 0};
    bool main_loop_stop = false;
    struct Display display;
    int d_init_status = chip8_display_init(&display, 10, black_component_color, white_component_color);
    SDL_Log("Display initialized");
    int d_runing_status = chip8_display_main_loop(&display, cpu, &main_loop_stop);
    SDL_Log("Display init status: %d and Display runnin status at end: %d", d_init_status, d_runing_status);
    SDL_Log("Out of Displau Main Loop");
    Display_destroy(&display);
    SDL_Log("Destroyed display");
    return 0;
}
