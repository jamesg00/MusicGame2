#include "SettingsState.h"

#include <algorithm>

#include "core/GameEngine.h"
#include "states/MenuState.h"
#include "utils/Constants.h"
#include "utils/MathUtils.h"

void SettingsState::onEnter(GameEngine& engine) {
    engine.resources().loadFont("settings", "assets/fonts/upheavtt.ttf", 20);
    m_musicVolume = engine.audio().musicVolume();
    m_sfxVolume = engine.audio().sfxVolume();
    m_draggingMusic = false;
    m_draggingSfx = false;
}

void SettingsState::onExit(GameEngine& engine) {
    (void)engine;
}

void SettingsState::handleEvent(GameEngine& engine, const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE) {
        engine.stateManager().change(std::make_unique<MenuState>(), engine);
    }

    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
        SDL_Point mouse = engine.input().mousePosition();
        SDL_Rect musicRect { 60, 160, 280, 20 };
        SDL_Rect sfxRect { 60, 260, 280, 20 };
        if (SDL_PointInRect(&mouse, &musicRect)) {
            m_draggingMusic = true;
        } else if (SDL_PointInRect(&mouse, &sfxRect)) {
            m_draggingSfx = true;
        }
    }

    if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT) {
        m_draggingMusic = false;
        m_draggingSfx = false;
    }
}

void SettingsState::update(GameEngine& engine, float deltaSeconds) {
    (void)deltaSeconds;
    SDL_Point mouse = engine.input().mousePosition();

    if (m_draggingMusic) {
        float volume = (mouse.x - 60.0f) / 280.0f;
        volume = std::max(0.0f, std::min(1.0f, volume));
        m_musicVolume = volume;
        engine.audio().setMusicVolume(volume);
    }

    if (m_draggingSfx) {
        float volume = (mouse.x - 60.0f) / 280.0f;
        volume = std::max(0.0f, std::min(1.0f, volume));
        m_sfxVolume = volume;
        engine.audio().setSfxVolume(volume);
    }
}

void SettingsState::render(GameEngine& engine) {
    Renderer& renderer = engine.renderer();
    renderer.clear({0, 0, 0, 255});

    TTF_Font* font = engine.resources().getFont("settings");
    if (!font) {
        return;
    }

    renderer.drawText(font, "Settings", {255, 255, 255, 255}, 140.0f, 80.0f);
    renderer.drawText(font, "Music Volume", {255, 255, 255, 255}, 60.0f, 130.0f);
    renderer.drawText(font, "SFX Volume", {255, 255, 255, 255}, 60.0f, 230.0f);

    SDL_FRect musicRect { 60.0f, 160.0f, 280.0f, 20.0f };
    SDL_FRect sfxRect { 60.0f, 260.0f, 280.0f, 20.0f };
    renderer.drawRect(musicRect, {255, 255, 255, 255}, false);
    renderer.drawRect(sfxRect, {255, 255, 255, 255}, false);

    for (int i = 0; i < static_cast<int>(musicRect.w * m_musicVolume); ++i) {
        float hue = (static_cast<float>(i) / musicRect.w) * 0.83f;
        SDL_Color color = MathUtils::HsvToRgb(hue, 1.0f, 1.0f);
        renderer.drawRect({musicRect.x + i, musicRect.y, 1.0f, musicRect.h}, color, true);
    }

    for (int i = 0; i < static_cast<int>(sfxRect.w * m_sfxVolume); ++i) {
        float hue = (static_cast<float>(i) / sfxRect.w) * 0.83f;
        SDL_Color color = MathUtils::HsvToRgb(hue, 1.0f, 1.0f);
        renderer.drawRect({sfxRect.x + i, sfxRect.y, 1.0f, sfxRect.h}, color, true);
    }

    renderer.drawText(font, "Esc to return", {200, 200, 200, 255}, 120.0f, 520.0f, 0.8f);
}
