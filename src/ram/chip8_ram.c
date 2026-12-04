#include "chip8_ram.h"
#include <stdlib.h>

// ram error variable for custom handling
int RAM_ERROR = RAM_SATUS_DEFAULT;

chip8_ram_t* chip8_ram_init() {
    RAM_ERROR = RAM_SATUS_DEFAULT;
    chip8_ram_t* ram = calloc(1, sizeof(chip8_ram_t));
    if (ram == NULL) {
        RAM_ERROR = RAM_ERROR_FAILED_TO_ALLOCATE;
    }
    return ram;
}

uint8_t chip8_ram_read(chip8_ram_t* ram, uint16_t address) {
    RAM_ERROR = RAM_SATUS_DEFAULT;
    if (address >= 4096) {
        RAM_ERROR = RAM_ERROR_OUT_OF_BOUNDS;
        return 0;
    }
    return ram->memory[address];
}

void chip8_ram_write(chip8_ram_t* ram, uint16_t adresse, uint8_t value) {
    RAM_ERROR = RAM_SATUS_DEFAULT;
    if (adresse >= 4096) {
        RAM_ERROR = RAM_ERROR_OUT_OF_BOUNDS;
        return;
    }
    ram->memory[adresse] = value;
    if (ram->memory[adresse] != value) {
        RAM_ERROR = RAM_ERROR_READ;
    }
    return;
}

void chip8_ram_destroy(chip8_ram_t* ram) {
    RAM_ERROR = RAM_SATUS_DEFAULT;
    if (ram == NULL) {
        RAM_ERROR = RAM_ERROR_NULLPTR;
        return;
    }
    free(ram);
}

void chip8_ram_last_operation_status() {
    switch (RAM_ERROR)
    {
        case RAM_ERROR_FAILED_TO_ALLOCATE:
            printf("Chip8 ram allocation failed\n");
            break;

        case RAM_ERROR_NULLPTR:
            printf("Null Ptr point to chip8 ram");
            break;
        
        case RAM_ERROR_OUT_OF_BOUNDS:
            printf("Chip8 ram try to acces to an address out of bounds");
            break;
        
        case RAM_ERROR_READ:
            printf("Failed to read memory");
            break;

        default:
            printf("Nothing wrong happend");
            break;
    }
}

/// brief @param reset_status bool to set the the satic value RAM_ERROR to its defaut status
bool chip8_ram_check_status(bool reset_status) {
    if (RAM_ERROR > 0) {
        return false;
    }
    if (reset_status) RAM_ERROR = RAM_SATUS_DEFAULT;
    return true;
}