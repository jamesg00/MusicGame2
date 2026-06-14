#pragma once

#include <cstdint>

class Timer {
public:
    Timer();

    void reset();
    void tick();

    float deltaSeconds() const;
    float totalSeconds() const;

private:
    uint64_t m_lastTicks;
    uint64_t m_startTicks;
    float m_deltaSeconds;
};
