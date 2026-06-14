#include "StateManager.h"
#include "states/State.h"
#include "core/GameEngine.h"

void StateManager::push(std::unique_ptr<State> state, GameEngine& engine) {
    if (state) {
        state->onEnter(engine);
        m_stack.push_back(std::move(state));
    }
}

void StateManager::pop(GameEngine& engine) {
    if (m_stack.empty()) {
        return;
    }
    m_stack.back()->onExit(engine);
    m_stack.pop_back();
}

void StateManager::change(std::unique_ptr<State> state, GameEngine& engine) {
    while (!m_stack.empty()) {
        m_stack.back()->onExit(engine);
        m_stack.pop_back();
    }
    push(std::move(state), engine);
}

State* StateManager::current() {
    if (m_stack.empty()) {
        return nullptr;
    }
    return m_stack.back().get();
}

bool StateManager::empty() const {
    return m_stack.empty();
}
