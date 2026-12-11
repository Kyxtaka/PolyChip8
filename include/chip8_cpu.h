#ifndef _CHIP8_CPU_H_
#define _CHIP8_CPU_H_
#include <stdint.h>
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
uint16_t fetch_op_code(chip8_ram_t *ram, uint16_t address);
uint8_t get_op_code_type(uint16_t op_code);
void decode_op_code();
// uint8_t get_operation_mask(uint16_t opcode);


// execute instruction cylcle
void cpu_fetch_execute(chip8_cpu *cpu);
#endif