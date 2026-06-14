#include "LevelEditorState.h"

#include <fstream>

#include "core/GameEngine.h"
#include "states/MenuState.h"
#include "utils/Constants.h"

#include <nlohmann/json.hpp>

void LevelEditorState::onEnter(GameEngine& engine) {
    engine.resources().loadFont("editor", "assets/fonts/upheavtt.ttf", 20);
    engine.audio().loadMusic("editor_song", "assets/audio/Awesomenarnia 124 (1).wav");
    engine.audio().playMusic("editor_song", false);

    m_notes.clear();
    m_startMs = static_cast<float>(SDL_GetTicks());
    m_recording = true;
}

void LevelEditorState::onExit(GameEngine& engine) {
    engine.audio().stopMusic();
}

void LevelEditorState::handleEvent(GameEngine& engine, const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.scancode == SDL_SCANCODE_ESCAPE) {
            saveLevel();
            engine.stateManager().change(std::make_unique<MenuState>(), engine);
        }

        if (event.key.scancode == SDL_SCANCODE_A ||
            event.key.scancode == SDL_SCANCODE_S ||
            event.key.scancode == SDL_SCANCODE_D ||
            event.key.scancode == SDL_SCANCODE_F) {
            float nowMs = static_cast<float>(SDL_GetTicks());
            float timestamp = nowMs - m_startMs;
            int lane = 0;
            if (event.key.scancode == SDL_SCANCODE_A) lane = 0;
            if (event.key.scancode == SDL_SCANCODE_S) lane = 1;
            if (event.key.scancode == SDL_SCANCODE_D) lane = 2;
            if (event.key.scancode == SDL_SCANCODE_F) lane = 3;

            m_notes.push_back({ timestamp, lane });
        }
    }
}

void LevelEditorState::update(GameEngine& engine, float deltaSeconds) {
    (void)engine;
    (void)deltaSeconds;
}

void LevelEditorState::render(GameEngine& engine) {
    Renderer& renderer = engine.renderer();
    renderer.clear({0, 0, 0, 255});

    TTF_Font* font = engine.resources().getFont("editor");
    renderer.drawText(font, "Level Editor", {255, 255, 255, 255}, 110.0f, 40.0f);
    renderer.drawText(font, "Press A/S/D/F to record notes", {200, 200, 200, 255}, 30.0f, 80.0f, 0.7f);
    renderer.drawText(font, "Esc to save and return", {200, 200, 200, 255}, 80.0f, 520.0f, 0.7f);

    for (int i = 1; i < 4; ++i) {
        float x = Constants::LaneWidth * i;
        renderer.drawRect({x, 0.0f, 2.0f, Constants::ScreenHeight}, {255, 255, 255, 100}, true);
    }
}

void LevelEditorState::saveLevel() {
    nlohmann::json data = nlohmann::json::array();
    for (const auto& note : m_notes) {
        data.push_back({ {"time", note.timeMs}, {"lane", note.lane} });
    }

    std::ofstream file("assets/data/level.json");
    if (file.is_open()) {
        file << data.dump(4);
    }
}
