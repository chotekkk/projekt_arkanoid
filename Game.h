#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class GameState;

class Game {
private:
    static constexpr float WIDTH = 800.f;
    static constexpr float HEIGHT = 600.f;
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
    static constexpr int PUNKTY_ZA_TRAFIENIE = 10;
    static constexpr int BONUS_ZA_ZNISZCZENIE = 20;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_frameCounter = 0;
    int m_score = 0;
    bool m_gameOver = false;
    bool m_won = false;

    sf::Font m_font;
    bool m_fontLoaded = false;
    sf::Text m_hudText;
    sf::Text m_endTitleText;
    sf::Text m_endHintText;
    sf::RectangleShape m_endOverlay;

    void initLevel();
    void updateHud();
    void updateEndOverlay();

public:
    Game();
    void reset();
    void resetStatus();
    void applyState(const GameState& state);
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool isGameOver() const { return m_gameOver; }
    bool isWon() const { return m_won; }
    bool isFinished() const { return m_gameOver || m_won; }
    int getScore() const { return m_score; }

    static sf::Vector2f getBlockSize() { return { ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y }; }

    Paletka& getPaletka() { return m_paletka; }
    const Paletka& getPaletka() const { return m_paletka; }

    Pilka& getPilka() { return m_pilka; }
    const Pilka& getPilka() const { return m_pilka; }

    std::vector<Stone>& getBloki() { return m_bloki; }
    const std::vector<Stone>& getBloki() const { return m_bloki; }
};