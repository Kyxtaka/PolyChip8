#include "chip8_display.h"


struct Display *chip8_display_init(int pixel, Color black_component, Color white_component)
{
    struct Display *display;
    if (Display_init(display, pixel))
        return NULL;
    if (Display_set_colors(
            display,
            black_component.r,
            black_component.g,
            black_component.b,
            white_component.r,
            white_component.g,
            white_component.b))
        return NULL;
    return display;
}


void chip8_display_main_loop(struct Display *display, chip8_cpu_t *cpu, chip8_ram_t *ram, bool *main_loop_stop) {
    struct Sprite sprite; //test 
    if (!Sprite_init(&sprite, 6)) //test
    while(*(main_loop_stop) == false) {
        // TODO : cpu fetch execute (cpu, display, ram)
    }
}