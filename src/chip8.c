#include "./includes/chip8.h"
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

/*
 * Fetches the next 16-bit opcode from memory at the current program counter.
 * Combines two consecutive 8-bit memory values into a single 16-bit instruction,
 * then advances the program counter by 2 bytes.
 */
static uint16_t fetch(Chip8 * chip8)
{
    assert(chip8 != NULL);

    uint16_t current_instruction = chip8->PC;

    uint8_t high_byte = chip8->main_memory[current_instruction];
    uint8_t low_byte = chip8->main_memory[current_instruction + 1];

    // combine 2 bytes into one 16 bit number
    uint16_t opcode = high_byte;
    opcode <<= 8;
    opcode |= low_byte;

    // add 2 bytes to the program counter for the next fetch cycle
    chip8->PC += 2;

    return opcode;
}
/*
 * Decodes a 16-bit opcode and executes the matching CHIP-8 instruction.
 * Splits the opcode into its fields (nnn, nn, n, x, y), then uses the
 * high nibble (and the low bits when needed) to choose the operation.
 */
static void decode_and_execute(Chip8 *chip8, uint16_t opcode)
{
    assert(chip8 != NULL);

    // separate opcode into instruction format
    uint16_t nnn = opcode & 0x0FFF;
    uint8_t nn = opcode & 0x0FF;
    uint8_t n = opcode & 0x0F;
    uint8_t x = (opcode >> 8) & 0x0F;
    uint8_t y = (opcode >> 4) & 0x0F;

    // emulate opcode
    uint8_t instruction = (opcode >> 12) & 0x0F;
    switch(instruction)
    {
        case 0x0:
            // switch-case on the third and forth nibble
            switch(nn)
            {
                case 0xE0:
                    // 00E0 - CLS
                    // Clear the display

                    // set all the pixels in display to 0 (off)
                    memset(chip8->display, 0, sizeof chip8->display);
                    break;
                case 0xEE:
                    // 00EE - RET
                    // Return from a subroutine.

                    // set PC to the top of the stack
                    uint8_t top = chip8->SP;
                    chip8->PC = chip8->stack[top];

                    // decremet SP
                    chip8->SP--;
                    break;
                default:
                {
                    printf("Unknown instruction: %d\n", instruction);
                    exit(1);
                    break;
                }
            }

            break;
        case 0x1:
            // 1nnn - JP addr
            // Jump to location nnn
            chip8->PC = nnn;
            break;
        case 0x2:
            // 2nnn - CALL addr
            // Call subroutine at nnn.

            // increment the SP and set the top of the stack to PC, then PC = nnn
            chip8->stack[++chip8->SP] = chip8->PC;
            chip8->PC = nnn;
            break;
        case 0x3:
            // 3xkk - SE Vx, byte
            // Skip next instruction if Vx = kk.
            chip8->PC += (chip8->registers[x] == nn) ? 2 : 0;
            break;
        case 0x4:
            // 4xkk - SNE Vx, byte
            // Skip next instruction if Vx != kk.
            chip8->PC += (chip8->registers[x] != nn) ? 2 : 0;
            break;
        case 0x5:
            // 5xy0 - SE Vx, Vy
            // Skip next instruction if Vx = Vy.
            chip8->PC += (chip8->registers[x] == chip8->registers[y]) ? 2 : 0;
            break;
        case 0x6:
            // 6xkk - LD Vx, byte
            // Set Vx = kk
            chip8->registers[x] = nn;
            break;
        case 0x7:
            // 7xkk - ADD Vx, byte
            // Set Vx = Vx + kk.
            chip8->registers[x] += nn;
            break;
        case 0x8:
            // switch-case for the 8xyN instructions
            switch(n)
            {
                case 0x0:
                    // 8xy0 - LD Vx, Vy
                    // Set Vx = Vy.
                    chip8->registers[x] = chip8->registers[y];
                    break;
                case 0x1:
                    // 8xy1 - OR Vx, Vy
                    // Set Vx = Vx OR Vy.
                    chip8->registers[x] |= chip8->registers[y];
                    chip8->registers[0xF] = 0x0;
                    break;
                case 0x2:
                    // 8xy2 - AND Vx, Vy
                    // Set Vx = Vx AND Vy
                    chip8->registers[x] &= chip8->registers[y];
                    chip8->registers[0xF] = 0x0;
                    break;
                case 0x3:
                    // 8xy3 - XOR Vx, Vy
                    // Set Vx = Vx XOR Vy
                    chip8->registers[x] ^= chip8->registers[y];
                    chip8->registers[0xF] = 0x0;
                    break;
                case 0x4:
                    // 8xy4 - ADD Vx, Vy
                    // Set Vx = Vx + Vy, set VF = carry.
                    uint16_t sum = chip8->registers[x] + chip8->registers[y];

                    // add the registers (only the 8 LSB are stored in Vx if overflowed)
                    chip8->registers[x] = (uint8_t) sum;

                    // set the overflow flag
                    chip8->registers[0xF] = (sum > UINT8_MAX) ? 1 : 0;
                    break;
                case 0x5:
                    // 8xy5 - SUB Vx, Vy
                    // Set Vx = Vx - Vy, set VF = NOT borrow
                    chip8->registers[0xF] = (chip8->registers[x] > chip8->registers[y]) ? 1 : 0;
                    chip8->registers[x] -= chip8->registers[y];
                    break;
                case 0x6:
                    // 8xy6 - SHR Vx {, Vy}
                    // Set Vx = Vx SHR 1.

                    // if the LSB of Vx is one set VF to 1
                    chip8->registers[x] = chip8->registers[y];
                    chip8->registers[0xF] = ((chip8->registers[x] & 0x01) == 1) ? 1 : 0;
                    chip8->registers[x] /= 2;
                    break;
                case 0x7:
                    // 8xy7 - SUBN Vx, Vy
                    // Set Vx = Vy - Vx, set VF = NOT borrow.
                    chip8->registers[0xF] = (chip8->registers[x] < chip8->registers[y]) ? 1 : 0;
                    chip8->registers[x] = chip8->registers[y] - chip8->registers[x];
                    break;
                case 0xE:
                    // 8xyE - SHL Vx {, Vy}
                    // Set Vx = Vx SHL 1.

                    // if the MSB of Vx is one set VF to 1
                    chip8->registers[x] = chip8->registers[y];
                    chip8->registers[0xF] = (((chip8->registers[x] >> 7) & 0x01) == 1) ? 1 : 0;
                    chip8->registers[x] *= 2;
                    break;
            }

            break;
        case 0x9:
            // 9xy0 - SNE Vx, Vy
            // Skip next instruction if Vx != Vy.
            chip8->PC += (chip8->registers[x] != chip8->registers[y]) ? 2 : 0;
            break;
        case 0xA:
            // Annn - LD I, addr
            // Set I = nnn
            chip8->I = nnn;
            break;
        case 0xB:
            // Bnnn - JP V0, addr
            // Jump to location nnn + V0.
            chip8->PC = nnn + chip8->registers[0x0];
            break;
        case 0xC:
            // Cxkk - RND Vx, byte
            // Set Vx = random byte AND kk.

            // generate a random number between 0-255
            uint8_t randy = rand() % 256;

            chip8->registers[x] = randy & nn;
            break;
        case 0xD:
            // Dxyn - DRW Vx, Vy, nibble
            // Display n-byte sprite starting at memory location I at (Vx, Vy), set VF = collision

            // get the x and y coordinates and normalize
            uint8_t x_original_coordinate = chip8->registers[x] % DISPLAY_WIDTH;
            uint8_t y_coordinate = chip8->registers[y] % DISPLAY_HEIGHT;
            
            // set VF flag to 0
            chip8->registers[0xF] = 0;

            // loop over the N rows of the sprites
            for (uint16_t i = chip8->I; i < chip8->I + n; i++)
            {
                // check if I register is trying to access non existing memory
                if (i >= sizeof chip8->main_memory)
                    break;

                // get the sprite_byte
                uint8_t sprite_byte = chip8->main_memory[i];
                uint8_t x_coordinate = x_original_coordinate;

                // loop over the bits of the sprite_byte
                for (size_t j = 0; j < 8; j++)
                {
                    // calculate the index for the x and y coordinates in the display 2d -> 1d
                    size_t index = y_coordinate * DISPLAY_WIDTH + x_coordinate;

                    // get the bit from most to least significant
                    uint8_t sprite_pixel = (sprite_byte >> (7 - j)) & 0x01;

                    // if the sprite pixel is on and the pixel on the screen is on, set the carry/collision flag to 1
                    if (sprite_pixel == 1 && chip8->display[index] == 1) 
                        chip8->registers[0xF] = 1;
                    
                    // toggle (XOR) sprite pixel with display pixel
                    chip8->display[index] ^= sprite_pixel;

                    x_coordinate++;

                    // stop drawing row if hit right edge of screen
                    if (x_coordinate >= DISPLAY_WIDTH) break;
                }

                y_coordinate++;

                // stop drawing the whole sprite if hit the bottom edge of the screen
                if (y_coordinate >= DISPLAY_HEIGHT) break;
            }

            break;
        case 0xE:
            // switch-case for the Exxx instructions
            uint8_t key_value = chip8->registers[x];
            switch (nn)
            {
                case 0x9E:
                    // Ex9E - SKP Vx
                    // Skip next instruction if key with the value of Vx is pressed.
                    if (chip8->keyboard[key_value] == 1)
                        chip8->PC += 2;
                    break;
                case 0xA1:
                    // ExA1 - SKNP Vx
                    // Skip next instruction if key with the value of Vx is not pressed.
                    if (chip8->keyboard[key_value] == 0)
                        chip8->PC += 2;
                    break;
            }

            break;
        case 0xF:
            // switch-case for the Fxxx instructions
            switch(nn)
            {
                case 0x07:
                    // Fx07 - LD Vx, DT
                    // Set Vx = delay timer value.
                    chip8->registers[x] = chip8->delay_timer;
                    break;
                case 0x0A:
                    // Fx0A - LD Vx, K
                    // Wait for a key press, store the value of the key in Vx.

                    if (chip8->key != -1 && chip8->keyboard[chip8->key] == 0x0)
                    {
                        chip8->waiting_for_press = true;
                        chip8->registers[x] = chip8->key;
                        chip8->key = -1;
                        
                        return;
                    }

                    // look if any key was pressed
                    for (size_t i = 0; i < sizeof chip8->keyboard; i++)
                    {
                        if (chip8->keyboard[i] == 0x01)
                        {
                            chip8->waiting_for_press = false;
                            chip8->key = i;
                            break;
                        }
                    }
                    
                    // decrement PC to come back to the same instruction
                    chip8->PC -= 2;
                    
                    break;
                case 0x15:
                    // Fx15 - LD DT, Vx
                    // Set delay timer = Vx.
                    chip8->delay_timer = chip8->registers[x];
                    break;
                case 0x18:
                    // Fx18 - LD ST, Vx
                    // Set sound timer = Vx.
                    chip8->sound_timer = chip8->registers[x];
                    break;
                case 0x1E:
                    // Fx1E - ADD I, Vx
                    // Set I = I + Vx.
                    uint16_t sum = chip8->I + chip8->registers[x];
                    
                    // set VF to 1 if I overflows above 1000
                    if (sum >= 0x1000) chip8->registers[0xF] = 1;

                    chip8->I = sum;
                    break;
                case 0x29:
                    // Fx29 - LD F, Vx
                    // Set I = location of sprite for digit Vx.

                    // get the las nibble, thats the character
                    chip8->I = FONT_START + (chip8->registers[x] & 0x0F) * 5;
                    break;
                case 0x33:
                    // Fx33 - LD B, Vx
                    // Store BCD representation of Vx in memory locations I, I+1, and I+2.
                    uint8_t VX_value = chip8->registers[x];

                    for (size_t i = chip8->I + 2; i >= chip8->I; --i)
                    {
                        chip8->main_memory[i] = VX_value % 10;
                        VX_value /= 10;
                    }

                    break;
                case 0x55:
                    // Fx55 - LD [I], Vx
                    // Store registers V0 through Vx in memory starting at location I.
                    for (size_t i = 0; i <= x; ++i)
                        chip8->main_memory[chip8->I + i] = chip8->registers[i];

                    break;
                case 0x65:
                    // Fx65 - LD Vx, [I]
                    // Read registers V0 through Vx from memory starting at location I.
                    for (size_t i = 0; i <= x; ++i)
                        chip8->registers[i] = chip8->main_memory[chip8->I + i];

                    break;
            }

            break;

        default:
            printf("Instruction not supported: %d0", instruction);
            exit(1);
    }
}

void chip8_load_rom(Chip8 *chip8, const char *filename)
{
    assert(chip8 != NULL);

    // read binary file
    FILE *file = fopen(filename, "rb");

    if (file == NULL) 
    {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    // check size
    fseek(file, 0, SEEK_END);
    size_t rom_size = ftell(file);
    size_t max_size = sizeof chip8->main_memory - 0x200;
    rewind(file);

    if (rom_size > max_size)
    {
        printf("Error: file size is too big");
        exit(1);
    }

    // read file into memory. Starting point is 0x200
    size_t bytes_read = fread(&chip8->main_memory[0x200], 1, rom_size, file);

    if(bytes_read < rom_size && ferror(file))
    {
        printf("Error reading file: %s\n", filename);
        exit(1);
    }

    fclose(file);
}

void chip8_init(Chip8 *chip8)
{
    assert(chip8 != NULL);

    // randomize the random number generator
    srand(time(NULL));

    // set everything to 0
    memset(chip8, 0, sizeof(Chip8));

    // default scale factor
    chip8->scale_factor = 20;

    // program counter points to the 0x200 location
    chip8->PC = 0x200;
    
    // default chip8 fonts
    const uint8_t font[] = {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };

    // copy the fonts in the interpreter memory space
    memcpy(chip8->main_memory, font, sizeof(font));

    // default values for instruction Fx0A
    chip8->key = -1;
    chip8->waiting_for_press = true;
}

void chip8_cycle(Chip8 *chip8)
{
    assert(chip8 != NULL);

    uint16_t opcode = fetch(chip8);

    decode_and_execute(chip8, opcode);
}
