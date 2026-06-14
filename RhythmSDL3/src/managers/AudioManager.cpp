#include "AudioManager.h"

#include <algorithm>
#include <iostream>

namespace {
    float clamp01(float v) {
        return (v < 0.0f) ? 0.0f : (v > 1.0f ? 1.0f : v);
    }
}

AudioManager::AudioManager()
    : m_deviceId(0),
      m_musicStream(nullptr),
      m_musicLoop(true),
      m_musicVolume(0.7f),
      m_sfxVolume(0.7f),
      m_updateCounter(0) {
}

AudioManager::~AudioManager() {
    shutdown();
}

bool AudioManager::init() {
    SDL_AudioSpec want{};
    want.freq = 44100;
    want.format = SDL_AUDIO_S16LE;
    want.channels = 2;

    m_deviceId = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &want);
    if (m_deviceId == 0) {
        SDL_Log("Failed to open audio device: %s", SDL_GetError());
        return false;
    }

    SDL_GetAudioDeviceFormat(m_deviceId, &m_deviceSpec, nullptr);
    SDL_ResumeAudioDevice(m_deviceId);
    return true;
}

void AudioManager::shutdown() {
    m_sounds.clear();
    m_musicTracks.clear();

    for (auto& kv : m_soundStreams) {
        if (kv.second) {
            SDL_DestroyAudioStream(kv.second);
        }
    }
    m_soundStreams.clear();

    for (auto* stream : m_oneShotStreams) {
        if (stream) {
            SDL_DestroyAudioStream(stream);
        }
    }
    m_oneShotStreams.clear();

    if (m_musicStream) {
        SDL_DestroyAudioStream(m_musicStream);
        m_musicStream = nullptr;
    }

    if (m_deviceId != 0) {
        SDL_CloseAudioDevice(m_deviceId);
        m_deviceId = 0;
    }
}

void AudioManager::update() {
    m_updateCounter++;
    if (m_updateCounter % 10 == 0) {
        cleanupOneShots();
    }

    if (m_musicStream && !m_activeMusic.empty()) {
        auto it = m_musicTracks.find(m_activeMusic);
        if (it != m_musicTracks.end()) {
            const auto& data = it->second;
            if (!data.empty()) {
                int avail = SDL_GetAudioStreamAvailable(m_musicStream);
                if (avail < static_cast<int>(data.size() / 4)) {
                    SDL_PutAudioStreamData(m_musicStream, data.data(), static_cast<int>(data.size()));
                }
            }
        }
    }
}

bool AudioManager::loadSound(const std::string& id, const std::string& path) {
    if (m_deviceId == 0) {
        SDL_Log("Audio device not initialized; skipping sound %s", path.c_str());
        return false;
    }
    SDL_AudioSpec sourceSpec{};
    auto converted = convertToDeviceFormat(path, sourceSpec);
    if (converted.empty()) {
        SDL_Log("Failed to load sound %s", path.c_str());
        return false;
    }

    m_sounds[id] = std::move(converted);
    if (!m_soundStreams.count(id)) {
        m_soundStreams[id] = createBoundStream();
    }
    return true;
}

bool AudioManager::loadMusic(const std::string& id, const std::string& path) {
    if (m_deviceId == 0) {
        SDL_Log("Audio device not initialized; skipping music %s", path.c_str());
        return false;
    }
    SDL_AudioSpec sourceSpec{};
    auto converted = convertToDeviceFormat(path, sourceSpec);
    if (converted.empty()) {
        SDL_Log("Failed to load music %s", path.c_str());
        return false;
    }
    m_musicTracks[id] = std::move(converted);
    return true;
}

void AudioManager::playSound(const std::string& id) {
    auto it = m_sounds.find(id);
    if (it == m_sounds.end() || it->second.empty()) {
        return;
    }

    SDL_AudioStream* stream = createBoundStream();
    if (!stream) {
        return;
    }

    SDL_SetAudioStreamGain(stream, m_sfxVolume);
    if (SDL_PutAudioStreamData(stream, it->second.data(), static_cast<int>(it->second.size())) < 0) {
        SDL_DestroyAudioStream(stream);
        return;
    }

    m_oneShotStreams.push_back(stream);
}

void AudioManager::stopSound(const std::string& id) {
    auto it = m_soundStreams.find(id);
    if (it != m_soundStreams.end() && it->second) {
        SDL_DestroyAudioStream(it->second);
        it->second = createBoundStream();
    }
}

void AudioManager::playMusic(const std::string& id, bool loop) {
    auto it = m_musicTracks.find(id);
    if (it == m_musicTracks.end() || it->second.empty()) {
        return;
    }

    m_musicLoop = loop;
    m_activeMusic = id;

    if (!m_musicStream) {
        m_musicStream = createBoundStream();
    } else {
        SDL_ClearAudioStream(m_musicStream);
    }

    if (!m_musicStream) {
        return;
    }

    SDL_SetAudioStreamGain(m_musicStream, m_musicVolume);
    SDL_PutAudioStreamData(m_musicStream, it->second.data(), static_cast<int>(it->second.size()));
}

void AudioManager::stopMusic() {
    if (m_musicStream) {
        SDL_DestroyAudioStream(m_musicStream);
        m_musicStream = nullptr;
    }
    m_activeMusic.clear();
}

void AudioManager::pauseMusic() {
    if (m_deviceId != 0) {
        SDL_PauseAudioDevice(m_deviceId);
    }
}

void AudioManager::resumeMusic() {
    if (m_deviceId != 0) {
        SDL_ResumeAudioDevice(m_deviceId);
    }
}

void AudioManager::setMusicVolume(float volume) {
    m_musicVolume = clamp01(volume);
    if (m_musicStream) {
        SDL_SetAudioStreamGain(m_musicStream, m_musicVolume);
    }
}

void AudioManager::setSfxVolume(float volume) {
    m_sfxVolume = clamp01(volume);
    for (auto& kv : m_soundStreams) {
        if (kv.second) {
            SDL_SetAudioStreamGain(kv.second, m_sfxVolume);
        }
    }
}

float AudioManager::musicVolume() const {
    return m_musicVolume;
}

float AudioManager::sfxVolume() const {
    return m_sfxVolume;
}

SDL_AudioStream* AudioManager::createBoundStream() {
    if (m_deviceId == 0) {
        return nullptr;
    }

    SDL_AudioStream* stream = SDL_CreateAudioStream(&m_deviceSpec, &m_deviceSpec);
    if (!stream) {
        return nullptr;
    }

    if (SDL_BindAudioStream(m_deviceId, stream) < 0) {
        SDL_DestroyAudioStream(stream);
        return nullptr;
    }

    return stream;
}

std::vector<Uint8> AudioManager::convertToDeviceFormat(const std::string& path, SDL_AudioSpec& outSpec) {
    Uint8* buffer = nullptr;
    Uint32 length = 0;

    if (!SDL_LoadWAV(path.c_str(), &outSpec, &buffer, &length)) {
        std::cerr << "Failed to load WAV " << path << ": " << SDL_GetError() << "\n";
        return {};
    }

    SDL_AudioStream* convertStream = SDL_CreateAudioStream(&outSpec, &m_deviceSpec);
    if (!convertStream || SDL_PutAudioStreamData(convertStream, buffer, length) < 0) {
        std::cerr << "Audio conversion error: " << SDL_GetError() << "\n";
        SDL_free(buffer);
        if (convertStream) {
            SDL_DestroyAudioStream(convertStream);
        }
        return {};
    }

    SDL_FlushAudioStream(convertStream);

    std::vector<Uint8> converted;
    int avail = SDL_GetAudioStreamAvailable(convertStream);
    if (avail > 0) {
        converted.resize(avail);
        SDL_GetAudioStreamData(convertStream, converted.data(), avail);
    }

    SDL_DestroyAudioStream(convertStream);
    SDL_free(buffer);

    return converted;
}

void AudioManager::cleanupOneShots() {
    m_oneShotStreams.erase(
        std::remove_if(m_oneShotStreams.begin(), m_oneShotStreams.end(), [](SDL_AudioStream* stream) {
            if (!stream) {
                return true;
            }
            const int avail = SDL_GetAudioStreamAvailable(stream);
            if (avail <= 0) {
                SDL_DestroyAudioStream(stream);
                return true;
            }
            return false;
        }),
        m_oneShotStreams.end()
    );
}
