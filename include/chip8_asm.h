#ifndef _CHIP8_ASM_H_
#define _CHIP8_ASM_H_
#include <stdint.h>
#include <stdbool.h>
#include "chip8_cpu.h"
#include "chip8_ram.h"
#include <display/display.h>
#include <stdio.h>

/**
 * @brief Clears the current display
 * 
 * @param display Display object 
 */
void CLS(struct Display *display);

/**
 * @brief 
 * 
 * @param display 
 * @param I 
 * @param Vx_t 
 * @param Vx 
 * @param Vy 
 * @param n 
 * @param ram 
 */
void DRW(struct Display *display, uint16_t *I, uint8_t *Vx_t[16], uint8_t Vx, uint8_t Vy, uint8_t n, chip8_ram_t *ram);

/**
 * @brief 
 * 
 * @param Vx_t 
 * @param Vx 
 * @param Vx_value 
 */
void LVR(uint8_t *Vx_t[16], uint8_t Vx, uint8_t Vx_value);

/**
 * @brief 
 * 
 * @param I 
 * @param I_value 
 */
void LAR(uint16_t *I, uint16_t I_value);

/**
 * @brief 
 * 
 * @param pc 
 * @param nnn 
 */
void JMP(uint16_t *pc, uint16_t nnn);
#endif