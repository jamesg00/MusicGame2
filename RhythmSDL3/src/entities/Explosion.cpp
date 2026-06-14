#include "Explosion.h"

Explosion::Explosion(float x, float y, const std::vector<SDL_Texture*>& frames)
    : m_x(x), m_y(y), m_frames(&frames), m_startMs(0.0f), m_frameIndex(0), m_active(false) {
}

void Explosion::trigger(float nowMs) {
    m_startMs = nowMs;
    m_frameIndex = 0;
    m_active = true;
}

void Explosion::update(float nowMs, float frameDurationMs) {
    if (!m_active || !m_frames || m_frames->empty()) {
        return;
    }
    const float elapsed = nowMs - m_startMs;
    m_frameIndex = static_cast<int>(elapsed / frameDurationMs);
    if (m_frameIndex >= static_cast<int>(m_frames->size())) {
        m_active = false;
    }
}

void Explosion::render(SDL_Renderer* renderer) const {
    if (!m_active || !m_frames || m_frames->empty()) {
        return;
    }
    SDL_Texture* frame = (*m_frames)[m_frameIndex];
    if (!frame) {
        return;
    }
    SDL_FRect dest { m_x, m_y, 32.0f, 32.0f };
    SDL_RenderTexture(renderer, frame, nullptr, &dest);
}

bool Explosion::isActive() const {
    return m_active;
}
