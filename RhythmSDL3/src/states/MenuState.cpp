#include "MenuState.h"

#include "core/GameEngine.h"
#include "states/GameState.h"
#include "states/SettingsState.h"
#include "states/LevelEditorState.h"
#include "utils/Constants.h"
#include "utils/MathUtils.h"

void MenuState::onEnter(GameEngine& engine) {
    engine.resources().loadFont("menu", "assets/fonts/upheavtt.ttf", 28);
    engine.audio().loadSound("menu_hover", "assets/audio/note5.wav");

    m_options = { "Play Level", "Settings", "Level Editor", "Quit" };
    m_hoverIndex = -1;
    m_time = 0.0f;
    m_trailType = 1;
    m_mouseTrail.clear();
}

void MenuState::onExit(GameEngine& engine) {
    (void)engine;
}

void MenuState::handleEvent(GameEngine& engine, const SDL_Event& event) {
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
        if (m_hoverIndex >= 0) {
            handleSelection(engine, m_hoverIndex);
        }
    }

    if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.scancode == SDL_SCANCODE_DOWN) {
            m_hoverIndex = (m_hoverIndex + 1) % static_cast<int>(m_options.size());
        } else if (event.key.scancode == SDL_SCANCODE_UP) {
            m_hoverIndex = (m_hoverIndex - 1 + static_cast<int>(m_options.size())) % static_cast<int>(m_options.size());
        } else if (event.key.scancode == SDL_SCANCODE_RETURN) {
            if (m_hoverIndex >= 0) {
                handleSelection(engine, m_hoverIndex);
            }
        } else if (event.key.scancode == SDL_SCANCODE_T) {
            m_trailType = (m_trailType + 1) % 3;
        }
    }
}

void MenuState::update(GameEngine& engine, float deltaSeconds) {
    m_time += deltaSeconds;

    SDL_Point mouse = engine.input().mousePosition();
    SDL_FPoint current { static_cast<float>(mouse.x), static_cast<float>(mouse.y) };
    m_mouseTrail.push_back(current);
    if (m_mouseTrail.size() > 64) {
        m_mouseTrail.erase(m_mouseTrail.begin());
    }

    m_hoverIndex = -1;
    float startY = 220.0f;
    for (size_t i = 0; i < m_options.size(); ++i) {
        SDL_Rect rect { 120, static_cast<int>(startY + static_cast<float>(i) * 50.0f), 160, 35 };
        if (SDL_PointInRect(&mouse, &rect)) {
            if (m_hoverIndex != static_cast<int>(i)) {
                engine.audio().playSound("menu_hover");
            }
            m_hoverIndex = static_cast<int>(i);
        }
    }
}

void MenuState::render(GameEngine& engine) {
    Renderer& renderer = engine.renderer();
    renderer.clear({0, 0, 0, 255});

    TTF_Font* font = engine.resources().getFont("menu");
    if (!font) {
        return;
    }

    for (size_t i = 0; i < m_mouseTrail.size(); ++i) {
        float t = static_cast<float>(i) / static_cast<float>(m_mouseTrail.size());
        SDL_Color color = MathUtils::RgbCycle(m_time + t * 4.0f);
        SDL_FRect dot { m_mouseTrail[i].x, m_mouseTrail[i].y, 4.0f, 4.0f };
        if (m_trailType == 1) {
            renderer.drawRect(dot, color, true);
        } else if (m_trailType == 2) {
            renderer.drawRect({dot.x - 2.0f, dot.y - 2.0f, 8.0f, 8.0f}, {57, 255, 20, static_cast<Uint8>(200 - i)}, false);
        }
    }

    float startY = 220.0f;
    for (size_t i = 0; i < m_options.size(); ++i) {
        SDL_Color color = {255, 255, 255, 255};
        float wave = 0.0f;
        if (static_cast<int>(i) == m_hoverIndex) {
            color = MathUtils::RgbCycle(m_time + static_cast<float>(i));
            wave = MathUtils::SineWave(m_time * 4.0f, 1.0f, static_cast<float>(i)) * 6.0f;
        }
        renderer.drawText(font, m_options[i], color, 120.0f, startY + static_cast<float>(i) * 50.0f + wave);
    }

    renderer.drawText(font, "Press T to change trail", {200, 200, 200, 255}, 80.0f, 520.0f, 0.7f);
}

void MenuState::handleSelection(GameEngine& engine, int index) {
    if (index == 0) {
        engine.stateManager().change(std::make_unique<GameState>(), engine);
    } else if (index == 1) {
        engine.stateManager().change(std::make_unique<SettingsState>(), engine);
    } else if (index == 2) {
        engine.stateManager().change(std::make_unique<LevelEditorState>(), engine);
    } else if (index == 3) {
        engine.requestQuit();
    }
}
