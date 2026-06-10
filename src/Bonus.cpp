#include "Bonus.hpp"
#include <cmath>

Bonus::Bonus(BonusType type, const sf::Vector2f& pos)
    : m_type(type), m_position(pos), m_baseY(pos.y) {
    switch (m_type) {
        case BonusType::ExplosiveAmmo: m_color = sf::Color(255, 140,   0); break;
        case BonusType::HomingAmmo:    m_color = sf::Color(120, 200, 255); break;
        case BonusType::DoubleShot:    m_color = sf::Color(255, 220,  60); break;
    }
}

void Bonus::update(float dt) {
    m_position.x -= m_speed * dt;
    m_bobPhase += 2.f * dt;
    m_position.y = m_baseY + std::sin(m_bobPhase) * 10.f;
}

void Bonus::draw(sf::RenderTarget& target) const {
    // Коробка-пакет.
    sf::RectangleShape box(sf::Vector2f(m_radius * 2.f, m_radius * 2.f));
    box.setOrigin(sf::Vector2f(m_radius, m_radius));
    box.setPosition(m_position);
    box.setFillColor(sf::Color(240, 240, 240));
    box.setOutlineThickness(3.f);
    box.setOutlineColor(m_color);
    target.draw(box);

    // Внутренний знак — кружок цвета бонуса.
    sf::CircleShape mark(m_radius * 0.55f);
    mark.setOrigin(sf::Vector2f(m_radius * 0.55f, m_radius * 0.55f));
    mark.setPosition(m_position);
    mark.setFillColor(m_color);
    target.draw(mark);
}

sf::FloatRect Bonus::getBounds() const {
    return sf::FloatRect(sf::Vector2f(m_position.x - m_radius, m_position.y - m_radius),
                         sf::Vector2f(m_radius * 2.f, m_radius * 2.f));
}
