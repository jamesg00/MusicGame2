#include "GameState.h"

#include <algorithm>
#include <cmath>
#include <fstream>

#include "core/GameEngine.h"
#include "states/MenuState.h"
#include "states/PauseState.h"
#include "utils/Constants.h"
#include "utils/MathUtils.h"

#include <nlohmann/json.hpp>

namespace {
    float calculateNoteSpeed(float bpm) {
        const float beatDuration = 60.0f / bpm;
        const float travelDistance = Constants::HitY;
        const float beatsToHitLine = travelDistance / 60.0f;
        return travelDistance / (beatsToHitLine * beatDuration);
    }

    const float lanePositions[4] = { 59.0f, 137.0f, 215.0f, 293.0f };
}

void GameState::onEnter(GameEngine& engine) {
    m_noteTexture = engine.resources().loadTexture("note", "assets/images/tool.png");
    engine.resources().loadFont("score", "assets/fonts/upheavtt.ttf", 24);
    engine.resources().loadFont("hit", "assets/fonts/upheavtt.ttf", 18);

    engine.audio().loadSound("hit", "assets/audio/note5.wav");
    engine.audio().loadSound("hit_ok", "assets/audio/note6.wav");

    m_backgrounds = { "assets/images/backgroundd.png", "assets/images/bg.png", "assets/images/cityy.png" };
    m_backgroundIndex = 0;
    m_backgroundTexture = engine.resources().loadTexture("bg0", m_backgrounds[m_backgroundIndex]);

    m_explosionFrames.clear();
    for (int i = 1; i <= 11; ++i) {
        std::string id = "explosion_" + std::to_string(i);
        std::string path = "assets/animations/explosion/frame" + std::to_string(i) + ".png";
        SDL_Texture* frame = engine.resources().loadTexture(id, path);
        if (frame) {
            m_explosionFrames.push_back(frame);
        }
    }

    m_explosions.clear();
    for (int i = 0; i < 4; ++i) {
        m_explosions.emplace_back(lanePositions[i] - 8.0f, Constants::HitY, m_explosionFrames);
    }

    loadLevel("assets/data/level.json", engine);

    m_score = 0;
    m_perfectChain = 0;
    m_noteSpeed = calculateNoteSpeed(135.0f);
    m_songStarted = false;
    m_songStartMs = 0.0f;
    m_songTimeMs = 0.0f;

    engine.audio().loadMusic("song", "assets/audio/Awesomenarnia 124 (1).wav");
    engine.audio().playMusic("song", false);
    m_songStartMs = static_cast<float>(SDL_GetTicks());
    m_songStarted = true;
}

void GameState::onExit(GameEngine& engine) {
    engine.audio().stopMusic();
}

void GameState::handleEvent(GameEngine& engine, const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.scancode == SDL_SCANCODE_ESCAPE) {
            engine.stateManager().push(std::make_unique<PauseState>(), engine);
        }
        if (event.key.scancode == SDL_SCANCODE_B) {
            m_backgroundIndex = (m_backgroundIndex + 1) % static_cast<int>(m_backgrounds.size());
            m_backgroundTexture = engine.resources().loadTexture("bg" + std::to_string(m_backgroundIndex), m_backgrounds[m_backgroundIndex]);
        }
    }
}

void GameState::update(GameEngine& engine, float deltaSeconds) {
    (void)deltaSeconds;
    if (!m_songStarted) {
        return;
    }

    const float nowMs = static_cast<float>(SDL_GetTicks());
    m_songTimeMs = nowMs - m_songStartMs;

    for (auto& note : m_notes) {
        note.update(m_songTimeMs, m_noteSpeed);
    }

    for (auto& explosion : m_explosions) {
        explosion.update(nowMs, 1000.0f / Constants::TargetFps);
    }

    for (auto& indicator : m_hitIndicators) {
        indicator.update(nowMs);
    }

    m_hitIndicators.erase(
        std::remove_if(m_hitIndicators.begin(), m_hitIndicators.end(), [](const HitIndicator& indicator) {
            return !indicator.isAlive();
        }),
        m_hitIndicators.end()
    );

    InputManager& input = engine.input();
    const SDL_Scancode laneKeys[4] = { SDL_SCANCODE_A, SDL_SCANCODE_S, SDL_SCANCODE_D, SDL_SCANCODE_F };

    for (int lane = 0; lane < 4; ++lane) {
        if (!input.isKeyPressed(laneKeys[lane])) {
            continue;
        }

        auto it = std::find_if(m_notes.begin(), m_notes.end(), [lane](const Note& note) {
            return note.lane() == lane;
        });

        if (it != m_notes.end()) {
            handleHit(engine, *it, nowMs);
            m_notes.erase(it);
        }
    }

    m_notes.erase(
        std::remove_if(m_notes.begin(), m_notes.end(), [&](const Note& note) {
            if (note.y() > Constants::ScreenHeight + 40.0f) {
                m_perfectChain = 0;
                m_hitIndicators.emplace_back("Miss", lanePositions[note.lane()], note.y(), nowMs, 800.0f);
                return true;
            }
            return false;
        }),
        m_notes.end()
    );
}

void GameState::render(GameEngine& engine) {
    Renderer& renderer = engine.renderer();
    renderer.clear({0, 0, 0, 255});

    if (m_backgroundTexture) {
        SDL_FRect dest { 0.0f, 0.0f, Constants::ScreenWidth, Constants::ScreenHeight };
        renderer.drawTexture(m_backgroundTexture, dest);
    }

    SDL_Renderer* raw = engine.sdlRenderer();
    for (const auto& note : m_notes) {
        // Simple trail: draw fading dots above the note.
        for (int i = 0; i < 5; ++i) {
            SDL_FRect trail { lanePositions[note.lane()] - 6.0f, note.y() - i * 10.0f, 12.0f, 12.0f };
            SDL_Color color = { 255, 255, 255, static_cast<Uint8>(200 - i * 30) };
            renderer.drawRect(trail, color, true);
        }
        note.render(raw);
    }

    for (const auto& explosion : m_explosions) {
        if (explosion.isActive()) {
            explosion.render(raw);
        }
    }

    TTF_Font* hitFont = engine.resources().getFont("hit");
    const float nowSeconds = m_songTimeMs / 1000.0f;
    for (const auto& indicator : m_hitIndicators) {
        SDL_Color color = {255, 255, 255, 255};
        if (indicator.isAlive()) {
            color = MathUtils::RgbCycle(nowSeconds);
        }
        indicator.render(raw, hitFont, color);
    }

    renderer.drawRect({0.0f, Constants::HitY, Constants::ScreenWidth, 2.0f}, {255, 255, 255, 255}, true);

    TTF_Font* scoreFont = engine.resources().getFont("score");
    SDL_Color scoreColor = (m_perfectChain >= 10) ? MathUtils::RgbCycle(nowSeconds) : SDL_Color{255, 255, 255, 255};
    renderer.drawText(scoreFont, "Score: " + std::to_string(m_score), scoreColor, 12.0f, 12.0f);
}

void GameState::loadLevel(const std::string& path, GameEngine& engine) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return;
    }

    nlohmann::json jsonData;
    file >> jsonData;

    m_notes.clear();
    for (const auto& note : jsonData) {
        int lane = note.at("lane").get<int>();
        float timestamp = note.at("time").get<float>();
        m_notes.emplace_back(lane, timestamp, lanePositions[lane], m_noteTexture);
    }
}

void GameState::handleHit(GameEngine& engine, Note& note, float songTimeMs) {
    const float distance = std::fabs(note.y() - Constants::HitY);
    std::string text = "Miss";

    if (distance < Constants::PerfectWindowPx) {
        text = "Perfect";
        m_score += 2;
        m_perfectChain += 1;
        engine.audio().playSound("hit");
    } else if (distance < Constants::OkWindowPx) {
        text = "OK";
        m_score += 1;
        m_perfectChain = 0;
        engine.audio().playSound("hit_ok");
    } else {
        m_perfectChain = 0;
    }

    m_hitIndicators.emplace_back(text, lanePositions[note.lane()], Constants::HitY, songTimeMs, 800.0f);
    m_explosions[note.lane()].trigger(songTimeMs);
}
