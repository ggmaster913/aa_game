#pragma once
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>
#include <string>

class ResourceManager;

// Менеджер воспроизведения звуков. Держит пул sf::Sound, чтобы
// несколько эффектов могли проигрываться одновременно.
// В SFML 3 sf::Sound требует ссылку на буфер в конструкторе,
// поэтому пул создаётся лениво по необходимости.
class AudioManager {
public:
    explicit AudioManager(ResourceManager& resources);

    // Проиграть звук по id (id буфера в ResourceManager).
    // Если буфер отсутствует — ничего не происходит, без краша.
    void play(const std::string& id);

    void setVolume(float volume); // 0..100

private:
    ResourceManager& m_resources;
    std::vector<std::unique_ptr<sf::Sound>> m_pool;
    float m_volume = 60.f;

    static constexpr std::size_t kMaxSounds = 32;
};
