#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

class HitIndicator {
public:
    HitIndicator(std::string text, float x, float y, float startMs, float durationMs);

    void update(float nowMs);
    void render(SDL_Renderer* renderer, TTF_Font* font, const SDL_Color& color) const;

    bool isAlive() const;

private:
    std::string m_text;
    float m_x;
    float m_y;
    float m_startMs;
    float m_durationMs;
    float m_alpha;
};
