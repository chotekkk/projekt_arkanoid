#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;
    int score = 0;

public:
    void capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones, int currentScore = 0);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones,
               sf::Vector2f blockSize = { (800.f - 5.f * 2.f) / 6.f, 25.f }) const;

    int getScore() const { return score; }
};