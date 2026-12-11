#ifndef _CHIP8_ASM_H
#define _CHIP8_ASM_H
#include <stdint.h>
#include <stdbool.h>
#include "display/display.h"
#include "chip8_cpu.h"

/// @brief Clear the display
/// @param Display
void CLS(Display *display);

/// @brief
/// @param display
/// @param cpu
/// @param Vx
/// @param Vy
/// @param n
/// @param ram
void DRW(Display *display, uint16_t *I, uint8_t *Vx_t[16], uint8_t Vx, uint8_t Vy, uint8_t n, chip8_ram_t *ram);

/// @brief Load Value in Registry
/// @param Vx
/// @param Vx_index
/// @param Vx_value
void LVR(uint8_t *Vx_t[16], uint8_t Vx, uint8_t Vx_value);

/// @brief  Load immediate value to I registry
/// @param I Registry address
/// @param I_value The value to set I 
void LAR(uint16_t *I, uint16_t I_value);

/// @brief Replace the pc counter to nnn value in the memory
/// @param pc 
/// @param nnn 
void JMP(uint16_t *pc, unint16_t nnn);
#endif