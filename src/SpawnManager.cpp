#include "SpawnManager.hpp"
#include "Aircraft.hpp"
#include "Bonus.hpp"
#include "ResourceManager.hpp"

SpawnManager::SpawnManager(const sf::Vector2u& windowSize, const ResourceManager& resources)
    : m_windowSize(windowSize)
    , m_resources(resources)
    , m_rng(std::random_device{}()) {}

void SpawnManager::reset() {
    m_aircraftTimer = 0.f;
    m_bonusTimer = 0.f;
    m_elapsed = 0.f;
    m_aircraftInterval = 1.8f;
}

void SpawnManager::update(float dt,
                          std::vector<std::unique_ptr<Aircraft>>& aircrafts,
                          std::vector<std::unique_ptr<Bonus>>& bonuses) {
    m_elapsed += dt;

    // Сложность: интервал спавна постепенно сокращается (до минимума).
    m_aircraftInterval = std::max(0.7f, 1.8f - m_elapsed * 0.01f);

    m_aircraftTimer += dt;
    if (m_aircraftTimer >= m_aircraftInterval) {
        m_aircraftTimer = 0.f;
        spawnAircraft(aircrafts);
    }

    m_bonusTimer += dt;
    if (m_bonusTimer >= m_bonusInterval) {
        m_bonusTimer = 0.f;
        spawnBonus(bonuses);
    }
}

void SpawnManager::spawnAircraft(std::vector<std::unique_ptr<Aircraft>>& aircrafts) {
    std::uniform_real_distribution<float> yDist(60.f, static_cast<float>(m_windowSize.y) - 60.f);
    std::uniform_int_distribution<int> typeDist(0, 99);

    float spawnX = static_cast<float>(m_windowSize.x) + 40.f;
    sf::Vector2f pos(spawnX, yDist(m_rng));

    int roll = typeDist(m_rng);
    // Распределение: разведчики чаще, штурмовики реже.
    if (roll < 50) {
        aircrafts.push_back(std::make_unique<ScoutAircraft>(pos, m_resources));
    } else if (roll < 85) {
        aircrafts.push_back(std::make_unique<BomberAircraft>(pos, m_resources));
    } else {
        aircrafts.push_back(std::make_unique<AssaultAircraft>(pos, m_resources));
    }
}

void SpawnManager::spawnBonus(std::vector<std::unique_ptr<Bonus>>& bonuses) {
    std::uniform_real_distribution<float> yDist(60.f, static_cast<float>(m_windowSize.y) - 60.f);
    std::uniform_int_distribution<int> typeDist(0, 2);

    float spawnX = static_cast<float>(m_windowSize.x) + 30.f;
    sf::Vector2f pos(spawnX, yDist(m_rng));

    BonusType type = static_cast<BonusType>(typeDist(m_rng));
    bonuses.push_back(std::make_unique<Bonus>(type, pos));
}
