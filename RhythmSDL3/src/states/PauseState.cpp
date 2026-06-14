#include "PauseState.h"

#include "core/GameEngine.h"

void PauseState::onEnter(GameEngine& engine) {
    engine.audio().pauseMusic();
    engine.resources().loadFont("pause", "assets/fonts/upheavtt.ttf", 24);
}

void PauseState::onExit(GameEngine& engine) {
    engine.audio().resumeMusic();
}

void PauseState::handleEvent(GameEngine& engine, const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN && (event.key.scancode == SDL_SCANCODE_P || event.key.scancode == SDL_SCANCODE_ESCAPE)) {
        engine.stateManager().pop(engine);
    }
}

void PauseState::update(GameEngine& engine, float deltaSeconds) {
    (void)engine;
    (void)deltaSeconds;
}

void PauseState::render(GameEngine& engine) {
    Renderer& renderer = engine.renderer();
    renderer.drawRect({0.0f, 0.0f, 400.0f, 600.0f}, {0, 0, 0, 180}, true);

    TTF_Font* font = engine.resources().getFont("pause");
    renderer.drawText(font, "Paused", {255, 255, 255, 255}, 160.0f, 250.0f);
}
