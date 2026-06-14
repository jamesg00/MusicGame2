#pragma once

#include "states/State.h"
#include <string>
#include <vector>

class MenuState : public State {
public:
    void onEnter(GameEngine& engine) override;
    void onExit(GameEngine& engine) override;
    void handleEvent(GameEngine& engine, const SDL_Event& event) override;
    void update(GameEngine& engine, float deltaSeconds) override;
    void render(GameEngine& engine) override;

private:
    void handleSelection(GameEngine& engine, int index);

    std::vector<std::string> m_options;
    int m_hoverIndex;
    float m_time;
    std::vector<SDL_FPoint> m_mouseTrail;
    int m_trailType;
};
