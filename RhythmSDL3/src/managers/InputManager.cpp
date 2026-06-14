#include "InputManager.h"

void InputManager::beginFrame() {
    m_previousKeys = m_currentKeys;
    m_previousMouseButtons = m_currentMouseButtons;
}

void InputManager::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        m_currentKeys[event.key.scancode] = true;
    } else if (event.type == SDL_EVENT_KEY_UP) {
        m_currentKeys[event.key.scancode] = false;
    } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        m_currentMouseButtons[event.button.button] = true;
    } else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
        m_currentMouseButtons[event.button.button] = false;
    } else if (event.type == SDL_EVENT_MOUSE_MOTION) {
        m_mousePosition.x = static_cast<int>(event.motion.x);
        m_mousePosition.y = static_cast<int>(event.motion.y);
    }
}

bool InputManager::isKeyDown(SDL_Scancode scancode) const {
    auto it = m_currentKeys.find(scancode);
    return it != m_currentKeys.end() && it->second;
}

bool InputManager::isKeyPressed(SDL_Scancode scancode) const {
    const bool current = isKeyDown(scancode);
    auto it = m_previousKeys.find(scancode);
    const bool previous = it != m_previousKeys.end() && it->second;
    return current && !previous;
}

bool InputManager::isKeyReleased(SDL_Scancode scancode) const {
    const bool current = isKeyDown(scancode);
    auto it = m_previousKeys.find(scancode);
    const bool previous = it != m_previousKeys.end() && it->second;
    return !current && previous;
}

bool InputManager::isMouseButtonDown(Uint8 button) const {
    auto it = m_currentMouseButtons.find(button);
    return it != m_currentMouseButtons.end() && it->second;
}

bool InputManager::isMouseButtonPressed(Uint8 button) const {
    const bool current = isMouseButtonDown(button);
    auto it = m_previousMouseButtons.find(button);
    const bool previous = it != m_previousMouseButtons.end() && it->second;
    return current && !previous;
}

bool InputManager::isMouseButtonReleased(Uint8 button) const {
    const bool current = isMouseButtonDown(button);
    auto it = m_previousMouseButtons.find(button);
    const bool previous = it != m_previousMouseButtons.end() && it->second;
    return !current && previous;
}

SDL_Point InputManager::mousePosition() const {
    return m_mousePosition;
}
