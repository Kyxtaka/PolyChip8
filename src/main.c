#include <stdio.h>
#include "config.h"
#include "chip8_ram.h"
#include "chip8_cpu.h"
#include "chip8_display.h"

// #ifndef MY_ROM_PATH
// #define MY_ROM_PATH "."
// #endif

int main(int argc, char *argv[])
{
    // char *rom_path = strdup(MY_ROM_PATH);
    // chip8_load_rom(ram, strcat(rom_path, "/static/rom/1-chip8-logo.ch8"));

    // compent init : cpu (registry + stack) + init ram (tab + sp)
    chip8_ram_t *ram = chip8_ram_init();
    chip8_cpu_t *cpu = chip8_cpu_init(ram);
    
    chip8_load_rom(ram, "./rom/1-chip8-logo.ch8");
    // Display init + main loop display section 
    Color black_component_color = {0, 0, 0};
    Color white_component_color = {0, 255, 0};
    bool main_loop_stop = false; 
    struct Display *display = chip8_display_init(10, black_component_color, white_component_color); 
    chip8_display_main_loop(display, cpu, ram, &main_loop_stop);
    Display_destroy(display);
    return 0;
}
