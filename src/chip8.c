#include "./includes/chip8.h"
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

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
            switch(nn)
            {
                case 0xE0:
                    // 00E0 - CLS: Clear the display
                    memset(chip8->display, 0, sizeof chip8->display);
                    break;
                case 0xEE:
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
        case 0xA:
            // Annn - LD I, addr
            // Set I = nnn
            chip8->I = nnn;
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

    // set everything to 0
    memset(chip8, 0, sizeof(Chip8));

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
}

void chip8_cycle(Chip8 *chip8)
{
    assert(chip8 != NULL);

    uint16_t opcode = fetch(chip8);

    decode_and_execute(chip8, opcode);
}
