#include "chip8_cpu.h"

// ---------------------- STACK IMPLEMENTATION ------------------------- //
chip8_stack_t *init_stack()
{
    chip8_stack_t *stack = calloc(1, sizeof(chip8_stack_t));
    if (stack == NULL)
    {
        printf("Failed to allocate stack memory");
        return NULL;
    }
    for (uint8_t i = 0; i <= 0xF; i++)
        stack->values[i] = 0x0;
    stack->sp = 0x0;
    return stack;
}

bool is_full(chip8_stack_t *stack)
{
    if (stack == NULL)
        return NULL;
    return stack->sp > 0xF;
}

bool is_empty(chip8_stack_t *stack)
{
    if (stack == NULL)
        return NULL;
    return stack->sp == 0x0;
}

bool push(chip8_stack_t *stack, uint16_t value)
{
    if (stack == NULL || is_full(stack))
        return false;
    stack->values[stack->sp++] = value;
    return true;
}

bool pop(chip8_stack_t *stack, uint16_t *out_value)
{
    if (stack == NULL || is_empty(stack))
        return false;
    *out_value = stack->values[--stack->sp];
    return true;
}

void stack_reset(chip8_stack_t *stack)
{
    if (stack == NULL)
        return;
    for (uint8_t i = 0x0; i < 0xF + 1; i++)
    {
        stack->values[i] = 0x0;
    }
    stack->sp = 0x0;
}

bool destroy_stack(chip8_stack_t *stack)
{
    if (stack == NULL)
        return false;
    free(stack);
    return true;
}

// ---------------------- CPU IMPLEMENTATION ------------------------- //

chip8_cpu_t *init_cpu(chip8_ram_t *ram)
{
    chip8_cpu_t *cpu = calloc(1, sizeof(chip8_cpu_t));
    if (cpu == NULL)
    {
        return NULL;
    }
    for (uint8_t i = 0x0; i <= 0xF; i++)
        cpu->Vx[i] = 0x0;
    cpu->I = 0x0; // I don't know, we will provide it later
    cpu->pc = 0x200;
    cpu->dt = 0x0; // Same I don't know whats the default value
    cpu->st = 0x0; // Still don't know what will ne the default value
    cpu->stack = init_stack();
    cpu->ram = ram;
    return cpu;
}
