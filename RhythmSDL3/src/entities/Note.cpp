#include "Note.h"

Note::Note(int lane, float timestampMs, float x, SDL_Texture* texture)
    : m_lane(lane), m_timestampMs(timestampMs), m_texture(texture) {
    m_rect = { x, 0.0f, 20.0f, 20.0f };
}

void Note::update(float songTimeMs, float speedPixelsPerSec) {
    // Timing is driven by song time for tight sync between audio and visuals.
    const float deltaMs = songTimeMs - m_timestampMs;
    const float deltaSeconds = deltaMs / 1000.0f;
    m_rect.y = deltaSeconds * speedPixelsPerSec;
}

void Note::render(SDL_Renderer* renderer) const {
    if (m_texture) {
        SDL_RenderTexture(renderer, m_texture, nullptr, &m_rect);
    } else {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &m_rect);
    }
}

int Note::lane() const {
    return m_lane;
}

float Note::y() const {
    return m_rect.y;
}

float Note::timestamp() const {
    return m_timestampMs;
}
