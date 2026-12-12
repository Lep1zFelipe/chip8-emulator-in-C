#include "./includes/chip8.h"
#include "./includes/display.h"
#include <SDL2/SDL.h>
#include <assert.h>
#include <stdbool.h>

// * Maps modern keyboard keys to the CHIP-8 hexadecimal keypad layout.
static void keyboard_handle_event(Chip8 *chip8, SDL_Event *event)
{
    assert(chip8 != NULL);
    assert(event != NULL);

    uint8_t pressed = (event->type == SDL_KEYDOWN) ? 1 : 0;

    switch (event->key.keysym.sym)
    {
        case SDLK_1: chip8->keyboard[0x1] = pressed; break;
        case SDLK_2: chip8->keyboard[0x2] = pressed; break;
        case SDLK_3: chip8->keyboard[0x3] = pressed; break;
        case SDLK_4: chip8->keyboard[0xC] = pressed; break;

        case SDLK_q: chip8->keyboard[0x4] = pressed; break;
        case SDLK_w: chip8->keyboard[0x5] = pressed; break;
        case SDLK_e: chip8->keyboard[0x6] = pressed; break;
        case SDLK_r: chip8->keyboard[0xD] = pressed; break;

        case SDLK_a: chip8->keyboard[0x7] = pressed; break;
        case SDLK_s: chip8->keyboard[0x8] = pressed; break;
        case SDLK_d: chip8->keyboard[0x9] = pressed; break;
        case SDLK_f: chip8->keyboard[0xE] = pressed; break;

        case SDLK_z: chip8->keyboard[0xA] = pressed; break;
        case SDLK_x: chip8->keyboard[0x0] = pressed; break;
        case SDLK_c: chip8->keyboard[0xB] = pressed; break;
        case SDLK_v: chip8->keyboard[0xF] = pressed; break;

        default: break;
    }
}

int main(void)
{
    // declare all the necessary structs
    Chip8 chip8 = {0};
    Display display = {0};
    // Audio audio = {0};

    // initialize structs
    chip8_init(&chip8);
    SDL_display_init(&display);
    // audio_init(&audio);

    // select and load the ROM
    const char *ibm_logo_test = "games/tests/3-corax+.ch8"; // TODO: select_rom() function
    chip8_load_rom(&chip8, ibm_logo_test);

    bool running = true;
    SDL_Event event;

    // main loop (60 fps) // TODO: 60 fps implementation
    while (running)
    {   
        // handle events
        while(SDL_PollEvent(&event))
        {
            if(event.type == SDL_QUIT)
            { 
                running = false; 
                break;
            }

            keyboard_handle_event(&chip8, &event);
    
        }

        // run one cycle
        chip8_cycle(&chip8);

        // update display (once per frame)
        update_display(&display, chip8.display);
    }

    // cleanup
    SDL_display_destroy_and_cleanup(&display);
    // audio cleanup

    exit(0);
}