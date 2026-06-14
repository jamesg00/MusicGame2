#include "TitleState.h"

#include "core/GameEngine.h"
#include "states/MenuState.h"
#include "utils/Constants.h"
#include "utils/MathUtils.h"

void TitleState::onEnter(GameEngine& engine) {
    engine.resources().loadFont("title", "assets/fonts/upheavtt.ttf", 48);
    m_time = 0.0f;
}

void TitleState::onExit(GameEngine& engine) {
    (void)engine;
}

void TitleState::handleEvent(GameEngine& engine, const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_SPACE) {
        engine.stateManager().change(std::make_unique<MenuState>(), engine);
    }
}

void TitleState::update(GameEngine& engine, float deltaSeconds) {
    (void)engine;
    m_time += deltaSeconds;
}

void TitleState::render(GameEngine& engine) {
    Renderer& renderer = engine.renderer();
    renderer.clear({0, 0, 0, 255});

    TTF_Font* font = engine.resources().getFont("title");
    if (!font) {
        return;
    }

    const float wave = MathUtils::SineWave(m_time, 5.0f) * 10.0f;
    renderer.drawText(font, "Rhythm Game", {255, 255, 255, 255}, 60.0f, Constants::ScreenHeight / 2.0f + wave);

    const float blink = (static_cast<int>(m_time * 2.0f) % 2 == 0) ? 255.0f : 120.0f;
    renderer.drawText(font, "Press Space", {255, 255, 255, static_cast<Uint8>(blink)}, 85.0f, Constants::ScreenHeight * 0.75f);
}
