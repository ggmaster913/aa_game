#pragma once
#include <SFML/Graphics.hpp>

class ResourceManager;

// Тип самолёта — используется для выбора параметров и внешнего вида.
enum class AircraftType {
    Scout,      // лёгкий быстрый разведчик: мало HP, высокая скорость, мелкое виляние
    Bomber,     // средний бомбардировщик: среднее HP/скорость
    Assault     // тяжёлый штурмовик: много HP, медленный, широкое виляние
};

// Базовый класс самолёта. Движение справа налево с синусоидальным
// покачиванием по вертикали. Хранит HP и параметры траектории.
class Aircraft {
public:
    Aircraft(AircraftType type, const sf::Vector2f& startPos, const ResourceManager& resources);
    virtual ~Aircraft() = default;

    virtual void update(float dt);
    void draw(sf::RenderTarget& target) const;

    // Нанести урон. Возвращает true, если самолёт уничтожен этим попаданием.
    bool takeDamage(int amount);

    bool isDestroyed() const { return m_hp <= 0; }
    bool crossedLeftBorder() const { return m_position.x < -m_radius; }

    sf::Vector2f getPosition() const { return m_position; }
    float getRadius() const { return m_radius; }
    AircraftType getType() const { return m_type; }
    int getScoreValue() const { return m_scoreValue; }

    // Ограничивающий круг для проверки столкновений.
    sf::FloatRect getBounds() const;

protected:
    AircraftType m_type;
    sf::Vector2f m_position;
    float m_baseY;          // опорная Y-координата для синусоиды
    float m_speed;          // горизонтальная скорость (пикс/сек), движется влево
    float m_amplitude;      // амплитуда виляния
    float m_frequency;      // частота виляния
    float m_phase = 0.f;    // накопленная фаза
    float m_radius;         // радиус для коллизий и отрисовки
    int m_hp;
    int m_scoreValue;
    sf::Color m_color;

    // Анимация: до 3 кадров; переключаются по таймеру.
    const sf::Texture* m_textures[3] = {nullptr, nullptr, nullptr};
    int   m_texCount   = 0;
    float m_animTimer  = 0.f;
    int   m_animFrame  = 0;
    float m_animSpeed  = 8.f; // кадр/сек
};

// Конкретные типы реализованы через фабричные параметры в конструкторе.
// Отдельные подклассы для расширяемости (особое поведение можно
// переопределить в update).
class ScoutAircraft : public Aircraft {
public:
    ScoutAircraft(const sf::Vector2f& pos, const ResourceManager& res);
};

class BomberAircraft : public Aircraft {
public:
    BomberAircraft(const sf::Vector2f& pos, const ResourceManager& res);
};

class AssaultAircraft : public Aircraft {
public:
    AssaultAircraft(const sf::Vector2f& pos, const ResourceManager& res);
    void update(float dt) override; // более резкое виляние с дрейфом
};
