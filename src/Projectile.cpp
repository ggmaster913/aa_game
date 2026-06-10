#include "Projectile.hpp"
#include "Aircraft.hpp"
#include <cmath>
#include <limits>

namespace {
float length(const sf::Vector2f& v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}
sf::Vector2f normalize(const sf::Vector2f& v) {
    float len = length(v);
    return len > 0.f ? sf::Vector2f(v.x / len, v.y / len) : sf::Vector2f(0.f, 0.f);
}
}

Projectile::Projectile(const sf::Vector2f& pos, const sf::Vector2f& velocity,
                       float radius, const sf::Texture* texture)
    : m_position(pos), m_velocity(velocity), m_radius(radius), m_texture(texture) {}

void Projectile::update(float dt, const std::vector<std::unique_ptr<Aircraft>>&) {
    m_position += m_velocity * dt;
    m_lifetime += dt;
    if (m_lifetime >= m_maxLifetime) m_expired = true;
}

void Projectile::draw(sf::RenderTarget& target) const {
    if (m_texture) {
        sf::Sprite sprite(*m_texture);
        float texW = static_cast<float>(m_texture->getSize().x);
        float texH = static_cast<float>(m_texture->getSize().y);
        float renderSize = m_radius * 5.f;
        sprite.setScale(sf::Vector2f(renderSize / texW, renderSize / texH));
        sprite.setOrigin(sf::Vector2f(texW / 2.f, texH / 2.f));
        sprite.setPosition(m_position);
        target.draw(sprite);
    } else {
        sf::CircleShape shape(m_radius);
        shape.setOrigin(sf::Vector2f(m_radius, m_radius));
        shape.setPosition(m_position);
        target.draw(shape);
    }
}

sf::FloatRect Projectile::getBounds() const {
    return sf::FloatRect(sf::Vector2f(m_position.x - m_radius, m_position.y - m_radius),
                         sf::Vector2f(m_radius * 2.f, m_radius * 2.f));
}

NormalShell::NormalShell(const sf::Vector2f& pos, const sf::Vector2f& velocity,
                         const sf::Texture* texture)
    : Projectile(pos, velocity, 5.f, texture) {
    m_damage = 1;
    m_maxLifetime = 5.f;
}

ExplosiveShell::ExplosiveShell(const sf::Vector2f& pos, const sf::Vector2f& velocity,
                               const sf::Texture* texture)
    : Projectile(pos, velocity, 9.f, texture) {
    m_damage = 3;
    m_explosionRadius = 90.f;
    m_maxLifetime = 6.f;
}

HomingShell::HomingShell(const sf::Vector2f& pos, const sf::Vector2f& velocity,
                         const sf::Texture* texture)
    : Projectile(pos, velocity, 6.f, texture) {
    m_damage = 2;
    m_turnRate = 4.0f;
    m_speed = length(velocity);
    if (m_speed <= 0.f) m_speed = 400.f;
    m_maxLifetime = 7.f;
}

void HomingShell::update(float dt, const std::vector<std::unique_ptr<Aircraft>>& targets) {
    const Aircraft* nearest = nullptr;
    float bestDist = std::numeric_limits<float>::max();
    for (const auto& a : targets) {
        if (a->isDestroyed()) continue;
        sf::Vector2f d = a->getPosition() - m_position;
        float dist = length(d);
        if (dist < bestDist) {
            bestDist = dist;
            nearest = a.get();
        }
    }

    if (nearest) {
        sf::Vector2f desired = normalize(nearest->getPosition() - m_position);
        sf::Vector2f current = normalize(m_velocity);
        float maxTurn = m_turnRate * dt;
        float dot = current.x * desired.x + current.y * desired.y;
        dot = std::max(-1.f, std::min(1.f, dot));
        float angle = std::acos(dot);
        if (angle > 1e-4f) {
            float t = std::min(1.f, maxTurn / angle);
            sf::Vector2f newDir = normalize(current + (desired - current) * t);
            m_velocity = newDir * m_speed;
        }
    }

    m_position += m_velocity * dt;
    m_lifetime += dt;
    if (m_lifetime >= m_maxLifetime) m_expired = true;
}
