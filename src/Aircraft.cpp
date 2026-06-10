#include "Aircraft.hpp"
#include "ResourceManager.hpp"
#include <cmath>
#include <string>

Aircraft::Aircraft(AircraftType type, const sf::Vector2f& startPos, const ResourceManager&)
    : m_type(type)
    , m_position(startPos)
    , m_baseY(startPos.y)
    , m_speed(120.f)
    , m_amplitude(20.f)
    , m_frequency(2.f)
    , m_radius(24.f)
    , m_hp(1)
    , m_scoreValue(1)
    , m_color(sf::Color::White) {}

void Aircraft::update(float dt) {
    m_position.x -= m_speed * dt;
    m_phase += m_frequency * dt;
    m_position.y = m_baseY + std::sin(m_phase) * m_amplitude;

    if (m_texCount > 1) {
        m_animTimer += dt;
        if (m_animTimer >= 1.f / m_animSpeed) {
            m_animTimer = 0.f;
            m_animFrame = (m_animFrame + 1) % m_texCount;
        }
    }
}

void Aircraft::draw(sf::RenderTarget& target) const {
    const sf::Texture* tex = (m_texCount > 0) ? m_textures[m_animFrame] : nullptr;
    if (tex) {
        sf::Sprite sprite(*tex);
        float texW = static_cast<float>(tex->getSize().x);
        float texH = static_cast<float>(tex->getSize().y);
        float size = m_radius * 3.5f;
        sprite.setScale(sf::Vector2f(size / texW, size / texH));
        sprite.setOrigin(sf::Vector2f(texW / 2.f, texH / 2.f));
        sprite.setPosition(m_position);
        target.draw(sprite);
        return;
    }

    // Фолбэк: фюзеляж (треугольник, "носом" влево) + цветовая метка.
    sf::ConvexShape body;
    body.setPointCount(3);
    body.setPoint(0, sf::Vector2f(-m_radius, 0.f));        // нос (влево)
    body.setPoint(1, sf::Vector2f(m_radius, -m_radius * 0.6f));
    body.setPoint(2, sf::Vector2f(m_radius, m_radius * 0.6f));
    body.setFillColor(m_color);
    body.setPosition(m_position);
    target.draw(body);

    // Кокпит — кружок для читаемости.
    sf::CircleShape cockpit(m_radius * 0.3f);
    cockpit.setOrigin(sf::Vector2f(m_radius * 0.3f, m_radius * 0.3f));
    cockpit.setFillColor(sf::Color(20, 20, 20, 200));
    cockpit.setPosition(m_position);
    target.draw(cockpit);
}

bool Aircraft::takeDamage(int amount) {
    m_hp -= amount;
    return m_hp <= 0;
}

sf::FloatRect Aircraft::getBounds() const {
    // В SFML 3 sf::FloatRect конструируется из position и size.
    return sf::FloatRect(sf::Vector2f(m_position.x - m_radius, m_position.y - m_radius),
                         sf::Vector2f(m_radius * 2.f, m_radius * 2.f));
}

// --- Scout: лёгкий, быстрый, мало HP, мелкое частое виляние ---
ScoutAircraft::ScoutAircraft(const sf::Vector2f& pos, const ResourceManager& res)
    : Aircraft(AircraftType::Scout, pos, res) {
    m_speed = 220.f;
    m_amplitude = 35.f;
    m_frequency = 3.5f;
    m_radius = 18.f;
    m_hp = 1;
    m_scoreValue = 1;
    m_color = sf::Color(80, 220, 120);
    m_animSpeed = 10.f;
    for (int i = 0; i < 3; ++i) {
        const sf::Texture* t = res.getTexture("plane1_" + std::to_string(i));
        if (t) m_textures[m_texCount++] = t;
    }
}

// --- Bomber: средний по всем параметрам ---
BomberAircraft::BomberAircraft(const sf::Vector2f& pos, const ResourceManager& res)
    : Aircraft(AircraftType::Bomber, pos, res) {
    m_speed = 130.f;
    m_amplitude = 22.f;
    m_frequency = 1.8f;
    m_radius = 26.f;
    m_hp = 3;
    m_scoreValue = 2;
    m_color = sf::Color(240, 200, 60);
    m_animSpeed = 8.f;
    for (int i = 0; i < 3; ++i) {
        const sf::Texture* t = res.getTexture("plane2_" + std::to_string(i));
        if (t) m_textures[m_texCount++] = t;
    }
}

// --- Assault: тяжёлый, медленный, много HP, широкое виляние ---
AssaultAircraft::AssaultAircraft(const sf::Vector2f& pos, const ResourceManager& res)
    : Aircraft(AircraftType::Assault, pos, res) {
    m_speed = 80.f;
    m_amplitude = 50.f;
    m_frequency = 1.2f;
    m_radius = 34.f;
    m_hp = 6;
    m_scoreValue = 3;
    m_color = sf::Color(220, 70, 70);
    m_animSpeed = 6.f;
    for (int i = 0; i < 3; ++i) {
        const sf::Texture* t = res.getTexture("plane3_" + std::to_string(i));
        if (t) m_textures[m_texCount++] = t;
    }
}

void AssaultAircraft::update(float dt) {
    // Базовое движение + наложение второй гармоники для "тяжёлого" дрейфа.
    m_position.x -= m_speed * dt;
    m_phase += m_frequency * dt;
    float wobble = std::sin(m_phase) * m_amplitude
                 + std::sin(m_phase * 0.5f) * (m_amplitude * 0.4f);
    m_position.y = m_baseY + wobble;
}
