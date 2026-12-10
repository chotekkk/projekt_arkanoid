#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Stone {
private:
    sf::RectangleShape m_shape;
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

    void aktualizujKolor();

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);

    void trafienie();
    void draw(sf::RenderTarget& target) const;

    bool isDestroyed() const { return m_jestZniszczony; }
    sf::FloatRect getBounds() const { return m_shape.getGlobalBounds(); }
    sf::Vector2f getPosition() const { return m_shape.getPosition(); }
    int getHP() const { return m_punktyZycia; }
};