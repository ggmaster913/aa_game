#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "Projectile.hpp"

enum class ShellType {
    Normal,
    Explosive,
    Homing,
    DoubleShot   // двуствольный: 2 снаряда рядом, меняет модельку пушки
};

class Cannon {
public:
    Cannon(const sf::Vector2f& pos, float fieldHeight,
           const sf::Texture* texNormal = nullptr,
           const sf::Texture* texShoot = nullptr,
           const sf::Texture* texBonus = nullptr,
           const sf::Texture* texBonusShoot = nullptr,
           const sf::Texture* texBullet = nullptr,
           const sf::Texture* texBulletExp = nullptr);

    void moveUp(float dt);
    void moveDown(float dt);
    void update(float dt);

    std::vector<std::unique_ptr<Projectile>> fire();

    void draw(sf::RenderTarget& target) const;

    bool takeDamage(int amount);
    bool isDestroyed() const { return m_hp <= 0; }

    sf::Vector2f getPosition() const { return m_position; }
    sf::Vector2f getMuzzlePosition() const;
    float getRadius() const { return m_radius; }
    sf::FloatRect getBounds() const;

    void activateBonus(ShellType type);
    ShellType getShellType() const { return m_shellType; }
    float getBonusTimeLeft() const { return m_bonusTimer; }
    void heal(int amount);
    int getHP() const { return m_hp; }
    int getMaxHP() const { return m_maxHP; }

    // Мигание при активации/деактивации бонуса
    void startBlink(float duration) { m_blinkTimer = duration; }
    bool isBlinking() const { return m_blinkTimer > 0.f; }

private:
    sf::Vector2f m_position;
    float m_fieldHeight;
    float m_moveSpeed = 320.f;
    float m_radius = 22.f;
    int m_hp;
    int m_maxHP = 5;

    ShellType m_shellType = ShellType::Normal;
    float m_bonusTimer = 0.f;
    static constexpr float kBonusDuration = 10.f;
    float m_cooldown = 0.f;
    float m_fireDelay = 0.28f;

    float m_shootFlash = 0.f;
    static constexpr float kShootFlashTime = 0.12f;

    float m_blinkTimer = 0.f;
    static constexpr float kBlinkInterval = 0.08f;

    const sf::Texture* m_texNormal = nullptr;
    const sf::Texture* m_texShoot = nullptr;
    const sf::Texture* m_texBonus = nullptr;
    const sf::Texture* m_texBonusShoot = nullptr;
    const sf::Texture* m_texBullet = nullptr;
    const sf::Texture* m_texBulletExp = nullptr;
};
