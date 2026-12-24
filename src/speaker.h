#pragma once
#include <SDL3/SDL_audio.h>

class Speaker {
  public:
    Speaker();
    ~Speaker();
    Speaker(const Speaker &) = delete;
    Speaker &operator=(const Speaker &) = delete;

    void update(bool active);

  private:
    SDL_AudioStream *stream = nullptr;
    int phase = 0;
};