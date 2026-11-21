#include "AudioManager.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>

using namespace std;

AudioManager::AudioManager() {
    activeSounds_.reserve(8);
}

// Looks up an audio file by exact path, inside assets/audio/, or by adding .ogg / .wav.
string AudioManager::resolveAudioPath(const string& fileOrKey) const {
    namespace fs = filesystem;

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
        if (fs::exists(path, ec) && fs::is_regular_file(path, ec)) {
            return path;
        }
    }
    return "";
}

void AudioManager::applyMusicVolume() {
    music_.setVolume(muted_ ? 0.0f : currentVolume_);
}

void AudioManager::setMuted(bool muted) {
    muted_ = muted;
    applyMusicVolume();
    if (muted_) {
        stopAllSfx();
    }
}

// Opens and starts a looping background track right away at the given starting volume.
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

// Requests a new looping background track. If another track is already playing,
// schedules a smooth fade-out followed by a fade-in inside update().
void AudioManager::playMusic(const string& file) {
    const string resolved = resolveAudioPath(file);
    if (resolved.empty()) {
        cerr << "[AudioManager] Music track not found for '" << file << "' (skipping playback).\n";
        return;
    }

    // Already playing this track: cancel any pending fade-out.
    if (resolved == currentMusicPath_ && music_.getStatus() == sf::Music::Status::Playing) {
        currentMusicKey_ = file;
        pendingMusicPath_.clear();
        pendingMusicKey_.clear();
        if (fadeState_ == FadeState::FADING_OUT) {
            fadeState_ = FadeState::FADING_IN;
        }
        return;
    }

    // No track playing yet: start right away and fade in smoothly.
    if (music_.getStatus() != sf::Music::Status::Playing) {
        if (startTrackImmediate(file, resolved, musicVolume_ * 0.45f)) {
            fadeState_ = FadeState::FADING_IN;
        }
        return;
    }

    // Cross-fade: fade out current track, then swap to the pending track in update().
    pendingMusicKey_  = file;
    pendingMusicPath_ = resolved;
    fadeState_        = FadeState::FADING_OUT;
}

// Advances the 3-state volume fade envelope (FADING_OUT -> swap track -> FADING_IN -> STEADY).
void AudioManager::update(float dt) {
    if (music_.getStatus() != sf::Music::Status::Playing) {
        return;
    }

    constexpr float kFadeOutDuration = 0.55f;
    constexpr float kFadeInDuration  = 0.80f;

    if (fadeState_ == FadeState::FADING_OUT) {
        currentVolume_ = max(0.0f, currentVolume_ - (musicVolume_ / kFadeOutDuration) * dt);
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
        currentVolume_ = min(musicVolume_, currentVolume_ + (musicVolume_ / kFadeInDuration) * dt);
        applyMusicVolume();

        if (currentVolume_ >= musicVolume_ - 0.01f) {
            currentVolume_ = musicVolume_;
            applyMusicVolume();
            fadeState_ = FadeState::STEADY;
        }
    }
}

// Plays a short sound effect (WAV), loading and caching its SoundBuffer on first use
// and reusing up to 8 sf::Sound channels so overlapping effects don't cut each other off.
void AudioManager::playSfx(const string& key) {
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
        auto [insertedIt, _] = buffers_.emplace(key, move(buf));
        it = insertedIt;
    }

    // Reuse an idle channel if one is free.
    for (const auto& snd : activeSounds_) {
        if (snd && snd->getStatus() != sf::Sound::Status::Playing) {
            snd->setBuffer(it->second);
            snd->setVolume(sfxVolume_);
            snd->play();
            return;
        }
    }

    // Otherwise allocate a new channel up to 8, or recycle channel 0 if all 8 are busy.
    if (activeSounds_.size() < 8) {
        auto snd = make_unique<sf::Sound>(it->second);
        snd->setVolume(sfxVolume_);
        snd->play();
        activeSounds_.push_back(move(snd));
        return;
    }

    activeSounds_[0]->stop();
    activeSounds_[0]->setBuffer(it->second);
    activeSounds_[0]->setVolume(sfxVolume_);
    activeSounds_[0]->play();
}

void AudioManager::stopAllSfx() {
    for (const auto& snd : activeSounds_) {
        if (snd && snd->getStatus() == sf::Sound::Status::Playing) {
            snd->stop();
        }
    }
}
