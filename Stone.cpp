#include "Stone.h"
#include <cstddef>

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Magenta
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L > 0 ? L : 0), m_jestZniszczony(L <= 0)
{
    m_shape.setPosition(startPos);
    m_shape.setSize(rozmiar);
    m_shape.setOutlineThickness(2.f);
    m_shape.setOutlineColor(sf::Color(50, 50, 50));
    aktualizujKolor();
}

void Stone::trafienie() {
    if (m_jestZniszczony) return;

    m_punktyZycia--;
    if (m_punktyZycia <= 0) {
        m_punktyZycia = 0;
        m_jestZniszczony = true;
    }
    aktualizujKolor();
}

void Stone::aktualizujKolor() {
    if (m_punktyZycia <= 0) {
        m_shape.setFillColor(m_colorLUT[0]);
    }
    else if (static_cast<std::size_t>(m_punktyZycia) < m_colorLUT.size()) {
        m_shape.setFillColor(m_colorLUT[static_cast<std::size_t>(m_punktyZycia)]);
    }
    else {
        m_shape.setFillColor(m_colorLUT.back());
    }
}

void Stone::draw(sf::RenderTarget& target) const {
    if (!m_jestZniszczony) {
        target.draw(m_shape);
    }
}