#pragma once

#include <SDL3/SDL.h>

namespace MathUtils {
    float SineWave(float timeSeconds, float frequency, float phase = 0.0f);
    SDL_Color RgbCycle(float timeSeconds, float phaseOffset = 0.0f);
    SDL_Color HsvToRgb(float h, float s, float v);
}
