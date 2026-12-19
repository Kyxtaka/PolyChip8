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

// TODO chip8_cpu_fetch
uint16_t chip8_cpu_fetch(chip8_cpu_t *cpu)
{
    uint16_t op_code = chip8_ram_fetch_op_code(cpu->ram, cpu->pc);
    cpu->pc = cpu->pc + 2;
    return op_code;
}

// TODO chip8_decode_op implement remaining test case for decoing op
op_code_t chip8_decode_op(uint16_t op_code)
{
    uint8_t byte_offset_0 = (uint8_t)OP_VALUE_OFFSET0(op_code); // the firs 4 bits from the right
    // uint8_t byte_offset_1 = (uint8_t)OP_VALUE_OFFSET1(op_code);
    uint8_t byte_offset_2 = (uint8_t)OP_VALUE_OFFSET2(op_code);
    uint8_t byte_offset_3 = (uint8_t)OP_VALUE_OFFSET3(op_code);
    op_code_t op = NOT_IMPLEMENTED;
    switch (byte_offset_3)
    {
    case 0x0:
        if (byte_offset_2 != 0x0)
        {

            break;
        }
        else
        {
            if (byte_offset_0 == 0x0)
            {
                op = OP_CLS;
            }
            else if (byte_offset_0 == 0xE)
            {
            }
            break;
        }
    case 0x1:
        op = OP_JMP;
        break;
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
        op = OP_LVR;
        break;
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xA:
        op = OP_LAR;
        break;
    case 0xB:
    case 0xC:
    case 0xD:
        op = OP_DRW;
        break;
    case 0xE:
    case 0xF:
    }
    return op;
}

// TODO Finish Implementation of cpu_execute_op
int chip8_cpu_execute_op(op_code_t op_code, chip8_cpu_t *cpu, uint16_t op_code_value, struct Display *display)
{
    int success = 0;
    switch (op_code)
    {
    case OP_CLS:
        success = CLS(display);
        break;

    case OP_JMP:
        uint16_t extracted_bytes = (uint16_t)(op_code_value & 0x0FFF);
        JMP(&cpu->pc, extracted_bytes);
        break;

    case OP_LVR:
        LVR(cpu->Vx, OP_VALUE_OFFSET2(op_code_value), (uint8_t)(op_code_value & 0x00FF));
        break;

    case OP_LAR:
        LAR(&cpu->I, (uint16_t)(op_code_value & 0x0FFF));
        break;

    case OP_DRW:
        success = DRW(display, &cpu->I, cpu->Vx, OP_VALUE_OFFSET2(op_code_value), OP_VALUE_OFFSET1(op_code_value), OP_VALUE_OFFSET0(op_code_value), cpu->ram);
        break;

    default:
        break;
    }

    return success;
}

int chip8_cpu_fetch_execute(chip8_cpu_t *cpu, struct Display *display)
{
    uint16_t fetched_op_code = chip8_cpu_fetch(cpu);
    op_code_t op_code_type = chip8_decode_op(fetched_op_code);
    int success = chip8_cpu_execute_op(op_code_type, cpu, fetched_op_code, display);
    return success;
}

int chip8_cpu_tick_timers(chip8_cpu_t *cpu)
{
    if (!cpu)
        return 1;
    if (cpu->dt)
        cpu->dt--;
    if (cpu->st)
        cpu->st--;
    return 0;
}