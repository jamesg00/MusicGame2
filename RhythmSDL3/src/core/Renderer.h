#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

class Renderer {
public:
    explicit Renderer(SDL_Renderer* renderer);

    void clear(const SDL_Color& color);
    void present();

    void drawTexture(SDL_Texture* texture, const SDL_FRect& dest, const SDL_FRect* src = nullptr, float rotation = 0.0f);
    void drawRect(const SDL_FRect& rect, const SDL_Color& color, bool filled);
    void drawText(TTF_Font* font, const std::string& text, const SDL_Color& color, float x, float y, float scale = 1.0f);

private:
    SDL_Renderer* m_renderer;
};
