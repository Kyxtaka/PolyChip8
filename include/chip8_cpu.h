#ifndef _CHIP8_CPU_H_
#define _CHIP8_CPU_H_
#include <stdint.h>
#include <stdlib.h>
#include "chip8_ram.h"
#include <display/display.h>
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

/**
 * @brief TODO: Stack Struct Desc
 * 
 */
typedef struct
{
    uint16_t values[16];
    uint8_t sp;
} chip8_stack_t;

/**
 * @brief TODO: CPU Struct desctiption
 * 
 */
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

// typedef enum {
//     CLS,
//     DRW,
//     LVR,
//     LAR,
//     JMP
// } op_code_t;

/***************************************************************/
/*                              CPU FUNCTION                   */
/***************************************************************/

/**
 * @brief init a chip8 CPU Emulator
 *
 * @param ram* The pointer to the structure that evumalte the RAM of the chip8 console
 * @return chip8_cpu_t* A pointer that refers to the CPU struct
 */
chip8_cpu_t *chip8_cpu_init(chip8_ram_t *ram);

/**
 * @brief TODO: Doc
 * 
 * @param cpu 
 */
void chip8_cpu_destroy(chip8_cpu_t *cpu);

// op_code_t decode_op(uint8_t byte_offset_0, uint8_t byte_offset_1, uint8_t byte_offset_2, uint8_t byte_offset_3);

/**
 * @brief TODO: Doc
 * 
 * @return uint8_t 
 */
uint8_t chip8_cpu_fetch(chip8_cpu_t);

/**
 * @brief TODO: Doc
 * 
 * @param op_code 
 * @param cpu 
 * @param display 
 * @return int 
 */
int chip8_cpu_execute_op(char op_code, chip8_cpu_t *cpu, struct Display *display);

/**
 * @brief TODO: Doc
 * 
 * @param cpu 
 * @param display 
 */
void chip8_cpu_fetch_execute(chip8_cpu_t *cpu, struct Display *display);

/******************************************************************/
/*                              STACK FUNCTION                   */
/*****************************************************************/

// stack function
chip8_stack_t *chip8_stack_init();
int chip8_stack_destroy(chip8_stack_t *stack);
int chip8_stack_push(chip8_stack_t *stack, uint16_t value);
int chip8_stack_pop(chip8_stack_t *stack, uint16_t *out_value);
bool chip8_stack_is_empty(chip8_stack_t *stack);
bool chip8_stack_is_full(chip8_stack_t *stack);
void chip8_stack_is_reset(chip8_stack_t *stack);



// core functions
// uint8_t get_operation_mask(uint16_t opcode);
// execute instruction cylcle
#endif