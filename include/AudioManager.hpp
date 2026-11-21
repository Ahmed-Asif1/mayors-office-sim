#ifndef AUDIO_MANAGER_HPP
#define AUDIO_MANAGER_HPP

#include <SFML/Audio.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

// Streams looping background music (sf::Music) with fade transitions
// and plays preloaded sound effects (sf::SoundBuffer) across up to 8 channels.
class AudioManager {
public:
    AudioManager();

    void playMusic(const std::string& file); // Smoothly cross-fades to a new track
    void update(float dt);                   // Advances fade-out / fade-in volume envelope
    void playSfx(const std::string& key);    // Plays cached sound effect from assets/audio/
    void stopAllSfx();                       // Silences active SFX (e.g., phone ring on pickup)

    void setMuted(bool muted);               // Mutes or unmutes both BGM and SFX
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
    float musicVolume_   = 55.0f;
    float currentVolume_ = 0.0f;
    float sfxVolume_     = 84.0f;
    bool muted_          = false;

    std::unordered_map<std::string, sf::SoundBuffer> buffers_;
    std::vector<std::unique_ptr<sf::Sound>> activeSounds_;
};

#endif // AUDIO_MANAGER_HPP
