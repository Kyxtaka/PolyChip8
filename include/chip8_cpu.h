#ifndef _CHIP8_CPU_H_
#define _CHIP8_CPU_H_
#include <stdint.h>
#include "chip8_ram.h"
// #include "display/display.h"

#define MASK_OPERATION_GROUP_CODE = 0xF000
#define MASK_N_VALUE = 0x000F

#define OP_GROUPE(operation) ((operation) & MASK_OPERATION_GROUP_CODE)
#define OP_VALUE_X(operation) ((operation >> 8) & 0x0F)
#define OP_VALUE_Y(operation) ((operation >> 8) & 0x0F)
#define OP_VALUE_N(operation) ((operation) & MASK_N_VALUE)

typedef struct
{
    uint16_t values[16];
    uint8_t sp = 0xF;
} chip8_stack;

typedef struct
{
    uint8_t Vx[16];
    uint16_t I;
    uint16_t pc = 0x200;
    uint8_t dt;
    uint8_t st;
    chip8_stack *stack;
    chip8_ram_t *ram;
} chip8_cpu;

// cpu & stack init
static chip8_stack *init_stack();
static void destroy_stack(chip8_stack *stack);
chip8_cpu *init_cpu(chip8_ram_t *ram);
void destroy_cpu(chip8_cpu *cpu);

// stack function
void add_to_stack(chip8_stack *stack, uint16_t value);
uint16_t pop_stack(chip8_stack *stack);

// core functions

uint16_t read_operation(chip8_cpu *cpu, chip8_ram_t *ram);
uint8_t get_operation_mask(uint16_t operation);

// return type are temp
void decode_operation(uint16_t operation);
void execute_operation(chip8_cpu *cpu, uint8_t mask, uint16_t operation);

#endif