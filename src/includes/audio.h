#ifndef AUDIO_H
#define AUDIO_H
#include <SDL2/SDL.h>
#include <stdint.h>

#define AMPLITUDE 2000
#define BUFFER_SIZE 512

typedef struct {
    SDL_AudioDeviceID device; /**< SDL2 audio device handle. */
    int sample_rate;          /**< Audio sample rate in Hz. */
    float frequency;          /**< Frequency of the beep in Hz. */
    float phase;              /**< Current phase of the square wave oscillator. */
} Audio;

/**
 * @brief Initializes the SDL2 audio subsystem and opens an audio device.
 * @param audio Pointer to the Audio structure to initialize.
 */
void SDL_audio_init(Audio *audio);

/**
 * @brief Updates the audio state based on the CHIP-8 sound timer.
 *
 * Plays the buzzer if sound_timer is non-zero, pauses it otherwise.
 *
 * @param audio       Pointer to the initialized Audio structure.
 * @param sound_timer Current value of the CHIP-8 sound timer.
 */
void update_audio(Audio *audio, uint8_t sound_timer);

/**
 * @brief Destroys all SDL2 audio resources.
 * @param audio Pointer to the Audio structure to destroy.
 */
void SDL_audio_destroy(Audio *audio);

#endif