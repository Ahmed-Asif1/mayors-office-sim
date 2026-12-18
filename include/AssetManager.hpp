#ifndef ASSET_MANAGER_HPP
#define ASSET_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>
#include <unordered_set>

// Loads and caches textures and fonts in memory, with simple fallbacks if files are missing.
// Uses unordered_map so texture pointers stay valid even when new textures are added later.
class AssetManager {
public:
    AssetManager() = default;

    const sf::Texture& getTexture(const std::string& key);
    bool hasTextureFile(const std::string& key) const;

    const sf::Font& getUiFont();
    const sf::Font& getUiBoldFont();

    const sf::Font& getSerifFont();
    const sf::Font& getSerifBoldFont();
    const sf::Font& getSerifItalicFont();

    bool hasAnyFallback() const { return !fallbackKeys_.empty() || fontUsedFallback_; }

private:
    sf::Texture createFallbackTexture(const std::string& key) const;
    void ensureFontsLoaded();

    std::unordered_map<std::string, sf::Texture> textures_;
    std::unordered_set<std::string> fallbackKeys_;

    sf::Font uiFont_;
    sf::Font uiBoldFont_;
    sf::Font serifFont_;
    sf::Font serifBoldFont_;
    sf::Font serifItalicFont_;

    bool fontAttempted_ = false;
    bool fontUsedFallback_ = false;
};

#endif // ASSET_MANAGER_HPP
