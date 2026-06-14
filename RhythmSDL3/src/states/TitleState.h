#pragma once

#include "states/State.h"

class TitleState : public State {
public:
    void onEnter(GameEngine& engine) override;
    void onExit(GameEngine& engine) override;
    void handleEvent(GameEngine& engine, const SDL_Event& event) override;
    void update(GameEngine& engine, float deltaSeconds) override;
    void render(GameEngine& engine) override;

private:
    float m_time;
};
