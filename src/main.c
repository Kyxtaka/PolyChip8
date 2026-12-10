#include <stdio.h>
#include "example.h"
#include "chip8_ram.h"
int main(int argc, char *argv[])
{
    printf("argc: %d\n", argc);
    // go();
    // if (argc <= 1) {
    //     printf("rom path missing\n");
    //     exit(1);
    // }*
    chip8_ram_t *ram = chip8_ram_init();
    chip8_load_rom(ram, "C:/PersoNathan/School/Polytech_info/3A_S5/PolyChip8/static/rom/1-chip8-logo.ch8");
    return 0;
}