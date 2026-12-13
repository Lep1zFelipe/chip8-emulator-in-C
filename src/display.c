#include "./includes/chip8.h"
#include "./includes/display.h"
#include <stdio.h>
#include <assert.h>
#include <stdint.h>

void SDL_display_init(Display *display, Chip8 *chip8)
{
    assert(display != NULL);
    assert(chip8 != NULL);

    // initialize SDL
    if (SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0)
    {
        printf("Error initilizing SDL: %s", SDL_GetError());
        exit(1);
    }

    // create window
    display->window = SDL_CreateWindow("Chip8 Emulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
                        DISPLAY_WIDTH * chip8->scale_factor, DISPLAY_HEIGHT * chip8->scale_factor, 0);

    if (display->window == NULL)
    {
        printf("Error creating SDL window: %s\n", SDL_GetError());
        SDL_Quit();
        exit(1);
    }

    // create renderer to draw on the window. SDL_RENDERER_ACCELERATED uses GPU for faster performance
    display->renderer = SDL_CreateRenderer(display->window, -1, SDL_RENDERER_ACCELERATED);

    if (display->renderer == NULL)
    {
        printf("Error creating SDL renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(display->window);
        SDL_Quit();
        exit(1);
    }

    // finally, create texture to represent the sprites
    display->texture = SDL_CreateTexture(
        display->renderer,
        SDL_PIXELFORMAT_RGBA8888, // 32-bit pixels RGBA
        SDL_TEXTUREACCESS_STREAMING, // changes frequently
        DISPLAY_WIDTH,
        DISPLAY_HEIGHT);

    if (display->texture == NULL)
    {
        printf("Error creating SDL texture: %s\n", SDL_GetError());
        SDL_DestroyRenderer(display->renderer);
        SDL_DestroyWindow(display->window);
        SDL_Quit();
        exit(1);
    }
}

void SDL_display_destroy_and_cleanup(Display *display)
{
    assert(display != NULL);

    // close and destroy texture, renderer and window
    SDL_DestroyTexture(display->texture);
    SDL_DestroyRenderer(display->renderer);
    SDL_DestroyWindow(display->window);

    // quit the initialized SDL subsytem
    SDL_Quit();
}

void update_display(Display *display, uint8_t *display_buffer)
{
    assert(display != NULL);
    assert(display_buffer != NULL);

    // initialize the backbuffer
    SDL_SetRenderDrawColor(display->renderer, 0, 0, 0, 255);
    SDL_RenderClear(display->renderer);

    // convert one bit pixel into 32 bit pixel
    uint32_t pixels[DISPLAY_HEIGHT * DISPLAY_WIDTH];
    for (size_t i = 0; i < DISPLAY_HEIGHT * DISPLAY_WIDTH; i++)
        pixels[i] = (display_buffer[i] == 1) ? COLOR_ON: COLOR_OFF;

    // update the texture
    SDL_UpdateTexture(display->texture, NULL, pixels, DISPLAY_WIDTH * sizeof(uint32_t));

    // copy the texture to the renderer
    SDL_RenderCopy(display->renderer, display->texture, NULL, NULL);

    // present the backbuffer
    SDL_RenderPresent(display->renderer);
}