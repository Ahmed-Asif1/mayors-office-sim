#include "AssetManager.hpp"
#include "Constants.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <vector>

using namespace std;

namespace {
    // Converts a simple key like "treasurer" into "assets/textures/treasurer.png",
    // while leaving explicit paths intact.
    string resolveTexturePath(const string& key) {
        if (key.find('/') != string::npos || key.find('\\') != string::npos) {
            return key;
        }
        return "assets/textures/" + key + ".png";
    }
} // namespace

// Builds a simple procedural placeholder texture if a PNG file is missing on disk,
// so the game still renders cleanly without crashing.
sf::Texture AssetManager::createFallbackTexture(const string& key) const {
    unsigned int width = 256;
    unsigned int height = 256;
    sf::Color fillColor(52, 78, 112);
    sf::Color borderColor(180, 155, 95);

    if (key == "office_bg") {
        width = Constants::WINDOW_WIDTH;
        height = Constants::WINDOW_HEIGHT;
        fillColor = sf::Color(36, 42, 54);
    } else if (key == "phone_idle") {
        width = 200;
        height = 170;
        fillColor = sf::Color(60, 50, 35);
        borderColor = sf::Color(220, 175, 70);
    } else if (key == "newspaper_idle") {
        width = 220;
        height = 150;
        fillColor = sf::Color(235, 224, 195);
        borderColor = sf::Color(70, 60, 48);
    }

    sf::Image img({width, height}, fillColor);

    const unsigned int border = 4;
    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            if (x < border || x >= width - border || y < border || y >= height - border) {
                img.setPixel({x, y}, borderColor);
            } else if (key == "office_bg" && y >= 470) {
                img.setPixel({x, y}, (y < 482) ? sf::Color(125, 78, 42) : sf::Color(82, 48, 25));
            }
        }
    }

    // Draw a crisp silhouette when a 256x256 character portrait PNG is missing.
    if (width == 256 && height == 256) {
        auto paintRect = [&](int x0, int y0, int x1, int y1, sf::Color col) {
            for (int py = max(4, y0); py < min(252, y1); ++py) {
                for (int px = max(4, x0); px < min(252, x1); ++px) {
                    img.setPixel({static_cast<unsigned int>(px), static_cast<unsigned int>(py)}, col);
                }
            }
        };

        const sf::Color silDark(24, 34, 52);
        const sf::Color silMid(34, 48, 72);
        const sf::Color accentLight(225, 218, 198);
        const sf::Color accentGold(198, 164, 88);

        paintRect(44, 172, 212, 252, silDark);  // Shoulders
        paintRect(60, 158, 196, 252, silDark);
        paintRect(108, 138, 148, 174, silMid);  // Neck
        paintRect(88, 56, 168, 142, silMid);    // Head
        paintRect(96, 48, 160, 148, silMid);
        paintRect(114, 168, 142, 236, accentLight);
        paintRect(124, 174, 132, 244, accentGold);
    }

    sf::Texture tex;
    [[maybe_unused]] bool loadedImg = tex.loadFromImage(img);
    tex.setSmooth(false);
    return tex;
}

// Returns true if a real PNG file exists (either already loaded or present on disk).
bool AssetManager::hasTextureFile(const string& key) const {
    if (textures_.contains(key) && !fallbackKeys_.contains(key)) {
        return true;
    }
    namespace fs = filesystem;
    error_code ec;
    const string path = resolveTexturePath(key);
    return fs::exists(path, ec) && fs::is_regular_file(path, ec);
}

// Loads a texture from disk once and caches it in unordered_map.
// unordered_map keeps existing texture addresses stable across future inserts,
// and setSmooth(false) keeps pixel-art sprites sharp when scaled.
const sf::Texture& AssetManager::getTexture(const string& key) {
    auto it = textures_.find(key);
    if (it != textures_.end()) {
        return it->second;
    }

    sf::Texture tex;
    const string path = resolveTexturePath(key);
    if (!tex.loadFromFile(path)) {
        cerr << "[AssetManager] Missing texture for key '" << key
             << "'. Using procedural fallback texture.\n";
        fallbackKeys_.insert(key);
        tex = createFallbackTexture(key);
    }

    tex.setSmooth(false);
    auto [insertedIt, _] = textures_.emplace(key, move(tex));
    return insertedIt->second;
}

// Loads the three Georgia editorial fonts (Regular, Bold, Italic) once,
// falling back to standard OS fonts if bundled TTF files are missing.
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
