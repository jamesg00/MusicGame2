#include "HitIndicator.h"

HitIndicator::HitIndicator(std::string text, float x, float y, float startMs, float durationMs)
    : m_text(std::move(text)), m_x(x), m_y(y), m_startMs(startMs), m_durationMs(durationMs), m_alpha(255.0f) {
}

void HitIndicator::update(float nowMs) {
    const float elapsed = nowMs - m_startMs;
    const float t = elapsed / m_durationMs;
    m_alpha = 255.0f * (1.0f - t);
    if (m_alpha < 0.0f) {
        m_alpha = 0.0f;
    }
}

void HitIndicator::render(SDL_Renderer* renderer, TTF_Font* font, const SDL_Color& color) const {
    if (!font || m_text.empty()) {
        return;
    }

    SDL_Color tinted { color.r, color.g, color.b, static_cast<Uint8>(m_alpha) };
    SDL_Surface* surface = TTF_RenderText_Blended(font, m_text.c_str(), m_text.size(), tinted);
    if (!surface) {
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture) {
        SDL_DestroySurface(surface);
        return;
    }

    SDL_FRect dest { m_x, m_y, static_cast<float>(surface->w), static_cast<float>(surface->h) };
    SDL_DestroySurface(surface);
    SDL_SetTextureAlphaMod(texture, static_cast<Uint8>(m_alpha));
    SDL_RenderTexture(renderer, texture, nullptr, &dest);
    SDL_DestroyTexture(texture);
}

bool HitIndicator::isAlive() const {
    return m_alpha > 0.0f;
}
