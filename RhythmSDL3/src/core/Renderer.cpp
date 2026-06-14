#include "Renderer.h"

Renderer::Renderer(SDL_Renderer* renderer) : m_renderer(renderer) {}

void Renderer::clear(const SDL_Color& color) {
    SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderClear(m_renderer);
}

void Renderer::present() {
    SDL_RenderPresent(m_renderer);
}

void Renderer::drawTexture(SDL_Texture* texture, const SDL_FRect& dest, const SDL_FRect* src, float rotation) {
    if (!texture) {
        return;
    }
    SDL_RenderTextureRotated(m_renderer, texture, src, &dest, rotation, nullptr, SDL_FLIP_NONE);
}

void Renderer::drawRect(const SDL_FRect& rect, const SDL_Color& color, bool filled) {
    SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
    if (filled) {
        SDL_RenderFillRect(m_renderer, &rect);
    } else {
        SDL_RenderRect(m_renderer, &rect);
    }
}

void Renderer::drawText(TTF_Font* font, const std::string& text, const SDL_Color& color, float x, float y, float scale) {
    if (!font || text.empty()) {
        return;
    }

    SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), text.size(), color);
    if (!surface) {
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    if (!texture) {
        SDL_DestroySurface(surface);
        return;
    }

    SDL_FRect dest { x, y, surface->w * scale, surface->h * scale };
    SDL_DestroySurface(surface);
    SDL_RenderTexture(m_renderer, texture, nullptr, &dest);
    SDL_DestroyTexture(texture);
}
