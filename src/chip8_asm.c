/*

    Utiliser switch case pour avoir le groupe (1ers 4 bits)
    Pour le reste, utiliser if-else


    Ce qu'il y a à faire :
    - Programmer les fonctions ASM


*/

#include "chip8_asm.h"

//void CLS(Display *display);
//void DRW(Display *display, uint16_t *I, uint8_t *Vx_t[16], uint8_t Vx, uint8_t Vy, uint8_t n, chip8_ram_t *ram);


void LVR(uint8_t *Vx_t[16], uint8_t Vx, uint8_t Vx_value) {
    *(Vx_t[Vx]) = Vx_value;
}

void LAR(uint16_t *I, uint16_t I_value) {
    *I = I_value;
}

void JMP(uint16_t *pc, uint16_t nnn) {
    *pc = nnn;
}