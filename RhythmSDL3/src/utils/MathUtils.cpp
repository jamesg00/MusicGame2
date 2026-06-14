#include "MathUtils.h"

#include <cmath>

namespace MathUtils {
    float SineWave(float timeSeconds, float frequency, float phase) {
        return std::sin(timeSeconds * frequency + phase);
    }

    SDL_Color RgbCycle(float timeSeconds, float phaseOffset) {
        const float angle = timeSeconds + phaseOffset;
        const float r = std::sin(angle) * 0.5f + 0.5f;
        const float g = std::sin(angle + 2.0943951f) * 0.5f + 0.5f;
        const float b = std::sin(angle + 4.1887902f) * 0.5f + 0.5f;
        SDL_Color color { static_cast<Uint8>(r * 255.0f), static_cast<Uint8>(g * 255.0f), static_cast<Uint8>(b * 255.0f), 255 };
        return color;
    }

    SDL_Color HsvToRgb(float h, float s, float v) {
        float c = v * s;
        float x = c * (1.0f - std::fabs(std::fmod(h * 6.0f, 2.0f) - 1.0f));
        float m = v - c;
        float r = 0.0f;
        float g = 0.0f;
        float b = 0.0f;

        if (h < 1.0f / 6.0f) {
            r = c; g = x; b = 0.0f;
        } else if (h < 2.0f / 6.0f) {
            r = x; g = c; b = 0.0f;
        } else if (h < 3.0f / 6.0f) {
            r = 0.0f; g = c; b = x;
        } else if (h < 4.0f / 6.0f) {
            r = 0.0f; g = x; b = c;
        } else if (h < 5.0f / 6.0f) {
            r = x; g = 0.0f; b = c;
        } else {
            r = c; g = 0.0f; b = x;
        }

        SDL_Color color {
            static_cast<Uint8>((r + m) * 255.0f),
            static_cast<Uint8>((g + m) * 255.0f),
            static_cast<Uint8>((b + m) * 255.0f),
            255
        };
        return color;
    }
}
