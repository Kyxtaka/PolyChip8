
#include <stdlib.h>
#include <stdio.h>
#include "chip8_cpu.h"
#include "chip8_asm.h"

static chip8_stack *init_stack() {
    chip8_stack *stack = malloc(sizeof(chip8_stack));
    if (stack == NULL) {
        return NULL;
    }
    stack->sp = 0;
    for (int i = 0; i < 16; i++) {
        stack->values[i] = 0;
    }
    return stack;
}

static void destroy_stack(chip8_stack *stack) {
    if (stack != NULL) {
        free(stack);
    }
}

chip8_cpu *init_cpu(chip8_ram_t *ram) {
    chip8_cpu *cpu = malloc(sizeof(chip8_cpu));
    if (cpu == NULL) {
        return NULL;
    }

    for (int i = 0; i < 16; i++) {
        cpu->Vx[i] = 0;
    }
    cpu->I = 0;
    cpu->pc = 0x200;
    cpu->dt = 0;
    cpu->st = 0;
    cpu->stack = init_stack();
    cpu->ram = ram;

    return cpu;
}

void destroy_cpu(chip8_cpu *cpu) {
    if (cpu != NULL) {
        destroy_stack(cpu->stack);
        free(cpu);
    }
}

void add_to_stack(chip8_stack *stack, uint16_t value) {
    if (stack->sp < 16) {
        stack->values[stack->sp] = value;
        stack->sp++;
    }
}

uint16_t pop_stack(chip8_stack *stack) {
    if (stack->sp > 0) {
        stack->sp--;
        return stack->values[stack->sp];
    }
    return 0;
}