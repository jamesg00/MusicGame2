#pragma once

#include "states/State.h"
#include "entities/Note.h"
#include "entities/Explosion.h"
#include "entities/HitIndicator.h"

#include <vector>
#include <string>

class GameState : public State {
public:
    void onEnter(GameEngine& engine) override;
    void onExit(GameEngine& engine) override;
    void handleEvent(GameEngine& engine, const SDL_Event& event) override;
    void update(GameEngine& engine, float deltaSeconds) override;
    void render(GameEngine& engine) override;

private:
    void loadLevel(const std::string& path, GameEngine& engine);
    void handleHit(GameEngine& engine, Note& note, float songTimeMs);

    std::vector<Note> m_notes;
    std::vector<Explosion> m_explosions;
    std::vector<SDL_Texture*> m_explosionFrames;
    std::vector<HitIndicator> m_hitIndicators;

    SDL_Texture* m_noteTexture;
    SDL_Texture* m_backgroundTexture;
    std::vector<std::string> m_backgrounds;
    int m_backgroundIndex;

    float m_songStartMs;
    float m_songTimeMs;
    float m_noteSpeed;
    int m_score;
    int m_perfectChain;
    bool m_songStarted;
};
