#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

class Aircraft;

class Projectile {
public:
    Projectile(const sf::Vector2f& pos, const sf::Vector2f& velocity,
               float radius, const sf::Texture* texture = nullptr);
    virtual ~Projectile() = default;

    virtual void update(float dt, const std::vector<std::unique_ptr<Aircraft>>& targets);
    void draw(sf::RenderTarget& target) const;

    bool isExpired() const { return m_expired; }
    void markExpired() { m_expired = true; }

    sf::Vector2f getPosition() const { return m_position; }
    float getRadius() const { return m_radius; }
    int getDamage() const { return m_damage; }

    virtual bool isExplosive() const { return false; }
    virtual float getExplosionRadius() const { return 0.f; }

    sf::FloatRect getBounds() const;

protected:
    sf::Vector2f m_position;
    sf::Vector2f m_velocity;
    float m_radius;
    const sf::Texture* m_texture = nullptr;
    int m_damage = 1;
    float m_lifetime = 0.f;
    float m_maxLifetime = 6.f;
    bool m_expired = false;
};

class NormalShell : public Projectile {
public:
    NormalShell(const sf::Vector2f& pos, const sf::Vector2f& velocity,
                const sf::Texture* texture = nullptr);
};

class ExplosiveShell : public Projectile {
public:
    ExplosiveShell(const sf::Vector2f& pos, const sf::Vector2f& velocity,
                   const sf::Texture* texture = nullptr);
    bool isExplosive() const override { return true; }
    float getExplosionRadius() const override { return m_explosionRadius; }
private:
    float m_explosionRadius = 90.f;
};

class HomingShell : public Projectile {
public:
    HomingShell(const sf::Vector2f& pos, const sf::Vector2f& velocity,
                const sf::Texture* texture = nullptr);
    void update(float dt, const std::vector<std::unique_ptr<Aircraft>>& targets) override;
private:
    float m_turnRate = 4.0f;
    float m_speed;
};
