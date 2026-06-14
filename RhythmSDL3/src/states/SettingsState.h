#pragma once

#include "states/State.h"

class SettingsState : public State {
public:
    void onEnter(GameEngine& engine) override;
    void onExit(GameEngine& engine) override;
    void handleEvent(GameEngine& engine, const SDL_Event& event) override;
    void update(GameEngine& engine, float deltaSeconds) override;
    void render(GameEngine& engine) override;

private:
    float m_musicVolume;
    float m_sfxVolume;
    bool m_draggingMusic;
    bool m_draggingSfx;
};
