#pragma once

#include <SDL3/SDL.h>
#include <unordered_map>

class InputManager {
public:
    void beginFrame();
    void handleEvent(const SDL_Event& event);

    bool isKeyDown(SDL_Scancode scancode) const;
    bool isKeyPressed(SDL_Scancode scancode) const;
    bool isKeyReleased(SDL_Scancode scancode) const;

    bool isMouseButtonDown(Uint8 button) const;
    bool isMouseButtonPressed(Uint8 button) const;
    bool isMouseButtonReleased(Uint8 button) const;

    SDL_Point mousePosition() const;

private:
    std::unordered_map<SDL_Scancode, bool> m_currentKeys;
    std::unordered_map<SDL_Scancode, bool> m_previousKeys;
    std::unordered_map<Uint8, bool> m_currentMouseButtons;
    std::unordered_map<Uint8, bool> m_previousMouseButtons;
    SDL_Point m_mousePosition { 0, 0 };
};
