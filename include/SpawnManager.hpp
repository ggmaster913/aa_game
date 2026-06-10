#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <random>

class Aircraft;
class Bonus;
class ResourceManager;

// Генератор волн самолётов и бонусов. По таймерам добавляет новые
// объекты в переданные коллекции. Сложность плавно растёт со временем.
class SpawnManager {
public:
    SpawnManager(const sf::Vector2u& windowSize, const ResourceManager& resources);

    void update(float dt,
                std::vector<std::unique_ptr<Aircraft>>& aircrafts,
                std::vector<std::unique_ptr<Bonus>>& bonuses);

    void reset();

private:
    void spawnAircraft(std::vector<std::unique_ptr<Aircraft>>& aircrafts);
    void spawnBonus(std::vector<std::unique_ptr<Bonus>>& bonuses);

    sf::Vector2u m_windowSize;
    const ResourceManager& m_resources;

    float m_aircraftTimer = 0.f;
    float m_aircraftInterval = 1.8f;
    float m_bonusTimer = 0.f;
    float m_bonusInterval = 12.f;
    float m_elapsed = 0.f; // общее время для роста сложности

    std::mt19937 m_rng;
};
