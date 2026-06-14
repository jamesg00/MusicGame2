#include "Timer.h"

#include <SDL3/SDL.h>

Timer::Timer() : m_lastTicks(SDL_GetTicks()), m_startTicks(m_lastTicks), m_deltaSeconds(0.0f) {}

void Timer::reset() {
    m_lastTicks = SDL_GetTicks();
    m_startTicks = m_lastTicks;
    m_deltaSeconds = 0.0f;
}

void Timer::tick() {
    const uint64_t now = SDL_GetTicks();
    const uint64_t diff = now - m_lastTicks;
    m_deltaSeconds = static_cast<float>(diff) / 1000.0f;
    m_lastTicks = now;
}

float Timer::deltaSeconds() const {
    return m_deltaSeconds;
}

float Timer::totalSeconds() const {
    return static_cast<float>(m_lastTicks - m_startTicks) / 1000.0f;
}
