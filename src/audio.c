#include "audio.h"
#include <SDL2/SDL_audio.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_stdinc.h>
#include <stdint.h>

#define SAMPLE_RATE 44000
#define FREQUENCY 440
#define AMPLITUDE 8000

static SDL_AudioDeviceID audio_device;
static int sound_enabled = 0;
static double phase = 0.0;

static void audio_callback(void *userdata , Uint8 *stream , int len){

    (void)userdata;

    int16_t *samples = (int16_t *)stream;
    int sample_count = len / sizeof(int16_t);
   
    for(int i = 0 ; i < sample_count ; i++){

        if(sound_enabled){
            samples[i] = (phase < 0.5) ? AMPLITUDE : -AMPLITUDE;
            phase += (double)FREQUENCY / SAMPLE_RATE;
            if(phase >= 1.0){
                phase -= 1.0;
            }
        }
        else samples[i] = 0;
        
    } 
    
}

int audio_init(void){
    SDL_AudioSpec desired = {0};

    desired.freq = SAMPLE_RATE;
    desired.format = AUDIO_S16SYS;
    desired.channels = 1;
    desired.samples = 1024;
    desired.callback = audio_callback;

    audio_device = SDL_OpenAudioDevice(NULL, 0, &desired, NULL, 0);

    if(audio_device == 0) return -1;

    SDL_PauseAudioDevice(audio_device ,0);

    return 0;
    
}

void audio_set_enabled(int enabled){
    if(audio_device == 0) return ;

    SDL_LockAudioDevice(audio_device);
    sound_enabled = enabled;
    SDL_UnlockAudioDevice(audio_device);
    
}

void audio_close(void){
    if(audio_device != 0){
        SDL_CloseAudioDevice(audio_device);
        audio_device = 0;
    }
    
}