#pragma once

#include <SDL3/SDL.h>

class Note {
public:
    Note(int lane, float timestampMs, float x, SDL_Texture* texture);

    void update(float songTimeMs, float speedPixelsPerSec);
    void render(SDL_Renderer* renderer) const;

    int lane() const;
    float y() const;
    float timestamp() const;

private:
    int m_lane;
    float m_timestampMs;
    SDL_Texture* m_texture;
    SDL_FRect m_rect;
};
