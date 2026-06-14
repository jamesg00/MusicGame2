#pragma once

#include <SDL3/SDL.h>
#include <string>
#include <unordered_map>
#include <vector>

class AudioManager {
public:
    AudioManager();
    ~AudioManager();

    bool init();
    void shutdown();
    void update();

    bool loadSound(const std::string& id, const std::string& path);
    bool loadMusic(const std::string& id, const std::string& path);

    void playSound(const std::string& id);
    void stopSound(const std::string& id);

    void playMusic(const std::string& id, bool loop = true);
    void stopMusic();
    void pauseMusic();
    void resumeMusic();

    void setMusicVolume(float volume);
    void setSfxVolume(float volume);
    float musicVolume() const;
    float sfxVolume() const;

private:
    SDL_AudioStream* createBoundStream();
    std::vector<Uint8> convertToDeviceFormat(const std::string& path, SDL_AudioSpec& outSpec);
    void cleanupOneShots();

    SDL_AudioDeviceID m_deviceId;
    SDL_AudioSpec m_deviceSpec{};

    std::unordered_map<std::string, std::vector<Uint8>> m_sounds;
    std::unordered_map<std::string, SDL_AudioStream*> m_soundStreams;
    std::vector<SDL_AudioStream*> m_oneShotStreams;

    std::unordered_map<std::string, std::vector<Uint8>> m_musicTracks;
    SDL_AudioStream* m_musicStream;
    std::string m_activeMusic;
    bool m_musicLoop;

    float m_musicVolume;
    float m_sfxVolume;
    int m_updateCounter;
};
