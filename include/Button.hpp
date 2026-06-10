#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <functional>

// Кликабельная кнопка UI. Отрисовывает прямоугольник с текстом,
// подсвечивается при наведении, вызывает callback по клику.
class Button {
public:
    Button(const sf::Font& font, const sf::String& label,
           const sf::Vector2f& pos, const sf::Vector2f& size);

    void setCallback(std::function<void()> cb) { m_callback = std::move(cb); }

    // Обновить состояние наведения по позиции мыши.
    void update(const sf::Vector2f& mousePos);

    // Обработать клик. Если точка внутри кнопки — вызвать callback.
    void handleClick(const sf::Vector2f& mousePos);

    void draw(sf::RenderTarget& target) const;

private:
    sf::RectangleShape m_box;
    sf::Text m_text;
    std::function<void()> m_callback;
    bool m_hovered = false;

    sf::Color m_idleColor   = sf::Color(60, 60, 90);
    sf::Color m_hoverColor  = sf::Color(90, 90, 140);
};
