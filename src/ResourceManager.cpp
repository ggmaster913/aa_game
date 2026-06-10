#include "ResourceManager.hpp"
#include <iostream>

const sf::Texture* ResourceManager::loadTexture(const std::string& id, const std::string& path) {
    auto tex = std::make_unique<sf::Texture>();
    // В SFML 3 loadFromFile заменён на конструктор/метод loadFromFile,
    // который возвращает bool. Если файла нет — не добавляем в карту.
    if (!tex->loadFromFile(path)) {
        std::cerr << "[ResourceManager] Texture not found: " << path
                  << " (using shapes instead)\n";
        return nullptr;
    }
    const sf::Texture* ptr = tex.get();
    m_textures[id] = std::move(tex);
    return ptr;
}

const sf::Texture* ResourceManager::getTexture(const std::string& id) const {
    auto it = m_textures.find(id);
    return it != m_textures.end() ? it->second.get() : nullptr;
}

const sf::SoundBuffer* ResourceManager::loadSound(const std::string& id, const std::string& path) {
    auto buf = std::make_unique<sf::SoundBuffer>();
    if (!buf->loadFromFile(path)) {
        std::cerr << "[ResourceManager] Sound not found: " << path
                  << " (silent fallback)\n";
        return nullptr;
    }
    const sf::SoundBuffer* ptr = buf.get();
    m_sounds[id] = std::move(buf);
    return ptr;
}

const sf::SoundBuffer* ResourceManager::getSound(const std::string& id) const {
    auto it = m_sounds.find(id);
    return it != m_sounds.end() ? it->second.get() : nullptr;
}

bool ResourceManager::loadFont(const std::string& id, const std::string& path) {
    auto font = std::make_unique<sf::Font>();
    // В SFML 3 sf::Font::openFromFile заменяет loadFromFile.
    if (!font->openFromFile(path)) {
        std::cerr << "[ResourceManager] Font not found: " << path << "\n";
        return false;
    }
    m_fonts[id] = std::move(font);
    return true;
}

const sf::Font* ResourceManager::getFont(const std::string& id) const {
    auto it = m_fonts.find(id);
    return it != m_fonts.end() ? it->second.get() : nullptr;
}
