#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <random>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "Bonus.h"

class GameState;

struct InputState {
    bool moveLeft = false;
    bool moveRight = false;
};

class Game {
private:
    static constexpr float WIDTH = 800.f;
    static constexpr float HEIGHT = 600.f;
    static constexpr float DEFAULT_PADDLE_WIDTH = 100.f;
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
    static constexpr int PUNKTY_ZA_TRAFIENIE = 10;
    static constexpr int BONUS_ZA_ZNISZCZENIE = 20;
    static constexpr float BONUS_DROP_CHANCE = 0.35f;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    std::vector<std::unique_ptr<Bonus>> m_bonuses;
    std::mt19937 m_rng;

    int m_score = 0;
    float m_widePaddleTimer = 0.f;
    int m_lastDisplayedBonusSec = 0;
    bool m_gameOver = false;
    bool m_won = false;

    sf::Font m_font;
    bool m_fontLoaded = false;
    sf::Text m_hudText;
    sf::Text m_endTitleText;
    sf::Text m_endHintText;
    sf::RectangleShape m_endOverlay;

    void initLevel();
    void resetStatus();
    void maybeSpawnBonus(sf::Vector2f spawnPos);
    void updateBonuses(float dtSeconds);
    void updateHud();
    void updateEndOverlay();

public:
    explicit Game(bool loadAssets = true);
    void reset();
    void applyState(const GameState& state);
    void activateWidePaddle(float extraWidth, float durationSeconds);
    void update(sf::Time dt, const InputState& input = {});
    void render(sf::RenderTarget& target) const;

    bool isGameOver() const { return m_gameOver; }
    bool isWon() const { return m_won; }
    bool isFinished() const { return m_gameOver || m_won; }
    bool isWidePaddleActive() const { return m_widePaddleTimer > 0.f; }
    int getScore() const { return m_score; }

    static sf::Vector2f getBlockSize() { return { ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y }; }

    const Paletka& getPaletka() const { return m_paletka; }
    const Pilka& getPilka() const { return m_pilka; }
    const std::vector<Stone>& getBloki() const { return m_bloki; }
};