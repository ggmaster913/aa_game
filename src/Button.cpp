#include "Button.hpp"

Button::Button(const sf::Font& font, const sf::String& label,
               const sf::Vector2f& pos, const sf::Vector2f& size)
    : m_text(font, label, 26) {
    m_box.setSize(size);
    m_box.setPosition(pos);
    m_box.setFillColor(m_idleColor);
    m_box.setOutlineThickness(2.f);
    m_box.setOutlineColor(sf::Color(150, 150, 200));

    m_text.setFillColor(sf::Color::White);
    // Центрируем текст внутри кнопки.
    sf::FloatRect tb = m_text.getLocalBounds();
    // В SFML 3 FloatRect имеет поля position и size.
    m_text.setOrigin(sf::Vector2f(tb.position.x + tb.size.x / 2.f,
                                  tb.position.y + tb.size.y / 2.f));
    m_text.setPosition(sf::Vector2f(pos.x + size.x / 2.f, pos.y + size.y / 2.f));
}

void Button::update(const sf::Vector2f& mousePos) {
    m_hovered = m_box.getGlobalBounds().contains(mousePos);
    m_box.setFillColor(m_hovered ? m_hoverColor : m_idleColor);
}

void Button::handleClick(const sf::Vector2f& mousePos) {
    if (m_box.getGlobalBounds().contains(mousePos) && m_callback) {
        m_callback();
    }
}

void Button::draw(sf::RenderTarget& target) const {
    target.draw(m_box);
    target.draw(m_text);
}
