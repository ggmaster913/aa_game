#include "AudioManager.hpp"
#include "ResourceManager.hpp"

AudioManager::AudioManager(ResourceManager& resources)
    : m_resources(resources) {}

void AudioManager::play(const std::string& id) {
    const sf::SoundBuffer* buffer = m_resources.getSound(id);
    if (!buffer) {
        // Звука нет — тихо выходим, без краша.
        return;
    }

    // Ищем свободный (остановленный) sf::Sound в пуле.
    for (auto& sound : m_pool) {
        if (sound->getStatus() == sf::SoundSource::Status::Stopped) {
            sound->setBuffer(*buffer);
            sound->setVolume(m_volume);
            sound->play();
            return;
        }
    }

    // Свободного нет — создаём новый, пока не достигнут лимит.
    if (m_pool.size() < kMaxSounds) {
        // В SFML 3 sf::Sound требует буфер в конструкторе.
        auto sound = std::make_unique<sf::Sound>(*buffer);
        sound->setVolume(m_volume);
        sound->play();
        m_pool.push_back(std::move(sound));
    }
    // Если лимит достигнут — пропускаем (защита от перегрузки).
}

void AudioManager::setVolume(float volume) {
    m_volume = volume;
}
