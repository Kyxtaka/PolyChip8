#include "chip8_cpu.h"

// ---------------------- STACK IMPLEMENTATION ------------------------- //
chip8_stack_t *chip8_stack_init()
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

bool chip8_stack_is_full(chip8_stack_t *stack)
{
    if (stack == NULL)
        return NULL;
    return stack->sp > 0xF;
}

bool chip8_stack_is_empty(chip8_stack_t *stack)
{
    if (stack == NULL)
        return NULL;
    return stack->sp == 0x0;
}

int chip8_stack_push(chip8_stack_t *stack, uint16_t value)
{
    if (stack == NULL || chip8_stack_is_full(stack))
        return 1;
    stack->values[stack->sp++] = value;
    return 0;
}

int chip8_stack_pop(chip8_stack_t *stack, uint16_t *out_value)
{
    if (stack == NULL || chip8_stack_is_empty(stack))
        return 1;
    *out_value = stack->values[--stack->sp];
    return 0;
}

void chip8_stack_is_reset(chip8_stack_t *stack)
{
    if (stack == NULL)
        return;
    for (uint8_t i = 0x0; i < 0xF + 1; i++)
    {
        stack->values[i] = 0x0;
    }
    stack->sp = 0x0;
}

int chip8_stack_destroy(chip8_stack_t *stack)
{
    if (stack == NULL)
        return 1;
    free(stack);
    return 0;
}

// ---------------------- CPU IMPLEMENTATION ------------------------- //

chip8_cpu_t *chip8_cpu_init(chip8_ram_t *ram)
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
    cpu->stack = chip8_stack_init();
    cpu->ram = ram;
    return cpu;
}
