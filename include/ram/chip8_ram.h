#ifndef _CHIP8_RAM_H_
#define _CHIP8_RAM_H_
#include <stdint.h>
#include <stdio.h>

#define RAM_SATUS_DEFAULT 0
#define RAM_ERROR_FAILED_TO_ALLOCATE 1
#define RAM_ERROR_OUT_OF_BOUNDS 2
#define RAM_ERROR_READ 3
#define RAM_ERROR_NULLPTR 4

extern int RAM_ERROR;

// define a new type --> struct is not mandatory anymore for sizeof and other declaration
typedef struct {
    uint8_t memory[4096];
} chip8_ram_t;

chip8_ram_t* chip8_ram_init();
uint8_t chip8_ram_read(chip8_ram_t* ram, uint16_t address);
void chip8_ram_write(chip8_ram_t* ram, uint16_t address, uint8_t value);
void chip8_ram_destroy(chip8_ram_t* ram);
void chip8_ram_last_operation_status();
bool chip8_ram_check_status(bool reset_status);
#endif