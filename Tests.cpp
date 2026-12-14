#include "Tests.h"
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "Bonus.h"
#include "GameState.h"
#include "ScoreManager.h"
#include "Game.h"

#include <cmath>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace {

bool near(float a, float b, float eps = 0.001f) {
    return std::fabs(a - b) <= eps;
}

void check(bool condition, const std::string& name, int& passed, int& total) {
    ++total;
    if (condition) {
        ++passed;
        std::cout << "[PASS] " << name << "\n";
    }
    else {
        std::cout << "[FAIL] " << name << "\n";
    }
}

} // namespace

bool runAllTests() {
    int passed = 0;
    int total = 0;

    // 1. Paletka: ruch i blokada przy krawedziach
    {
        Paletka p(400.f, 540.f, 100.f, 20.f, 8.f);
        p.moveLeft();
        bool moved = near(p.getX(), 392.f);

        p.setPosition({ 10.f, 540.f });
        p.clampToBounds(800.f);
        bool leftClamped = near(p.getX(), 50.f);

        p.setPosition({ 790.f, 540.f });
        p.clampToBounds(800.f);
        bool rightClamped = near(p.getX(), 750.f);

        check(moved && leftClamped && rightClamped,
              "Paletka: ruch i blokada przy krawedziach", passed, total);
    }

    // 2. Pilka: odbicie od scian
    {
        Pilka b(10.f, 10.f, -5.f, -5.f, 8.f);
        b.move();
        b.collideWalls(800.f, 600.f);

        check(near(b.getX(), 8.f) && near(b.getVx(), 5.f) &&
              near(b.getY(), 8.f) && near(b.getVy(), 5.f),
              "Pilka: odbicie od sciany lewej i gornej", passed, total);
    }

    // 3. Pilka: kolizja z paletka i brak falszywej kolizji
    {
        Paletka p(400.f, 540.f, 100.f, 20.f, 8.f);
        Pilka hitBall(400.f, 525.f, 0.f, 4.f, 8.f);
        Pilka missBall(100.f, 525.f, 0.f, 4.f, 8.f);

        bool hit = hitBall.collidePaddle(p) && hitBall.getVy() < 0.f;
        bool miss = !missBall.collidePaddle(p) && missBall.getVy() > 0.f;

        check(hit && miss, "Pilka: odbicie od paletki i brak falszywej kolizji", passed, total);
    }

    // 4. Stone: zmniejszanie HP i zniszczenie
    {
        Stone s({ 10.f, 20.f }, { 50.f, 25.f }, 2);
        s.trafienie();
        bool afterFirst = (s.getHP() == 1 && !s.isDestroyed());
        s.trafienie();
        bool afterSecond = (s.getHP() == 0 && s.isDestroyed());

        check(afterFirst && afterSecond, "Stone: utrata HP i zniszczenie klocka", passed, total);
    }

    // 5. Bonus: polimorficzne dzialanie i wygasanie po czasie
    {
        Game game(false);
        Paletka p(400.f, 540.f, 100.f, 20.f, 8.f);
        Pilka idleBall(400.f, 300.f, 0.f, 0.f, 8.f);
        std::vector<Stone> oneStone;
        oneStone.emplace_back(sf::Vector2f(100.f, 100.f), Game::getBlockSize(), 1);

        GameState setup;
        setup.capture(p, idleBall, oneStone, 0);
        game.applyState(setup);

        std::unique_ptr<Bonus> bonus = std::make_unique<WidePaddleBonus>(sf::Vector2f(400.f, 500.f));
        float startY = bonus->getBounds().position.y;
        bonus->update();
        bool fell = bonus->getBounds().position.y > startY;

        bonus->apply(game);
        bool widened = near(game.getPaletka().getSzerokosc(), 150.f) && game.isWidePaddleActive();

        for (int i = 0; i < 85; ++i) {
            game.update(sf::seconds(0.1f));
        }
        bool expired = near(game.getPaletka().getSzerokosc(), 100.f) && !game.isWidePaddleActive();

        check(fell && widened && expired,
              "Bonus: spadanie, poszerzenie paletki i wygasniecie", passed, total);
    }

    // 6. GameState: zapis i odczyt z pliku
    {
        const std::string testFile = "test_state.tmp";
        Paletka pSrc(320.f, 540.f, 100.f, 20.f, 8.f);
        Pilka bSrc(250.f, 300.f, -4.f, 3.5f, 8.f);
        std::vector<Stone> stonesSrc;
        stonesSrc.emplace_back(sf::Vector2f(10.f, 50.f), sf::Vector2f(100.f, 25.f), 3);

        GameState saved;
        saved.capture(pSrc, bSrc, stonesSrc, 170);
        bool okSave = saved.saveToFile(testFile);

        GameState loaded;
        bool okLoad = loaded.loadFromFile(testFile);

        Paletka pDst(0.f, 0.f, 100.f, 20.f, 8.f);
        Pilka bDst(0.f, 0.f, 0.f, 0.f, 8.f);
        std::vector<Stone> stonesDst;
        loaded.apply(pDst, bDst, stonesDst, { 100.f, 25.f });

        bool restored = okSave && okLoad &&
                        near(pDst.getX(), 320.f) &&
                        near(bDst.getVx(), -4.f) &&
                        stonesDst.size() == 1 &&
                        stonesDst[0].getHP() == 3 &&
                        loaded.getScore() == 170;

        std::error_code ec;
        std::filesystem::remove(testFile, ec);

        check(restored, "GameState: zapis i odczyt stanu gry z pliku", passed, total);
    }

    // 7. ScoreManager: sortowanie wynikow i trwaly zapis
    {
        const std::string testFile = "test_scores.tmp";
        std::error_code ec;
        std::filesystem::remove(testFile, ec);

        {
            ScoreManager sm(testFile, 800.f, 600.f, false);
            sm.addScore(100, false);
            sm.addScore(500, true);
            sm.addScore(250, false);
        }

        ScoreManager reloaded(testFile, 800.f, 600.f, false);
        const auto& scores = reloaded.getScores();
        bool ok = scores.size() == 3 &&
                  scores[0].score == 500 && scores[0].status == "WYGRANA" &&
                  scores[1].score == 250 && scores[2].score == 100;

        std::filesystem::remove(testFile, ec);

        check(ok, "ScoreManager: sortowanie wynikow i trwaly zapis", passed, total);
    }

    // 8. Game: inicjalizacja planszy i sterowanie przez InputState
    {
        Game game(false);
        float startX = game.getPaletka().getX();
        game.update(sf::seconds(1.f / 60.f), InputState{ true, false });

        check(game.getBloki().size() == 42 && game.getPaletka().getX() < startX,
              "Game: 42 klocki na starcie i sterowanie przez InputState", passed, total);
    }

    // 9. Game: zbicie ostatniego klocka, punkty i wygrana
    {
        Game game(false);
        Paletka p(400.f, 540.f, 100.f, 20.f, 8.f);
        Pilka b(150.f, 134.f, 0.f, -4.f, 8.f);
        std::vector<Stone> oneStone;
        oneStone.emplace_back(sf::Vector2f(100.f, 100.f), Game::getBlockSize(), 1);

        GameState setup;
        setup.capture(p, b, oneStone, 0);
        game.applyState(setup);
        game.update(sf::seconds(1.f / 60.f));

        check(game.getBloki().empty() && game.getPilka().getVy() > 0.f &&
              game.getScore() == 30 && game.isWon(),
              "Game: zbicie ostatniego klocka, punkty (+30) i wygrana", passed, total);
    }

    // 10. Game: przegrana po spadnieciu pilki i reset
    {
        Game game(false);
        Paletka p(400.f, 540.f, 100.f, 20.f, 8.f);
        Pilka fallBall(400.f, 606.f, 0.f, 4.f, 8.f);
        std::vector<Stone> oneStone;
        oneStone.emplace_back(sf::Vector2f(100.f, 100.f), Game::getBlockSize(), 1);

        GameState setup;
        setup.capture(p, fallBall, oneStone, 50);
        game.applyState(setup);
        game.update(sf::seconds(1.f / 60.f));
        bool lost = game.isGameOver() && !game.isWon();

        game.reset();
        bool resetOk = !game.isFinished() && game.getScore() == 0 && game.getBloki().size() == 42;

        check(lost && resetOk, "Game: wykrycie przegranej i pelny reset", passed, total);
    }

    std::cout << "\nWynik testow: " << passed << " / " << total << "\n";
    return passed == total;
}