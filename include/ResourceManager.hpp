#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <unordered_map>
#include <string>
#include <memory>

// Менеджер ресурсов: загружает текстуры, звуковые буферы и шрифты.
// Все методы загрузки безопасны: если файл отсутствует, возвращается
// nullptr (для текстур/буферов) или false (для шрифтов), и игра
// продолжает работать с геометрическими фигурами / без звука.
class ResourceManager {
public:
    // Пытается загрузить текстуру по ключу. Возвращает указатель или nullptr.
    const sf::Texture* loadTexture(const std::string& id, const std::string& path);
    const sf::Texture* getTexture(const std::string& id) const;

    // Загружает звуковой буфер. Если файла нет — звук просто не будет играть.
    const sf::SoundBuffer* loadSound(const std::string& id, const std::string& path);
    const sf::SoundBuffer* getSound(const std::string& id) const;

    // Загружает шрифт. Возвращает true при успехе.
    bool loadFont(const std::string& id, const std::string& path);
    const sf::Font* getFont(const std::string& id) const;

private:
    std::unordered_map<std::string, std::unique_ptr<sf::Texture>> m_textures;
    std::unordered_map<std::string, std::unique_ptr<sf::SoundBuffer>> m_sounds;
    std::unordered_map<std::string, std::unique_ptr<sf::Font>> m_fonts;
};
