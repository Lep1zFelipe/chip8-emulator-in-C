#include "./includes/chip8.h"
#include "./includes/display.h"
#include <SDL2/SDL.h>

static void handle_events(bool *running)
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        switch(event.type)
        {
            case SDL_QUIT:
                *running = false;
                break;
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym)
                {
                    case SDLK_ESCAPE:
                        *running = false;
                        break;
                }
                break;
        }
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
    const char *ibm_logo_test = "games/tests/IBM Logo.ch8"; // TODO: select_rom() function
    chip8_load_rom(&chip8, ibm_logo_test);

    bool running = true;

    // main loop (60 fps) // TODO: 60 fps implementation
    while (running)
    {   
        // handle events
        handle_events(&running);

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