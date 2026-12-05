#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 580.f;

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u((unsigned)WIDTH, (unsigned)HEIGHT)), "Gra Arkanoid");
    window.setFramerateLimit(60);

    Paletka pal(WIDTH / 2.f, 520.f, 100.f, 20.f, 8.f);
    Pilka pilka(WIDTH / 2.f, 350.f, 4.f, -4.f, 8.f);

    std::vector<Stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }

    int frameCounter = 0;

    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            pal.moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            pal.moveRight();
        }
        pal.clampToBounds(WIDTH);

        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);

        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }

        sf::FloatRect ballBounds(sf::Vector2f(pilka.getX() - pilka.getRadius(), pilka.getY() - pilka.getRadius()),
                                 sf::Vector2f(pilka.getRadius() * 2, pilka.getRadius() * 2));

        for (auto& blok : bloki) {
            if (!blok.isDestroyed()) {
                if (ballBounds.findIntersection(blok.getBounds()).has_value()) {
                    pilka.bounceY();
                    blok.trafienie();
                    break;
                }
            }
        }

        if (pilka.getY() - pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
        }

        if (frameCounter % 40 == 0) {
            std::cout << "x=" << pilka.getX() << " y=" << pilka.getY()
                      << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << "\n";
        }
        frameCounter++;

        window.clear(sf::Color(20, 20, 30));

        for (const auto& blok : bloki) {
            blok.draw(window);
        }

        pal.draw(window);
        pilka.draw(window);

        window.display();
    }

    return 0;
}