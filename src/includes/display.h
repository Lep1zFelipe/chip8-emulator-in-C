#ifndef DISPLAY_H
#define DISPLAY_H
#include <SDL2/SDL.h>

#define DISPLAY_WIDTH  64    /**< Width of the CHIP-8 display in pixels. */
#define DISPLAY_HEIGHT 32    /**< Height of the CHIP-8 display in pixels. */
#define SCALE 20             /**< Scale factor for the chip8 pixels. */
#define COLOR_OFF 0x000000FF /**< Hexadecimal representation of the 'off' color. */
#define COLOR_ON 0xFFFFFFFF  /**< Hexadecimal representation of the 'on' color. */

typedef struct 
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
} Display;

/**
 * @brief Initializes the SDL2 display.
 *
 * Creates the SDL2 window, renderer, and streaming texture. The window
 * is scaled up (x20) from the native 64x32 CHIP-8 resolution for visibility.
 *
 * @param display Pointer to the Display structure to initialize.
 */
void SDL_display_init(Display *display);

/**
 * @brief Destroys all SDL2 resources and shuts down the subsystem.
 *
 * Frees the texture, renderer, and window, then calls SDL_Quit().
 *
 * @param display Pointer to the Display structure to destroy.
 */
void SDL_display_destroy_and_cleanup(Display *display);

/**
 * @brief
 * 
 * onverts the CHIP-8 display buffer (1-bit pixels) to RGBA format (32-bit pixels).
 * Draws a frame into the GPU texture, then presents the frame.
 * 
 * @param display Pointer to the Display structure to update.
 * @param display_buffer Pointer to the CHIP-8 display array.
 */
void update_display(Display *display, uint8_t *display_buffer);

#endif