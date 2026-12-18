#ifndef _CHIP8_DISPLAY_H_
#define _CHIP8_DISPLAY_H_
#include <stdint.h>
#include <display/display.h>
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
 * @brief Enter to a while true main loop and start rening every cpu instruction
 *
 * @param display The display of the chip8 emulator (ptr)
 * @param cpu The emulated cpu (ptr)
 * @param ram The emulated RAM (ptr)
 * @param main_loop_stop A point that refers to the boolean value used to stop the main loop (ptr)
 */
void chip8_display_main_loop(struct Display *display, chip8_cpu_t *cpu, bool *main_loop_stop);

void chip8_stop_main_flag_raised(bool *main_loop_stop);
#endif
