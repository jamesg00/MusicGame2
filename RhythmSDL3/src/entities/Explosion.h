#pragma once

#include <SDL3/SDL.h>
#include <vector>

class Explosion {
public:
    Explosion(float x, float y, const std::vector<SDL_Texture*>& frames);

    void trigger(float nowMs);
    void update(float nowMs, float frameDurationMs);
    void render(SDL_Renderer* renderer) const;

    bool isActive() const;

private:
    float m_x;
    float m_y;
    const std::vector<SDL_Texture*>* m_frames;
    float m_startMs;
    int m_frameIndex;
    bool m_active;
};
