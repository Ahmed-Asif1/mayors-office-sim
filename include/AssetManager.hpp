#ifndef ASSET_MANAGER_HPP
#define ASSET_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>
#include <unordered_set>

// Caches textures and editorial fonts once in memory, with procedural fallbacks.
// std::unordered_map keeps texture addresses stable across insertions; setSmooth(false)
// keeps pixel art crisp.
class AssetManager {
public:
    AssetManager() = default;

    const sf::Texture& getTexture(const std::string& key);
    bool hasTextureFile(const std::string& key) const;

    const sf::Font& getSerifFont();       // Body & dialogue serif font
    const sf::Font& getSerifBoldFont();   // Headlines, buttons & headers
    const sf::Font& getSerifItalicFont(); // Editorial quotes, subtitles & captions

    bool hasAnyFallback() const { return !fallbackKeys_.empty() || fontUsedFallback_; }

private:
    sf::Texture createFallbackTexture(const std::string& key) const;
    void ensureFontsLoaded();

    std::unordered_map<std::string, sf::Texture> textures_;
    std::unordered_set<std::string> fallbackKeys_;

    sf::Font serifFont_;
    sf::Font serifBoldFont_;
    sf::Font serifItalicFont_;

    bool fontAttempted_ = false;
    bool fontUsedFallback_ = false;
};

#endif // ASSET_MANAGER_HPP
