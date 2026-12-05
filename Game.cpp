#include "Game.h"
#include <algorithm>
#include <iostream>

Game::Game()
    : m_paletka(WIDTH / 2.f, 540.f, 100.f, 20.f, 8.f),
      m_pilka(WIDTH / 2.f, 350.f, 4.f, -4.f, 8.f)
{
    initLevel();
}

void Game::initLevel() {
    m_bloki.clear();

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::reset() {
    m_paletka = Paletka(WIDTH / 2.f, 540.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(WIDTH / 2.f, 350.f, 4.f, -4.f, 8.f);
    m_frameCounter = 0;
    m_gameOver = false;
    initLevel();
}

void Game::update(sf::Time dt) {
    (void)dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);
    m_pilka.collidePaddle(m_paletka);

    sf::FloatRect ballBounds(
        sf::Vector2f(m_pilka.getX() - m_pilka.getRadius(), m_pilka.getY() - m_pilka.getRadius()),
        sf::Vector2f(m_pilka.getRadius() * 2.f, m_pilka.getRadius() * 2.f)
    );

    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed()) {
            if (ballBounds.findIntersection(blok.getBounds()).has_value()) {
                m_pilka.bounceY();
                blok.trafienie();
                break;
            }
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
            [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end()
    );

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_gameOver = true;
    }

    if (m_frameCounter % 40 == 0) {
        std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << "\n";
    }
    m_frameCounter++;
}

void Game::render(sf::RenderTarget& target) {
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }

    m_paletka.draw(target);
    m_pilka.draw(target);
}