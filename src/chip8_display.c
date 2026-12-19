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

int chip8_display_check_update(struct Display *display)
{
    if (!display)
        return 1;
    if (display->modified == 1 && SDL_AtomicGet(&(display->flag60)))
    {
        if (Display_update(display))
            return 1;
    }
    return 0;
}

int chip8_timers_tick(uint32_t *last_timer_tick, uint8_t *dt, uint8_t *st)
{
    if (!last_timer_tick || !dt || !st)
        return 1;
    uint32_t now = SDL_GetTicks();
    if (now - *last_timer_tick >= 16)
    {
        *last_timer_tick = now;
        if (*dt > 0)
            (*dt)--;
        if (*st > 0)
            (*st)--;
    }
    return 0;
}

int chip8_display_main_loop(struct Display *display, chip8_cpu_t *cpu, bool *main_loop_stop)
{
    if (!display || !cpu || !main_loop_stop)
        return 1;
    SDL_Log("Started main loop execute");
    int i = 0;
    uint32_t last_timer_tick = SDL_GetTicks();
    while (!(*main_loop_stop))
    {
        ++i;
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                *main_loop_stop = true;
            }
        }
        // TODO, continue to implement and enhance cpu fetch execute
        if (chip8_cpu_fetch_execute(cpu, display) != 0)
            return 1;
        if (chip8_display_check_update(display) != 0)
            return 1;
        if (chip8_timers_tick(&last_timer_tick, &cpu->dt, &cpu->st))
            return 1;
        SDL_LogInfo(SDL_LOG_CATEGORY_SYSTEM, "CPU fetch/execute operation %d", ++i);
    }
    SDL_Log("End main loop");
    return 0;
}