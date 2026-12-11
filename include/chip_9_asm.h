#ifndef _CHIP8_ASM_H
#define _CHIP8_ASM_H
#include <stdint.h>
#include <stdbool.h>

void LVR(uint8_t *Vx[16], uint8_t registry_index, uint8_t value);

#endif