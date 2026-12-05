#include "Pilka.h"
#include <iostream>
#include <cmath>

Pilka::Pilka(float startX, float startY, float startVx, float startVy, float r)
    : x(startX), y(startY), vx(startVx), vy(startVy), radius(r)
{
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

// kolizje (sciany) i wypisywanie
void Pilka::bounceX() {
    vx = -vx;
    std::cout << "HIT XWALL" << std::endl;
}

void Pilka::bounceY() {
    vy = -vy;
    std::cout << "HIT YWALL" << std::endl;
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
            shape.setPosition({x, y});
            return true;
        }
    }
    return false;
}

void Pilka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}