#include "GameEngine.h"

#include <SDL3_ttf/SDL_ttf.h>

#include "states/TitleState.h"
#include "utils/Constants.h"

GameEngine::GameEngine()
    : m_window(nullptr),
      m_renderer(nullptr),
      m_resources(nullptr),
      m_rendererWrapper(nullptr),
      m_running(false) {
}

GameEngine::~GameEngine() {
    shutdown();
}

bool GameEngine::init() {
    SDL_SetHint(SDL_HINT_APP_NAME, "RhythmSDL3");
    SDL_SetHint(SDL_HINT_RENDER_VSYNC, "0");
    const char* requestedDriver = SDL_GetHint(SDL_HINT_VIDEO_DRIVER);
    if (requestedDriver) {
        SDL_Log("SDL_HINT_VIDEO_DRIVER=%s", requestedDriver);
    }

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init(SDL_INIT_VIDEO) failed: %s", SDL_GetError());
        SDL_Log("Retrying SDL_Init(0) + SDL_InitSubSystem(SDL_INIT_VIDEO)...");
        if (!SDL_Init(0) || !SDL_InitSubSystem(SDL_INIT_VIDEO)) {
            SDL_Log("SDL_InitSubSystem(SDL_INIT_VIDEO) failed: %s", SDL_GetError());
            return false;
        }
    }

    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        SDL_Log("SDL_InitSubSystem(SDL_INIT_AUDIO) failed: %s", SDL_GetError());
    }

    if (!TTF_Init()) {
        SDL_Log("TTF_Init failed: %s", SDL_GetError());
        return false;
    }

    m_window = SDL_CreateWindow("RhythmSDL3", Constants::ScreenWidth, Constants::ScreenHeight, 0);
    if (!m_window) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        return false;
    }

    m_renderer = SDL_CreateRenderer(m_window, nullptr);
    if (!m_renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return false;
    }

    SDL_SetRenderVSync(m_renderer, 0);

    SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_BLEND);

    m_resources = std::make_unique<ResourceManager>(m_renderer);
    m_rendererWrapper = std::make_unique<Renderer>(m_renderer);

    if (!m_audio.init()) {
        SDL_Log("AudioManager init failed. Continuing without audio.");
    }

    m_stateManager.push(std::make_unique<TitleState>(), *this);
    m_timer.reset();
    m_running = true;
    return true;
}

void GameEngine::run() {
    while (m_running && !m_stateManager.empty()) {
        m_input.beginFrame();

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                SDL_Log("Quit event received.");
                m_running = false;
            }
            m_input.handleEvent(event);
            if (m_stateManager.current()) {
                m_stateManager.current()->handleEvent(*this, event);
            }
        }

        m_timer.tick();
        if (m_stateManager.current()) {
            m_stateManager.current()->update(*this, m_timer.deltaSeconds());
        }
        m_audio.update();

        if (m_stateManager.current()) {
            m_stateManager.current()->render(*this);
        }

        m_rendererWrapper->present();
    }
}

void GameEngine::shutdown() {
    m_running = false;
    m_stateManager = StateManager();

    if (m_resources) {
        m_resources->clear();
    }

    m_audio.shutdown();

    m_rendererWrapper.reset();
    m_resources.reset();

    if (m_renderer) {
        SDL_DestroyRenderer(m_renderer);
        m_renderer = nullptr;
    }

    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }

    TTF_Quit();
    SDL_Quit();
}

StateManager& GameEngine::stateManager() {
    return m_stateManager;
}

InputManager& GameEngine::input() {
    return m_input;
}

ResourceManager& GameEngine::resources() {
    return *m_resources;
}

AudioManager& GameEngine::audio() {
    return m_audio;
}

Renderer& GameEngine::renderer() {
    return *m_rendererWrapper;
}

SDL_Renderer* GameEngine::sdlRenderer() {
    return m_renderer;
}

void GameEngine::requestQuit() {
    m_running = false;
}

bool GameEngine::isRunning() const {
    return m_running;
}
