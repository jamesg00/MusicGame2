#include "ResourceManager.h"

ResourceManager::ResourceManager(SDL_Renderer* renderer) : m_renderer(renderer) {}

ResourceManager::~ResourceManager() {
    clear();
}

SDL_Texture* ResourceManager::loadTexture(const std::string& id, const std::string& path) {
    auto it = m_textures.find(id);
    if (it != m_textures.end()) {
        return it->second;
    }

    SDL_Texture* texture = IMG_LoadTexture(m_renderer, path.c_str());
    if (texture) {
        m_textures[id] = texture;
    } else {
        SDL_Log("Failed to load texture %s: %s", path.c_str(), SDL_GetError());
    }
    return texture;
}

TTF_Font* ResourceManager::loadFont(const std::string& id, const std::string& path, int size) {
    auto it = m_fonts.find(id);
    if (it != m_fonts.end()) {
        return it->second;
    }

    TTF_Font* font = TTF_OpenFont(path.c_str(), size);
    if (font) {
        m_fonts[id] = font;
    } else {
        SDL_Log("Failed to load font %s: %s", path.c_str(), SDL_GetError());
    }
    return font;
}

SDL_Texture* ResourceManager::getTexture(const std::string& id) const {
    auto it = m_textures.find(id);
    return it != m_textures.end() ? it->second : nullptr;
}

TTF_Font* ResourceManager::getFont(const std::string& id) const {
    auto it = m_fonts.find(id);
    return it != m_fonts.end() ? it->second : nullptr;
}

void ResourceManager::clear() {
    for (auto& [id, texture] : m_textures) {
        SDL_DestroyTexture(texture);
    }
    m_textures.clear();

    for (auto& [id, font] : m_fonts) {
        TTF_CloseFont(font);
    }
    m_fonts.clear();

}
