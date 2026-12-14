#pragma once
#include <SFML/Graphics.hpp>
#include <cstddef>
#include <string>
#include <vector>

struct ScoreEntry {
    int score;
    std::string status;
};

class ScoreManager {
private:
    static constexpr std::size_t MAX_SCORES = 10;

    std::string m_filename;
    float m_width;
    float m_height;
    std::vector<ScoreEntry> m_scores;

    sf::Font m_font;
    bool m_fontLoaded = false;
    std::vector<sf::Text> m_texts;

    void load();
    void save() const;
    void rebuildTexts();

public:
    ScoreManager(const std::string& filename, float width, float height, bool loadAssets = true);

    void addScore(int score, bool won);
    void draw(sf::RenderTarget& target) const;

    const std::vector<ScoreEntry>& getScores() const { return m_scores; }
};