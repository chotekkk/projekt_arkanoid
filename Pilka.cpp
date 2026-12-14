#include "Pilka.h"
//#include <iostream>
#include <cmath>

Pilka::Pilka(float startX, float startY, float startVx, float startVy, float r)
    : x(startX), y(startY), vx(startVx), vy(startVy), radius(r)
{
    shape.setRadius(radius);
    shape.setOrigin(sf::Vector2f(radius, radius));
    shape.setPosition(sf::Vector2f(x, y));
    shape.setFillColor(sf::Color::White);
}

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition(sf::Vector2f(x, y));
}

void Pilka::bounceX() {
    vx = -vx;
//    std::cout << "HIT XWALL\n";
}

void Pilka::bounceY() {
    vy = -vy;
//    std::cout << "HIT YWALL\n";
}

void Pilka::collideWalls(float width, float height) {
    if (x - radius <= 0.f) {
        x = radius;
        bounceX();
    }
    else if (x + radius >= width) {
        x = width - radius;
        bounceX();
    }

    if (y - radius <= 0.f) {
        y = radius;
        bounceY();
    }
}

bool Pilka::collidePaddle(const Paletka& p) {
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();

    if (x >= palX - palW / 2.f && x <= palX + palW / 2.f) {
        if ((y + radius) >= (palY - palH / 2.f) && (y - radius) < (palY - palH / 2.f)) {
            vy = -std::abs(vy);
            y = (palY - palH / 2.f) - radius;
            shape.setPosition(sf::Vector2f(x, y));
            return true;
        }
    }
    return false;
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition(sf::Vector2f(x, y));
}

void Pilka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}