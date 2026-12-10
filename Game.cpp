#include "Game.h"
#include "GameState.h"
#include <algorithm>
#include <iostream>
#include <string>

Game::Game()
    : m_paletka(WIDTH / 2.f, 540.f, 100.f, 20.f, 8.f),
      m_pilka(WIDTH / 2.f, 350.f, 4.f, -4.f, 8.f),
      m_hudText(m_font),
      m_endTitleText(m_font),
      m_endHintText(m_font)
{
    m_fontLoaded = m_font.openFromFile("arial.ttf");
    if (!m_fontLoaded) {
        std::cerr << "Blad: Game nie mogl zaladowac czcionki arial.ttf!\n";
    }

    m_hudText.setCharacterSize(20);
    m_hudText.setFillColor(sf::Color::White);
    m_hudText.setPosition({ 15.f, 12.f });

    m_endTitleText.setCharacterSize(46);
    m_endTitleText.setStyle(sf::Text::Bold);

    m_endHintText.setCharacterSize(22);
    m_endHintText.setFillColor(sf::Color::White);

    m_endOverlay.setSize({ WIDTH, HEIGHT });
    m_endOverlay.setFillColor(sf::Color(0, 0, 0, 175));

    initLevel();
    updateHud();
}

void Game::initLevel() {
    m_bloki.clear();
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

void Game::updateHud() {
    if (!m_fontLoaded) return;

    m_hudText.setString(
        "Wynik: " + std::to_string(m_score) +
        "   |   Bloki: " + std::to_string(m_bloki.size()) +
        "   |   F5: Zapisz   ESC: Menu"
    );
}

void Game::updateEndOverlay() {
    if (!m_fontLoaded) return;

    if (m_won) {
        m_endTitleText.setString("WYGRANA!");
        m_endTitleText.setFillColor(sf::Color::Green);
    }
    else {
        m_endTitleText.setString("KONIEC GRY");
        m_endTitleText.setFillColor(sf::Color::Red);
    }

    sf::FloatRect titleBounds = m_endTitleText.getLocalBounds();
    m_endTitleText.setOrigin({
        titleBounds.position.x + titleBounds.size.x / 2.f,
        titleBounds.position.y + titleBounds.size.y / 2.f
    });
    m_endTitleText.setPosition({ WIDTH / 2.f, HEIGHT / 2.f - 45.f });

    m_endHintText.setString(
        "Twoj wynik: " + std::to_string(m_score) + " pkt\n"
        "ENTER - Zagraj ponownie   |   ESC - Menu"
    );
    sf::FloatRect hintBounds = m_endHintText.getLocalBounds();
    m_endHintText.setOrigin({
        hintBounds.position.x + hintBounds.size.x / 2.f,
        hintBounds.position.y + hintBounds.size.y / 2.f
    });
    m_endHintText.setPosition({ WIDTH / 2.f, HEIGHT / 2.f + 35.f });
}

void Game::reset() {
    m_paletka = Paletka(WIDTH / 2.f, 540.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(WIDTH / 2.f, 350.f, 4.f, -4.f, 8.f);
    resetStatus();
    initLevel();
    updateHud();
}

void Game::resetStatus() {
    m_frameCounter = 0;
    m_score = 0;
    m_gameOver = false;
    m_won = false;
}

void Game::applyState(const GameState& state) {
    resetStatus();
    state.apply(m_paletka, m_pilka, m_bloki, getBlockSize());
    m_score = state.getScore();
    m_won = m_bloki.empty();
    updateHud();
    if (m_won) {
        updateEndOverlay();
    }
}

void Game::update(sf::Time dt) {
    (void)dt;

    if (isFinished()) return;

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

    bool hitBlock = false;
    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed()) {
            if (ballBounds.findIntersection(blok.getBounds()).has_value()) {
                m_pilka.bounceY();
                blok.trafienie();
                m_score += PUNKTY_ZA_TRAFIENIE;
                if (blok.isDestroyed()) {
                    m_score += BONUS_ZA_ZNISZCZENIE;
                }
                hitBlock = true;
                break;
            }
        }
    }

    if (hitBlock) {
        m_bloki.erase(
            std::remove_if(m_bloki.begin(), m_bloki.end(),
                [](const Stone& s) { return s.isDestroyed(); }),
            m_bloki.end()
        );
        updateHud();

        if (m_bloki.empty()) {
            std::cout << "WYGRANA! Wynik: " << m_score << "\n";
            m_won = true;
            updateEndOverlay();
            return;
        }
    }

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY. Wynik: " << m_score << "\n";
        m_gameOver = true;
        updateEndOverlay();
        return;
    }

    if (m_frameCounter % 40 == 0) {
        std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << "\n";
    }
    m_frameCounter++;
}

void Game::render(sf::RenderTarget& target) const {
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }

    m_paletka.draw(target);
    m_pilka.draw(target);

    if (m_fontLoaded) {
        target.draw(m_hudText);
    }

    if (isFinished()) {
        target.draw(m_endOverlay);
        if (m_fontLoaded) {
            target.draw(m_endTitleText);
            target.draw(m_endHintText);
        }
    }
}