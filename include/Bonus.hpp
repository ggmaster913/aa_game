#pragma once
#include <SFML/Graphics.hpp>

// Виды бонусов.
enum class BonusType {
    ExplosiveAmmo,  // фугасные снаряды (10 сек)
    HomingAmmo,     // самонаводящиеся (10 сек)
    DoubleShot      // двойные снаряды + двуствольная модель (10 сек)
};

// Бонус («пакет помощи»). Медленно летит справа налево.
// Подбирается снарядом или пушкой по столкновению.
class Bonus {
public:
    Bonus(BonusType type, const sf::Vector2f& pos);

    void update(float dt);
    void draw(sf::RenderTarget& target) const;

    bool crossedLeftBorder() const { return m_position.x < -m_radius; }
    bool isCollected() const { return m_collected; }
    void collect() { m_collected = true; }

    BonusType getType() const { return m_type; }
    sf::Vector2f getPosition() const { return m_position; }
    float getRadius() const { return m_radius; }
    sf::FloatRect getBounds() const;

private:
    BonusType m_type;
    sf::Vector2f m_position;
    float m_speed = 70.f;
    float m_radius = 16.f;
    float m_bobPhase = 0.f;
    float m_baseY;
    bool m_collected = false;
    sf::Color m_color;
};
