// Loads and caches PNG textures and TTF fonts for the UI (used by Game and UIWidgets).
#include "AssetManager.hpp"
#include "Constants.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <vector>

using namespace std;

// Turns a short key like "treasurer" into "assets/textures/treasurer.png".
static string resolveTexturePath(const string& key) {
    if (key.find('/') != string::npos || key.find('\\') != string::npos) {
        return key;
    }
    return "assets/textures/" + key + ".png";
}

// Builds a plain solid-color box when a PNG is missing so the game can still run.
sf::Texture AssetManager::createFallbackTexture() const {
    sf::Image img({128, 128}, sf::Color(52, 78, 112));
    sf::Texture tex;
    if (!tex.loadFromImage(img)) {
        cerr << "[AssetManager] Could not build fallback texture.\n";
    }
    tex.setSmooth(false);
    return tex;
}

// Returns true if a real PNG exists on disk or was loaded (not a fallback box).
bool AssetManager::hasTextureFile(const string& key) const {
    if (textures_.contains(key) && !fallbackKeys_.contains(key)) {
        return true;
    }
    error_code ec;
    const string path = resolveTexturePath(key);
    return filesystem::exists(path, ec) && filesystem::is_regular_file(path, ec);
}

// Loads a texture once and caches it. setSmooth(false) keeps pixel art sharp when scaled.
const sf::Texture& AssetManager::getTexture(const string& key) {
    auto it = textures_.find(key);
    if (it != textures_.end()) {
        return it->second;
    }

    sf::Texture tex;
    const string path = resolveTexturePath(key);
    if (!tex.loadFromFile(path)) {
        cerr << "[AssetManager] Missing texture for key '" << key
             << "'. Using fallback placeholder texture.\n";
        fallbackKeys_.insert(key);
        tex = createFallbackTexture();
    }

    tex.setSmooth(false);
    return textures_.emplace(key, move(tex)).first->second;
}

// Loads the bundled newspaper serif fonts (regular, bold, italic), falling back to
// Georgia or another system font if the bundled files are missing.
void AssetManager::ensureFontsLoaded() {
    if (fontAttempted_) {
        return;
    }
    fontAttempted_ = true;

    if (!serifFont_.openFromFile(Constants::SERIF_FONT_PATH)) {
        cerr << "[AssetManager] Primary font '" << Constants::SERIF_FONT_PATH
             << "' not found. Trying system fallback fonts...\n";
        fontUsedFallback_ = true;

        const vector<string> systemFonts = {
            "C:/Windows/Fonts/georgia.ttf",
            "C:/Windows/Fonts/times.ttf",
            "C:/Windows/Fonts/arial.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf"
        };
        for (const string& sysPath : systemFonts) {
            if (serifFont_.openFromFile(sysPath)) {
                break;
            }
        }
    }

    // If bold or italic is missing, fall back to Georgia or reuse the regular font.
    if (!serifBoldFont_.openFromFile(Constants::SERIF_BOLD_FONT_PATH)) {
        if (!serifBoldFont_.openFromFile("C:/Windows/Fonts/georgiab.ttf")) {
            serifBoldFont_ = serifFont_;
        }
    }

    if (!serifItalicFont_.openFromFile(Constants::SERIF_ITALIC_FONT_PATH)) {
        if (!serifItalicFont_.openFromFile("C:/Windows/Fonts/georgiai.ttf")) {
            serifItalicFont_ = serifFont_;
        }
    }

    // Load crisp sans-serif UI fonts (Segoe UI on Windows, with Arial/DejaVu/serif fallbacks).
    if (!uiFont_.openFromFile(Constants::UI_FONT_PATH)) {
        const vector<string> uiFallbacks = {
            "C:/Windows/Fonts/arial.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
        };
        bool loaded = false;
        for (const string& sysPath : uiFallbacks) {
            if (uiFont_.openFromFile(sysPath)) {
                loaded = true;
                break;
            }
        }
        if (!loaded) {
            uiFont_ = serifFont_;
        }
    }

    if (!uiBoldFont_.openFromFile(Constants::UI_BOLD_FONT_PATH)) {
        const vector<string> uiBoldFallbacks = {
            "C:/Windows/Fonts/arialbd.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
        };
        bool loaded = false;
        for (const string& sysPath : uiBoldFallbacks) {
            if (uiBoldFont_.openFromFile(sysPath)) {
                loaded = true;
                break;
            }
        }
        if (!loaded) {
            uiBoldFont_ = uiFont_;
        }
    }
}

const sf::Font& AssetManager::getUiFont() {
    ensureFontsLoaded();
    return uiFont_;
}

const sf::Font& AssetManager::getUiBoldFont() {
    ensureFontsLoaded();
    return uiBoldFont_;
}

const sf::Font& AssetManager::getSerifFont() {
    ensureFontsLoaded();
    return serifFont_;
}

const sf::Font& AssetManager::getSerifBoldFont() {
    ensureFontsLoaded();
    return serifBoldFont_;
}

const sf::Font& AssetManager::getSerifItalicFont() {
    ensureFontsLoaded();
    return serifItalicFont_;
}
