#pragma once

#include <memory>
#include <vector>

class State;
class GameEngine;

class StateManager {
public:
    void push(std::unique_ptr<State> state, GameEngine& engine);
    void pop(GameEngine& engine);
    void change(std::unique_ptr<State> state, GameEngine& engine);

    State* current();
    bool empty() const;

private:
    std::vector<std::unique_ptr<State>> m_stack;
};
