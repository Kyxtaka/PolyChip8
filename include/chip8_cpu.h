#ifndef _chip8_cpu_t_H_
#define _chip8_cpu_t_H_
#include <stdint.h>
#include <stdlib.h>
#include "chip8_ram.h"
// #include "display/display.h"

#define OP_MASK_OFFSET = 0xF000
#define OP_N_OFFSET = 0x000F

// Assumung that a 2 Byte instruction [IIII] [IIII] [IIII] [IIII]
// OFFEST0 = ---- ---- ---- IIII (right)
// OFFSET1 = ---- ---- IIII ----
// OFFSET2 = ---- IIII ---- ----
// OFFSET3 = IIII ---- ---- ---- (Left upmost bits)
// - = 0
#define OP_VALUE_OFFSET0(operation) ((operation) & OP_N_OFFSET)
#define OP_VALUE_OFFSET1(operation) ((operation >> 4) & 0x0F)
#define OP_VALUE_OFFSET2(operation) ((operation >> 8) & 0x0F)
#define OP_VALUE_OFFSET3(operation) ((operation) & OP_MASK_OFFSET)

typedef struct
{
    uint16_t values[16];
    uint8_t sp;
} chip8_stack_t;

typedef struct
{
    uint8_t Vx[16];
    uint16_t I;
    uint16_t pc;
    uint8_t dt;
    uint8_t st;
    chip8_stack_t *stack;
    chip8_ram_t *ram;
} chip8_cpu_t;

/**
 * @brief init a chip8 CPU Emulator
 *
 * @param ram* The pointer to the structure that evumalte the RAM of the chip8 console
 * @return chip8_cpu_t* A pointer that refers to the CPU struct
 */
chip8_cpu_t *init_cpu(chip8_ram_t *ram);
void destroy_cpu(chip8_cpu_t *cpu);

// stack function
chip8_stack_t *init_stack();
bool destroy_stack(chip8_stack_t *stack);
bool push(chip8_stack_t *stack, uint16_t value);
bool pop(chip8_stack_t *stack, uint16_t *out_value);
bool is_empty(chip8_stack_t *stack);
bool is_full(chip8_stack_t *stack);
void stack_reset(chip8_stack_t *stack);

// core functions
uint16_t fetch_op_code(chip8_ram_t *ram, uint16_t address);
uint8_t get_op_code_type(uint16_t op_code);
void decode_op_code();
// uint8_t get_operation_mask(uint16_t opcode);

// execute instruction cylcle
void cpu_fetch_execute(chip8_cpu_t *cpu);
#endif