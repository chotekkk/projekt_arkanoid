#include "Paletka.h"

Paletka::Paletka(float startX, float startY, float szer, float wys, float pred)
    : x(startX), y(startY), szerokosc(szer), wysokosc(wys), predkosc(pred)
{
    shape.setSize({ szerokosc, wysokosc });
    shape.setOrigin({ szerokosc / 2.f, wysokosc / 2.f });
    shape.setPosition({ x, y });
    shape.setFillColor(sf::Color::Cyan);
}

void Paletka::setPosition(sf::Vector2f pos) {
    x = pos.x;
    y = pos.y;
    shape.setPosition({ x, y });
}

void Paletka::setSzerokosc(float nowaSzerokosc) {
    szerokosc = nowaSzerokosc;
    shape.setSize({ szerokosc, wysokosc });
    shape.setOrigin({ szerokosc / 2.f, wysokosc / 2.f });
    shape.setPosition({ x, y });
}

void Paletka::moveLeft() {
    x -= predkosc;
    shape.setPosition({ x, y });
}

void Paletka::moveRight() {
    x += predkosc;
    shape.setPosition({ x, y });
}

void Paletka::clampToBounds(float width) {
    if (x - szerokosc / 2.f < 0.f) {
        x = szerokosc / 2.f;
    }
    if (x + szerokosc / 2.f > width) {
        x = width - szerokosc / 2.f;
    }
    shape.setPosition({ x, y });
}

void Paletka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}