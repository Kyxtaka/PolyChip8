/*

    Utiliser switch case pour avoir le groupe (1ers 4 bits)
    Pour le reste, utiliser if-else


    Ce qu'il y a à faire :
    - Programmer les fonctions ASM


*/
#include "chip8_asm.h"

/**
 * @brief Clear the actual display
 *
 * @param display the display pointer
 * @return int 0 if success or 1 if it failed
 */
int CLS(struct Display *display)
{
    int success = Display_CLS(display);
    return success;
}

/**
 * @brief Draw a sprite of n bytes size in the screen and update Vf cpu registry if some pixels are ovverided
 *
 * @param display pointer to the actual display sprite
 * @param I address of the current CPU I registry
 * @param Vx_t pointer of the Vx_t used as a registry to the CPU
 * @param Vx index of the value of the registry
 * @param Vy index of the value of the registry
 * @param n Number of bytes read in the ram memory from adress I
 * @param ram pointer to the chip8_ram_memory
 * @return int 0 if success or 1 if error
 */
int DRW(struct Display *display, uint16_t *I, uint8_t *Vx_t, uint8_t Vx, uint8_t Vy, uint8_t n, chip8_ram_t *ram)
{
    if (!display || !I || !Vx_t || !ram)
        return 1;
    struct Sprite *sprite = malloc(sizeof(struct Sprite));
    if (Sprite_init(sprite, n))
    {
        free(sprite);
        return 1;
    }
    for (int i = 0; i < n; i++)
    {
        uint8_t byte = chip8_ram_read(ram, *(I + i));
        if (Sprite_add(sprite, byte))
        {
            Sprite_clear(sprite);
            return 1;
        }
    }
    if (Display_DRW(display, sprite, Vx_t[Vx], Vx_t[Vy], &Vx_t[0xF]))
    {
        Sprite_clear(sprite);
        return 1;
    }
    if (Display_update(display))
        return 1;
    Sprite_clear(sprite);
    return 0;
}

/**
 * @brief
 *
 * @param Vx_t
 * @param Vx
 * @param Vx_value
 */
void LVR(uint8_t *Vx_t, uint8_t Vx, uint8_t Vx_value)
{
    Vx_t[Vx] = Vx_value;
}

/**
 * @brief
 *
 * @param I
 * @param I_value
 */
void LAR(uint16_t *I, uint16_t I_value)
{
    *I = I_value;
}

/**
 * @brief
 *
 * @param pc
 * @param nnn
 */
void JMP(uint16_t *pc, uint16_t nnn)
{
    *pc = *pc + nnn;
}