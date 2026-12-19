#include "chip8_display.h"

int chip8_display_init(struct Display *display, int pixel, Color black_component, Color white_component)
{

    if (Display_init(display, pixel))
        return 1;
    if (Display_set_colors(
            display,
            black_component.r,
            black_component.g,
            black_component.b,
            white_component.r,
            white_component.g,
            white_component.b))
        return 1;
    return 0;
}

void chip8_display_main_loop(struct Display *display, chip8_cpu_t *cpu, bool *main_loop_stop)
{
    // TODO add some protection layer to prevent undefined behavior
    SDL_Log("Started main loop execute");
    int i = 0;
    while (*(main_loop_stop) == false)
    {
        chip8_cpu_fetch_execute(cpu, display); // TODO, continue to implement and enhance cpu fetch execute
        // ++i;
        Display_update(display);
        SDL_LogInfo(SDL_LOG_CATEGORY_SYSTEM,"CPU fetch/execute operation %d", ++i);
        SDL_Delay(60); // value used  in the example
    }
    SDL_Log("End main loop");
//     for (int i = 0; i < 512; i++)
//     {
//         chip8_cpu_fetch_execute(cpu, display); // TODO, continue to implement and enhance cpu fetch execute
//         // SDL_Delay(250); // value used  in the example
//     }
}