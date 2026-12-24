#include "speaker.h"
#include <SDL3/SDL_audio.h>
#include <string>

Speaker::Speaker() {
    SDL_AudioSpec spec{SDL_AUDIO_F32, 1, 44100};
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
                                       &spec, nullptr, nullptr);
    if (!stream) {
        throw std::runtime_error(std::string("Audio failed: ") + SDL_GetError());
    }
    SDL_ResumeAudioStreamDevice(stream);
}

Speaker::~Speaker() {
    SDL_DestroyAudioStream(stream);
}

void Speaker::update(bool active) {
    if (!active) {
        SDL_ClearAudioStream(stream);
        return;
    }

    float samples[735]; // one frame of audio: 44100 / 60
    while (SDL_GetAudioStreamQueued(stream) < static_cast<int>(3 * sizeof(samples))) {
        for (float &s : samples) {
            s = phase < 50 ? 0.1f : -0.1f; // square wave
            phase = (phase + 1) % 100;     // 44100 / 100 = 441 Hz
        }
        SDL_PutAudioStreamData(stream, samples, sizeof(samples));
    }
}