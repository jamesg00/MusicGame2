#pragma once

#include <memory>

#include <SDL3/SDL.h>

#include "core/StateManager.h"
#include "core/Timer.h"
#include "core/Renderer.h"
#include "managers/InputManager.h"
#include "managers/ResourceManager.h"
#include "managers/AudioManager.h"

class GameEngine {
public:
    GameEngine();
    ~GameEngine();

    bool init();
    void run();
    void shutdown();

    StateManager& stateManager();
    InputManager& input();
    ResourceManager& resources();
    AudioManager& audio();
    Renderer& renderer();
    SDL_Renderer* sdlRenderer();

    void requestQuit();
    bool isRunning() const;

private:
    SDL_Window* m_window;
    SDL_Renderer* m_renderer;
    std::unique_ptr<ResourceManager> m_resources;
    std::unique_ptr<Renderer> m_rendererWrapper;
    StateManager m_stateManager;
    InputManager m_input;
    AudioManager m_audio;
    Timer m_timer;
    bool m_running;
};
