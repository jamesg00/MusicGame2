#pragma once

#include "states/State.h"
#include <vector>

struct EditorNote {
    float timeMs;
    int lane;
};

class LevelEditorState : public State {
public:
    void onEnter(GameEngine& engine) override;
    void onExit(GameEngine& engine) override;
    void handleEvent(GameEngine& engine, const SDL_Event& event) override;
    void update(GameEngine& engine, float deltaSeconds) override;
    void render(GameEngine& engine) override;

private:
    void saveLevel();

    std::vector<EditorNote> m_notes;
    float m_startMs;
    bool m_recording;
};
