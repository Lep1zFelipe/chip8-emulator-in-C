#ifndef CHIP8_H
#define CHIP8_H
#include <stdint.h>
#include <stdbool.h>

#define DISPLAY_WIDTH 64            /**< Width of the CHIP-8 display in pixels. */
#define DISPLAY_HEIGHT 32           /**< Height of the CHIP-8 display in pixels. */
#define FONT_START 0x0              /**< Start address in memory of the chip8 fonts. */
#define INSTRUCIONS_PER_SEC 800     /**< Instructions CHIP-8 execute per second*/
#define TIMER_HZ 60                 /**< Refresh rate for display and timers*/
typedef struct
{
    uint8_t main_memory[4096];      /**< 4KB of RAM. Programs start at 0x200. Font sprites at 0x000-0x04F. */
    uint8_t registers[16];          /**< 16 general-purpose 8-bit registers (V0-VF). VF is used as a flag by some instructions. */
    uint16_t I;                     /**< Index register, used to store memory addresses. */
    uint8_t delay_timer;            /**< Delay timer, decremented at 60Hz until it reaches zero. */
    uint8_t sound_timer;            /**< Sound timer, decremented at 60Hz. Buzzer sounds while non-zero. */
    uint16_t PC;                    /**< Program counter, points to the currently executing instruction. */
    uint8_t SP;                     /**< Stack pointer, points to the top of the stack. */
    uint16_t stack[16];             /**< Call stack, stores return addresses for up to 16 nested subroutines. */
    uint8_t display[64*32];         /**< Display buffer, 64x32 monochrome pixels. 1 = on, 0 = off. */
    uint8_t keyboard[16];           /**< Keyboard state for 16 keys (0x0-0xF). 1 = pressed, 0 = released. */
    int8_t key;                     /**< Pressed key, set in Fx0A and stored in Vx */
    bool waiting_for_press;         /**< True when waiting for a key press in Fx0A, false otherwise */
    int scale_factor;               /**< Window scale factor set from input arg. */
} Chip8;

/**
 * @brief Initializes the Chip8 structure to its default state.
 *
 * Zeroes all memory and registers, loads the built-in hexadecimal
 * font sprites into interpreter memory (0x000-0x04F), and sets
 * the program counter to 0x200.
 *
 * @param chip8 Pointer to the Chip8 structure to initialize.
 */
void chip8_init(Chip8 *chip8);

/**
 * @brief Executes one cycle of the CHIP-8 CPU.
 *
 * Fetches the next opcode from memory, decodes it, 
 * and executes the corresponding instruction.
 * 
 * @param chip8 Pointer to the Chip8 structure representing the emulator state.
 */
void chip8_cycle(Chip8 *chip8);

/**
 * @brief Loads a CHIP-8 ROM file into memory starting at address 0x200.
 *
 * Opens the specified binary file and reads its contents into the
 * CHIP-8 memory starting at 0x200, where programs are expected to begin.
 * Exits the program if the file cannot be opened, a read error occurs,
 * or the ROM is too large to fit in memory.
 *
 * @param chip8    Pointer to the Chip8 structure to load the ROM into.
 * @param filename Path to the CHIP-8 ROM file to load.
 */
void chip8_load_rom(Chip8 *chip8, const char *filename);

#endif