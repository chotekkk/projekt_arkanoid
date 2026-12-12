#include "Bonus.h"
#include "Game.h"

Bonus::Bonus(sf::Vector2f startPos, sf::Color color, float speed)
    : m_speed(speed)
{
    m_shape.setSize({ 28.f, 14.f });
    m_shape.setOrigin({ 14.f, 7.f });
    m_shape.setPosition(startPos);
    m_shape.setFillColor(color);
    m_shape.setOutlineThickness(2.f);
    m_shape.setOutlineColor(sf::Color::White);
}

void Bonus::update() {
    if (!m_active) return;
    m_shape.move({ 0.f, m_speed });
}

void Bonus::draw(sf::RenderTarget& target) const {
    if (m_active) {
        target.draw(m_shape);
    }
}

bool Bonus::isOutOfBounds(float height) const {
    sf::FloatRect bounds = m_shape.getGlobalBounds();
    return bounds.position.y > height;
}

WidePaddleBonus::WidePaddleBonus(sf::Vector2f startPos)
    : Bonus(startPos, sf::Color(50, 220, 100))
{
}

void WidePaddleBonus::apply(Game& game) {
    game.activateWidePaddle(EXTRA_WIDTH, DURATION_SEC);
}