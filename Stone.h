#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape {
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);

    void trafienie();
    void aktualizujKolor();
    void draw(sf::RenderTarget& target) const;

    bool isDestroyed() const { return m_jestZniszczony; }
    int getHP() const { return m_punktyZycia; }
    sf::FloatRect getBounds() const { return this->getGlobalBounds(); }
};