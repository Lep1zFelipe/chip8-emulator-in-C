#include "./includes/chip8.h"
#include "./includes/display.h"
#include "./includes/audio.h"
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

// * updates delay and sound timers every 60hz
static void update_timers(Chip8 *chip8)
{
    if (chip8->delay_timer > 0) chip8->delay_timer--;

    if (chip8->sound_timer > 0) chip8->sound_timer--;
}

// * looks and sets scale factor from argv
static void set_scale_factor(int argc, char *argv[], Chip8 *chip8)
{
    for (int i = 0; i < argc; i++)
    {
        if ((strcmp(argv[i], "--scale") == 0) && (i + 1 < argc))
            chip8->scale_factor = atoi(argv[i + 1]);
    }
}

static const char* select_rom(int argc, char *argv[])
{
    for (int i = 0; i < argc; i++)
    {
        if ((strcmp(argv[i], "--rom") == 0)){
            if (i + 1 >= argc)
            {
                printf("No path specified, default is set to PONG.\n");
                return "games/PONG";
            }

            return argv[i + 1];
        }
    }

    printf("No path specified, default is set to PONG.\n");
    return "games/PONG";
}

int main(int argc, char *argv[])
{
    // declare all the necessary structs
    Chip8 chip8 = {0};
    Display display = {0};
    Audio audio = {0};

    // initialize structs
    chip8_init(&chip8); // scale factor is set to 20 by deafault

    // set scale factor
    set_scale_factor(argc, argv, &chip8);

    SDL_display_init(&display, &chip8);
    SDL_audio_init(&audio);

    // select and load the ROM
    const char *ibm_logo_test = select_rom(argc, argv);
    chip8_load_rom(&chip8, ibm_logo_test);

    bool running = true;
    SDL_Event event;

    // main loop (60hz)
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
            
            if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP)
                keyboard_handle_event(&chip8, &event);
        }

        uint64_t start = SDL_GetTicks();

        // execute approx (INSTRUCIONS_PER_SEC / TIMER_HZ) instructions
        for (size_t i = 0; i < INSTRUCIONS_PER_SEC / TIMER_HZ; i++)
            chip8_cycle(&chip8);

        uint64_t end = SDL_GetTicks() - start;

        // update display (60hz)
        update_display(&display, chip8.display);

        // play audio as long as sound timer is above 0
        update_audio(&audio, chip8.sound_timer);

        // update timers (60hz)
        update_timers(&chip8);

        SDL_Delay((16.67f > end) ? 16.67f - end : 0);
    }

    // audio cleanup
    SDL_audio_destroy(&audio);

    // display cleanup
    SDL_display_destroy_and_cleanup(&display);

    exit(0);
}