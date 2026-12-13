#include "chip8_cpu.h"

// ---------------------- STACK IMPLEMENTATION ------------------------- //
static chip8_stack *init_stack()
{
    chip8_stack *stack = calloc(1, sizeof(chip8_stack));
    if (stack == NULL)
    {
        printf("Failed to allocate stack memory");
        return NULL;
    }
    stack->sp = 0x0;
    return stack;
}

bool is_full(chip8_stack *stack)
{
    if (stack == NULL)
    {
        return NULL;
    }
    return stack->sp > 0xF;
}

bool is_empty(chip8_stack *stack)
{
    if (stack == NULL)
        return NULL;
    return stack->sp == 0x0;
}

void push(chip8_stack *stack, uint16_t value)
{
    if (stack == NULL || is_full(stack))
    {
        return NULL;
    }
    stack->values[stack->sp] = value;
    stack->sp++;
}

uint16_t pop(chip8_stack *stack)
{
    if (stack == NULL || is_empty(stack))
    {
        return NULL;
    }
    uint16_t value = stack->values[--stack->sp];
    return value;
}

void stack_reset(chip8_stack *stack)
{
    if (stack == NULL)
    {
        return NULL;
    }
    for (uint8_t i = 0x0; i < 0xF + 1; i++)
    {
        stack->values[i] = NULL;
    }
    stack->sp = 0x0;
}

void destroy_stack(chip8_stack *stack)
{
    if (stack == NULL)
    {
        return NULL;
    }
    free(stack);
}

// ---------------------- CPU IMPLEMENTATION ------------------------- //

chip8_cpu *init_cpu()
{
    chip8_cpu *cpu = calloc(1, sizeof(chip8_cpu));
    if (cpu == NULL)
    {
        return NULL;
    }
    cpu->I = NULL; // I don't know, we will provide it later
    cpu->pc = 0x200;
    cpu->dt = NULL; // Same I don't know whats the default value
    cpu->st = NULL; // Still don't know what will ne the default value
    cpu->stack = init_stack();
    cpu->ram = chip8_ram_init();
}
