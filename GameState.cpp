#include "GameState.h"
#include <fstream>

void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones) {
    paddlePosition = { p.getX(), p.getY() };
    ballPosition = { b.getX(), b.getY() };
    ballVelocity = { b.getVx(), b.getVy() };

    blocks.clear();
    blocks.reserve(stones.size());
    for (const auto& stone : stones) {
        if (!stone.isDestroyed()) {
            sf::Vector2f pos = stone.getPosition();
            blocks.push_back({ pos.x, pos.y, stone.getHP() });
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";

    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";

    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}