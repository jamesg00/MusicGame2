#include "core/GameEngine.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <iostream>

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;

    SDL_SetMainReady();

    const int videoDrivers = SDL_GetNumVideoDrivers();
    std::cerr << "SDL video drivers (" << videoDrivers << "): ";
    for (int i = 0; i < videoDrivers; ++i) {
        const char* name = SDL_GetVideoDriver(i);
        if (name) {
            std::cerr << name;
            if (i + 1 < videoDrivers) {
                std::cerr << ", ";
            }
        }
    }
    std::cerr << "\n";

    const int audioDrivers = SDL_GetNumAudioDrivers();
    std::cerr << "SDL audio drivers (" << audioDrivers << "): ";
    for (int i = 0; i < audioDrivers; ++i) {
        const char* name = SDL_GetAudioDriver(i);
        if (name) {
            std::cerr << name;
            if (i + 1 < audioDrivers) {
                std::cerr << ", ";
            }
        }
    }
    std::cerr << "\n";
    GameEngine engine;
    if (!engine.init()) {
        std::cerr << "GameEngine init failed. SDL_GetError(): " << SDL_GetError() << "\n";
        return 1;
    }

    engine.run();
    engine.shutdown();
    return 0;
}
