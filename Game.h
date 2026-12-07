#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    static constexpr float WIDTH = 800.f;
    static constexpr float HEIGHT = 600.f;
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_frameCounter = 0;
    bool m_gameOver = false;

    void initLevel();

public:
    Game();
    void reset();
    void resetStatus();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool isGameOver() const { return m_gameOver; }
    static sf::Vector2f getBlockSize() { return { ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y }; }

    Paletka& getPaletka() { return m_paletka; }
    const Paletka& getPaletka() const { return m_paletka; }

    Pilka& getPilka() { return m_pilka; }
    const Pilka& getPilka() const { return m_pilka; }

    std::vector<Stone>& getBloki() { return m_bloki; }
    const std::vector<Stone>& getBloki() const { return m_bloki; }
};