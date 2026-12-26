#ifndef AUDIO_MANAGER_HPP
#define AUDIO_MANAGER_HPP

#include "Constants.hpp"
#include <SFML/Audio.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

// Handles looping background music with fade transitions and cached sound effects
// across up to 8 sound channels.
class AudioManager {
public:
    AudioManager();

    void playMusic(const std::string& file, float fadeOutDuration = 0.55f);
    void update(float dt);
    void playSfx(const std::string& key, float volumeScale = 1.0f);
    void stopAllSfx();

    void setMusicVolume(float volume);
    void setSfxVolume(float volume);
    void setMuted(bool muted);
    void toggleMute() { setMuted(!muted_); }
    bool isMuted() const { return muted_; }

    const std::string& currentMusic() const { return currentMusicKey_; }

private:
    enum class FadeState {
        STEADY,
        FADING_IN,
        FADING_OUT
    };

    std::string resolveAudioPath(const std::string& fileOrKey) const;
    bool startTrackImmediate(const std::string& key, const std::string& path, float initialVolume);
    void applyMusicVolume();

    sf::Music music_;
    std::string currentMusicKey_;
    std::string currentMusicPath_;
    std::string pendingMusicKey_;
    std::string pendingMusicPath_;

    FadeState fadeState_ = FadeState::STEADY;
    float fadeOutDuration_ = 0.55f;
    float musicVolume_   = Constants::MUSIC_VOLUME;
    float currentVolume_ = 0.0f;
    float sfxVolume_     = Constants::SFX_VOLUME;
    bool muted_          = false;

    std::unordered_map<std::string, sf::SoundBuffer> buffers_;
    std::vector<std::unique_ptr<sf::Sound>> activeSounds_;
};

#endif // AUDIO_MANAGER_HPP
