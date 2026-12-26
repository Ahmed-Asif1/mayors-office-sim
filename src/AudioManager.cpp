// Plays looping background music (with smooth fade-out/fade-in) and sound effects for Game.
#include "AudioManager.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>

using namespace std;

AudioManager::AudioManager() {
    activeSounds_.reserve(8);
}

// Finds an audio file by exact path or by looking inside assets/audio/ for .ogg or .wav.
string AudioManager::resolveAudioPath(const string& fileOrKey) const {
    // Strip folder and extension so callers can pass either "phone_ring" or "menu_theme.ogg".
    string stem = fileOrKey;
    const size_t slashPos = stem.find_last_of("/\\");
    if (slashPos != string::npos) {
        stem = stem.substr(slashPos + 1);
    }
    const size_t dotPos = stem.find_last_of('.');
    if (dotPos != string::npos) {
        stem = stem.substr(0, dotPos);
    }

    const vector<string> candidates = {
        fileOrKey,
        "assets/audio/" + fileOrKey,
        "assets/audio/" + stem + ".ogg",
        "assets/audio/" + stem + ".wav"
    };

    for (const string& path : candidates) {
        error_code ec;
        if (filesystem::exists(path, ec) && filesystem::is_regular_file(path, ec)) {
            return path;
        }
    }
    return "";
}

// Keeps naturally loud sound effects comfortable without needing to re-edit every WAV file.
// Tweak any multiplier here (0.0 = silent, 1.0 = full Constants::SFX_VOLUME).
static float defaultSfxScale(const string& key) {
    if (key == "siren")           return 0.55f;
    if (key == "gavel")           return 0.68f;
    if (key == "phone_ring")      return 0.72f;
    if (key == "stamp_thud")      return 0.76f;
    if (key == "cheering")        return 0.80f;
    if (key == "clock_tick")      return 0.55f;
    if (key == "typewriter_tick") return 0.22f;
    return 1.0f;
}

// Applies the current volume to the music stream (0 if muted).
void AudioManager::applyMusicVolume() {
    music_.setVolume(muted_ ? 0.0f : currentVolume_);
}

// Updates master background music volume (0..100) right away.
void AudioManager::setMusicVolume(float volume) {
    musicVolume_ = clamp(volume, 0.0f, 100.0f);
    if (fadeState_ == FadeState::STEADY) {
        currentVolume_ = musicVolume_;
    }
    applyMusicVolume();
}

// Updates master sound-effect volume (0..100) for future sound effects.
void AudioManager::setSfxVolume(float volume) {
    sfxVolume_ = clamp(volume, 0.0f, 100.0f);
}

// Mutes or unmutes both music and sound effects (gives a subtle clock tick on unmute).
void AudioManager::setMuted(bool muted) {
    const bool wasMuted = muted_;
    muted_ = muted;
    applyMusicVolume();
    if (muted_) {
        stopAllSfx();
    } else if (wasMuted) {
        playSfx("clock_tick", 0.75f);
    }
}

// Opens and starts a looping music file right away at the given volume.
bool AudioManager::startTrackImmediate(const string& key, const string& path, float initialVolume) {
    music_.stop();
    if (!music_.openFromFile(path)) {
        cerr << "[AudioManager] Failed to open music file: " << path << "\n";
        return false;
    }

    currentMusicKey_  = key;
    currentMusicPath_ = path;
    currentVolume_    = initialVolume;
    music_.setLooping(true);
    applyMusicVolume();
    music_.play();
    return true;
}

// Starts a looping track, or queues a fade-out into it if another track is playing.
void AudioManager::playMusic(const string& file, float fadeOutDuration) {
    const string resolved = resolveAudioPath(file);
    if (resolved.empty()) {
        cerr << "[AudioManager] Music track not found for '" << file << "' (skipping playback).\n";
        return;
    }

    fadeOutDuration_ = max(0.05f, fadeOutDuration);

    // Already playing this track, so cancel any fade-out in progress.
    if (resolved == currentMusicPath_ && music_.getStatus() == sf::Music::Status::Playing) {
        currentMusicKey_ = file;
        pendingMusicPath_.clear();
        pendingMusicKey_.clear();
        if (fadeState_ == FadeState::FADING_OUT) {
            fadeState_ = FadeState::FADING_IN;
        }
        return;
    }

    if (music_.getStatus() != sf::Music::Status::Playing) {
        if (startTrackImmediate(file, resolved, musicVolume_ * 0.45f)) {
            fadeState_ = FadeState::FADING_IN;
        }
        return;
    }

    pendingMusicKey_  = file;
    pendingMusicPath_ = resolved;
    fadeState_        = FadeState::FADING_OUT;
}

// Handles track transitions in three steps: fade the old track down to 0,
// swap to the queued track, then fade the new track up to normal volume.
void AudioManager::update(float dt) {
    if (music_.getStatus() != sf::Music::Status::Playing) {
        return;
    }

    constexpr float FADE_IN_DURATION = 0.80f;

    if (fadeState_ == FadeState::FADING_OUT) {
        currentVolume_ = max(0.0f, currentVolume_ - (musicVolume_ / fadeOutDuration_) * dt);
        applyMusicVolume();

        if (currentVolume_ <= 0.01f) {
            if (!pendingMusicPath_.empty()) {
                const string nextKey  = pendingMusicKey_;
                const string nextPath = pendingMusicPath_;
                pendingMusicKey_.clear();
                pendingMusicPath_.clear();
                fadeState_ = startTrackImmediate(nextKey, nextPath, 0.0f)
                    ? FadeState::FADING_IN
                    : FadeState::STEADY;
            } else {
                music_.stop();
                fadeState_ = FadeState::STEADY;
            }
        }
    } else if (fadeState_ == FadeState::FADING_IN) {
        currentVolume_ = min(musicVolume_, currentVolume_ + (musicVolume_ / FADE_IN_DURATION) * dt);
        applyMusicVolume();

        if (currentVolume_ >= musicVolume_ - 0.01f) {
            currentVolume_ = musicVolume_;
            applyMusicVolume();
            fadeState_ = FadeState::STEADY;
        }
    }
}

// Plays a cached sound effect (.wav or .ogg), reusing up to 8 channels so sounds can overlap.
void AudioManager::playSfx(const string& key, float volumeScale) {
    if (muted_) {
        return;
    }
    auto it = buffers_.find(key);
    if (it == buffers_.end()) {
        const string resolved = resolveAudioPath(key);
        if (resolved.empty()) {
            cerr << "[AudioManager] SFX not found for key '" << key << "' (skipping).\n";
            return;
        }
        sf::SoundBuffer buf;
        if (!buf.loadFromFile(resolved)) {
            cerr << "[AudioManager] Failed to load SFX file: " << resolved << "\n";
            return;
        }
        it = buffers_.emplace(key, move(buf)).first;
    }

    const float finalVol = clamp(sfxVolume_ * defaultSfxScale(key) * volumeScale, 0.0f, 100.0f);

    for (const auto& snd : activeSounds_) {
        if (snd->getStatus() != sf::Sound::Status::Playing) {
            snd->setBuffer(it->second);
            snd->setVolume(finalVol);
            snd->play();
            return;
        }
    }

    if (activeSounds_.size() < 8) {
        auto snd = make_unique<sf::Sound>(it->second);
        snd->setVolume(finalVol);
        snd->play();
        activeSounds_.push_back(move(snd));
        return;
    }

    // All 8 channels are busy, so cut the oldest one and reuse it.
    activeSounds_[0]->stop();
    activeSounds_[0]->setBuffer(it->second);
    activeSounds_[0]->setVolume(finalVol);
    activeSounds_[0]->play();
}

// Stops any currently playing sound effects (e.g. phone ring when answered).
void AudioManager::stopAllSfx() {
    for (const auto& snd : activeSounds_) {
        if (snd->getStatus() == sf::Sound::Status::Playing) {
            snd->stop();
        }
    }
}
