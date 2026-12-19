#ifndef _CHIP8_DISPLAY_H_
#define _CHIP8_DISPLAY_H_
#include <stdint.h>
#include <display/display.h>
#include <SDL2/SDL.h>
#include <stdlib.h>
#include "chip8_cpu.h"
#include "chip8_cpu.h"

/**
 * @brief A type that represent RGB Color component
 *
 */
typedef struct
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
} Color;

/**
 * @brief Create a struct Display with customized black pixel component and white pixel component
 *
 * @param pixel Number of pixel used to render one pixel in the display
 * @param black_component Color component for black pixel
 * @param white_component Color component for white pixel
 * @return struct Display*
 */
int chip8_display_init(struct Display *display, int pixel, Color black_component, Color white_component);

/**
 * @brief Check if display need to be refreshed by checking the modified and flag60 (60Hz) flags
 *
 * @param display The address of the display
 * @return int 0 in case of success or 1 in case of fail
 */
int chip8_display_check_update(struct Display *display);

/**
 * @brief Enter to a while true main loop and start rening every cpu instruction
 *
 * @param display The display of the chip8 emulator (ptr)
 * @param cpu The emulated cpu (ptr)
 * @param ram The emulated RAM (ptr)
 * @param main_loop_stop A point that refers to the boolean value used to stop the main loop (ptr)
 * @return int success/error
 */
int chip8_display_main_loop(struct Display *display, chip8_cpu_t *cpu, bool *main_loop_stop);

/**
 * @brief Decrements dt and st timer if their values are above 0
 *
 * @param last_timer_tick addres of the value where last tick timer has been record
 * @param dt address of the delay timer value
 * @param st address 0f the sound timer value
 * @return int
 */
int chip8_timers_tick(uint32_t *last_timer_tick, uint8_t *dt, uint8_t *st);
// void chip8_stop_main_flag_raised(bool *main_loop_stop);
#endif
