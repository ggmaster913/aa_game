#include "Cannon.hpp"
#include <random>
#include <cmath>
#include <vector>

namespace {
std::mt19937& rng() {
    static std::mt19937 gen(std::random_device{}());
    return gen;
}
}

Cannon::Cannon(const sf::Vector2f& pos, float fieldHeight,
               const sf::Texture* texNormal, const sf::Texture* texShoot,
               const sf::Texture* texBonus, const sf::Texture* texBonusShoot,
               const sf::Texture* texBullet, const sf::Texture* texBulletExp)
    : m_position(pos), m_fieldHeight(fieldHeight), m_hp(m_maxHP),
      m_texNormal(texNormal), m_texShoot(texShoot),
      m_texBonus(texBonus), m_texBonusShoot(texBonusShoot),
      m_texBullet(texBullet), m_texBulletExp(texBulletExp) {}

void Cannon::moveUp(float dt) {
    m_position.y -= m_moveSpeed * dt;
    if (m_position.y < m_radius) m_position.y = m_radius;
}

void Cannon::moveDown(float dt) {
    m_position.y += m_moveSpeed * dt;
    if (m_position.y > m_fieldHeight - m_radius)
        m_position.y = m_fieldHeight - m_radius;
}

void Cannon::activateBonus(ShellType type) {
    m_shellType = type;
    m_bonusTimer = kBonusDuration;
    startBlink(0.8f);
}

void Cannon::update(float dt) {
    if (m_cooldown > 0.f) m_cooldown -= dt;
    if (m_shootFlash > 0.f) m_shootFlash -= dt;
    if (m_blinkTimer > 0.f) m_blinkTimer -= dt;
    if (m_bonusTimer > 0.f) {
        m_bonusTimer -= dt;
        if (m_bonusTimer <= 0.f) {
            m_bonusTimer = 0.f;
            m_shellType = ShellType::Normal;
            startBlink(0.8f); // мигание — деактивация
        }
    }
}

sf::Vector2f Cannon::getMuzzlePosition() const {
    return sf::Vector2f(m_position.x + m_radius + 6.f, m_position.y);
}

std::vector<std::unique_ptr<Projectile>> Cannon::fire() {
    if (m_cooldown > 0.f) return {};

    m_cooldown = m_fireDelay;
    m_shootFlash = kShootFlashTime;

    std::uniform_real_distribution<float> spread(-0.06f, 0.06f);
    float angle = spread(rng());
    sf::Vector2f dir(std::cos(angle), std::sin(angle));
    sf::Vector2f muzzle = getMuzzlePosition();

    std::vector<std::unique_ptr<Projectile>> shells;

    switch (m_shellType) {
        case ShellType::Explosive:
            shells.push_back(std::make_unique<ExplosiveShell>(muzzle, dir * 260.f, m_texBulletExp));
            break;
        case ShellType::Homing:
            shells.push_back(std::make_unique<HomingShell>(muzzle, dir * 380.f, m_texBullet));
            break;
        case ShellType::DoubleShot:
            // два снаряда рядом — небольшой вертикальный сдвиг
            shells.push_back(std::make_unique<NormalShell>(
                sf::Vector2f(muzzle.x, muzzle.y - 7.f), dir * 520.f, m_texBullet));
            shells.push_back(std::make_unique<NormalShell>(
                sf::Vector2f(muzzle.x, muzzle.y + 7.f), dir * 520.f, m_texBullet));
            break;
        case ShellType::Normal:
        default:
            shells.push_back(std::make_unique<NormalShell>(muzzle, dir * 520.f, m_texBullet));
            break;
    }

    return shells;
}

void Cannon::draw(sf::RenderTarget& target) const {
    bool isShooting = (m_shootFlash > 0.f);

    // Мигание: скрываем пушку через раз во время blink
    if (m_blinkTimer > 0.f) {
        int blinkFrame = static_cast<int>(m_blinkTimer / kBlinkInterval);
        if (blinkFrame % 2 == 0) return;
    }

    // DoubleShot — единственный бонус, меняющий модель на двуствольную
    bool useDouble = (m_shellType == ShellType::DoubleShot);
    const sf::Texture* tex = nullptr;
    if (useDouble)
        tex = isShooting ? m_texBonusShoot : m_texBonus;
    else
        tex = isShooting ? m_texShoot : m_texNormal;

    if (tex) {
        sf::Sprite sprite(*tex);
        float texW = static_cast<float>(tex->getSize().x);
        float texH = static_cast<float>(tex->getSize().y);
        float size = 90.f;
        sprite.setScale(sf::Vector2f(size / texW, size / texH));
        sprite.setOrigin(sf::Vector2f(texW / 2.f, texH / 2.f));
        sprite.setPosition(m_position);
        target.draw(sprite);
        return;
    }

    // Геометрический фолбэк
    sf::RectangleShape base(sf::Vector2f(m_radius * 1.4f, m_radius * 1.8f));
    base.setOrigin(sf::Vector2f(m_radius * 0.7f, m_radius * 0.9f));
    base.setPosition(m_position);
    float hpRatio = static_cast<float>(m_hp) / static_cast<float>(m_maxHP);
    base.setFillColor(sf::Color(
        static_cast<std::uint8_t>(200 * (1.f - hpRatio) + 40),
        static_cast<std::uint8_t>(160 * hpRatio + 40), 80));
    target.draw(base);

    sf::RectangleShape barrel(sf::Vector2f(m_radius * 1.6f, 8.f));
    barrel.setOrigin(sf::Vector2f(0.f, 4.f));
    barrel.setPosition(m_position);
    switch (m_shellType) {
        case ShellType::Explosive:  barrel.setFillColor(sf::Color(255, 140, 0));   break;
        case ShellType::Homing:     barrel.setFillColor(sf::Color(120, 200, 255)); break;
        case ShellType::DoubleShot: barrel.setFillColor(sf::Color(255, 220, 60));  break;
        default:                    barrel.setFillColor(sf::Color(180, 180, 180)); break;
    }
    target.draw(barrel);
}

bool Cannon::takeDamage(int amount) {
    m_hp -= amount;
    if (m_hp < 0) m_hp = 0;
    return m_hp <= 0;
}

void Cannon::heal(int amount) {
    m_hp += amount;
    if (m_hp > m_maxHP) m_hp = m_maxHP;
}

sf::FloatRect Cannon::getBounds() const {
    return sf::FloatRect(sf::Vector2f(m_position.x - m_radius, m_position.y - m_radius),
                         sf::Vector2f(m_radius * 2.f, m_radius * 2.f));
}
