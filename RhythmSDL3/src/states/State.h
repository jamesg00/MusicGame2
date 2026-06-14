#pragma once

#include <SDL3/SDL.h>

class GameEngine;

class State {
public:
    virtual ~State() = default;

    virtual void onEnter(GameEngine& engine) = 0;
    virtual void onExit(GameEngine& engine) = 0;
    virtual void handleEvent(GameEngine& engine, const SDL_Event& event) = 0;
    virtual void update(GameEngine& engine, float deltaSeconds) = 0;
    virtual void render(GameEngine& engine) = 0;
};
