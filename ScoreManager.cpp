#include "ScoreManager.h"
#include <algorithm>
#include <fstream>
#include <iostream>

ScoreManager::ScoreManager(const std::string& filename, float width, float height, bool loadAssets)
    : m_filename(filename), m_width(width), m_height(height)
{
    if (loadAssets) {
        m_fontLoaded = m_font.openFromFile("arial.ttf");
        if (!m_fontLoaded) {
            std::cerr << "Blad: ScoreManager nie mogl zaladowac czcionki arial.ttf!\n";
        }
    }

    load();
    rebuildTexts();
}

void ScoreManager::load() {
    m_scores.clear();
    std::ifstream file(m_filename);
    if (!file.is_open()) return;

    ScoreEntry entry{};
    while (file >> entry.score >> entry.status) {
        m_scores.push_back(entry);
    }

    std::stable_sort(m_scores.begin(), m_scores.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) { return a.score > b.score; });

    if (m_scores.size() > MAX_SCORES) {
        m_scores.resize(MAX_SCORES);
    }
}

void ScoreManager::save() const {
    std::ofstream file(m_filename);
    if (!file.is_open()) return;

    for (const auto& entry : m_scores) {
        file << entry.score << " " << entry.status << "\n";
    }
}

void ScoreManager::addScore(int score, bool won) {
    m_scores.push_back({ score, won ? "WYGRANA" : "PRZEGRANA" });

    std::stable_sort(m_scores.begin(), m_scores.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) { return a.score > b.score; });

    if (m_scores.size() > MAX_SCORES) {
        m_scores.resize(MAX_SCORES);
    }

    save();
    rebuildTexts();
}

void ScoreManager::rebuildTexts() {
    m_texts.clear();
    if (!m_fontLoaded) return;

    auto makeCenteredText = [&](const std::string& str, unsigned int size,
                                sf::Color color, float yPos, bool bold = false) {
        sf::Text t(m_font, str, size);
        t.setFillColor(color);
        if (bold) {
            t.setStyle(sf::Text::Bold);
        }
        sf::FloatRect bounds = t.getLocalBounds();
        t.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
        });
        t.setPosition({ m_width / 2.f, yPos });
        return t;
    };

    m_texts.push_back(makeCenteredText("NAJLEPSZE WYNIKI (TOP 10)", 34, sf::Color::Cyan, 55.f, true));

    if (m_scores.empty()) {
        m_texts.push_back(makeCenteredText("Brak zapisanych wynikow", 24, sf::Color::White, 270.f));
    }
    else {
        for (std::size_t i = 0; i < m_scores.size(); ++i) {
            std::string line = std::to_string(i + 1) + ".  "
                             + std::to_string(m_scores[i].score) + " pkt   ["
                             + m_scores[i].status + "]";
            sf::Color color = (m_scores[i].status == "WYGRANA")
                            ? sf::Color::Green
                            : sf::Color::White;
            m_texts.push_back(makeCenteredText(line, 24, color, 120.f + static_cast<float>(i) * 38.f));
        }
    }

    m_texts.push_back(makeCenteredText("Nacisnij ESC, aby wrocic do menu", 20, sf::Color(180, 180, 180), m_height - 45.f));
}

void ScoreManager::draw(sf::RenderTarget& target) const {
    if (!m_fontLoaded) return;

    for (const auto& text : m_texts) {
        target.draw(text);
    }
}