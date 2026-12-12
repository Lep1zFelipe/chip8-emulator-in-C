#include "./includes/audio.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

// * callback function to play audio
static void audio_callback(void *userdata, uint8_t *stream, int len)
{
    Audio *audio = (Audio *)userdata;
    int16_t *buffer = (int16_t *)stream;
    int samples = len / sizeof(int16_t);

    // fill buffer with audio samples
    for (int i = 0; i < samples; i++)
    {
        buffer[i] = (audio->phase < 0.5f) ? AMPLITUDE : -AMPLITUDE;
        audio->phase += audio->frequency / audio->sample_rate;
        if (audio->phase >= 1.0f)
            audio->phase -= 1.0f;
    }
}

void SDL_audio_init(Audio *audio)
{
    assert(audio != NULL);

    audio->sample_rate = 44100;
    audio->frequency   = 440.0f;
    audio->phase       = 0.0f;

    SDL_AudioSpec spec = {
        .freq     = audio->sample_rate,
        .format   = AUDIO_S16SYS,
        .channels = 1,
        .samples  = BUFFER_SIZE,
        .callback = audio_callback,
        .userdata = audio
    };

    audio->device = SDL_OpenAudioDevice(NULL, 0, &spec, NULL, 0);
    if (audio->device == 0)
    {
        printf("Error initializing SDL audio: %s\n", SDL_GetError());
        exit(1);
    }
}

void update_audio(Audio *audio, uint8_t sound_timer)
{
    assert(audio != NULL);

    SDL_PauseAudioDevice(audio->device, sound_timer == 0);
}

void SDL_audio_destroy(Audio *audio)
{
    assert(audio != NULL);

    SDL_CloseAudioDevice(audio->device);
}