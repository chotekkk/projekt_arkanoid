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

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_frameCounter = 0;
    bool m_gameOver = false;

    void initLevel();

public:
    Game();
    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool isGameOver() const { return m_gameOver; }
    const Paletka& getPaletka() const { return m_paletka; }
    const Pilka& getPilka() const { return m_pilka; }
    const std::vector<Stone>& getBloki() const { return m_bloki; }
};