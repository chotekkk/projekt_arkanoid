#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "Bonus.h"
#include "GameState.h"
#include "ScoreManager.h"
#include "Game.h"

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

using Catch::Approx;

namespace {

struct TempFileGuard {
    std::string path;

    explicit TempFileGuard(std::string filePath) : path(std::move(filePath)) {}

    ~TempFileGuard() {
        std::error_code ec;
        std::filesystem::remove(path, ec);
    }
};

}

TEST_CASE("Paletka: ruch i blokada przy krawedziach", "[paletka]") {
    Paletka p(400.f, 540.f, 100.f, 20.f, 8.f);

    SECTION("Ruch w lewo przesuwa paletke o zadana predkosc") {
        p.moveLeft();
        CHECK(p.getX() == Approx(392.f).margin(0.001f));
    }

    SECTION("clampToBounds zatrzymuje paletke przy lewej i prawej krawedzi") {
        p.setPosition({ 10.f, 540.f });
        p.clampToBounds(800.f);
        CHECK(p.getX() == Approx(50.f).margin(0.001f));

        p.setPosition({ 790.f, 540.f });
        p.clampToBounds(800.f);
        CHECK(p.getX() == Approx(750.f).margin(0.001f));
    }
}

TEST_CASE("Pilka: odbicie od sciany lewej i gornej", "[pilka]") {
    Pilka b(10.f, 10.f, -5.f, -5.f, 8.f);
    b.move();
    b.collideWalls(800.f);

    CHECK(b.getX() == Approx(8.f).margin(0.001f));
    CHECK(b.getVx() == Approx(5.f).margin(0.001f));
    CHECK(b.getY() == Approx(8.f).margin(0.001f));
    CHECK(b.getVy() == Approx(5.f).margin(0.001f));
}

TEST_CASE("Pilka: odbicie od paletki i brak falszywej kolizji", "[pilka]") {
    Paletka p(400.f, 540.f, 100.f, 20.f, 8.f);

    SECTION("Pilka nad paletka odbija sie w gore") {
        Pilka hitBall(400.f, 525.f, 0.f, 4.f, 8.f);
        REQUIRE(hitBall.collidePaddle(p));
        CHECK(hitBall.getVy() < 0.f);
    }

    SECTION("Pilka poza zasiegiem paletki nie wywoluje kolizji") {
        Pilka missBall(100.f, 525.f, 0.f, 4.f, 8.f);
        REQUIRE_FALSE(missBall.collidePaddle(p));
        CHECK(missBall.getVy() > 0.f);
    }
}

TEST_CASE("Stone: utrata HP i zniszczenie klocka", "[stone]") {
    Stone s({ 10.f, 20.f }, { 50.f, 25.f }, 2);

    s.trafienie();
    REQUIRE(s.getHP() == 1);
    REQUIRE_FALSE(s.isDestroyed());

    s.trafienie();
    REQUIRE(s.getHP() == 0);
    REQUIRE(s.isDestroyed());
}

TEST_CASE("Bonus: spadanie, poszerzenie paletki i wygasniecie", "[bonus][game]") {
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
    CHECK(bonus->getBounds().position.y > startY);

    bonus->apply(game);
    REQUIRE(game.getPaletka().getSzerokosc() == Approx(150.f).margin(0.001f));
    REQUIRE(game.isWidePaddleActive());

    for (int i = 0; i < 85; ++i) {
        game.update(sf::seconds(0.1f));
    }

    CHECK(game.getPaletka().getSzerokosc() == Approx(100.f).margin(0.001f));
    CHECK_FALSE(game.isWidePaddleActive());
}

TEST_CASE("GameState: zapis i odczyt stanu gry z pliku", "[gamestate]") {
    const std::string testFile = "test_state.tmp";
    TempFileGuard cleanup(testFile);

    Paletka pSrc(320.f, 540.f, 100.f, 20.f, 8.f);
    Pilka bSrc(250.f, 300.f, -4.f, 3.5f, 8.f);
    std::vector<Stone> stonesSrc;
    stonesSrc.emplace_back(sf::Vector2f(10.f, 50.f), sf::Vector2f(100.f, 25.f), 3);

    GameState saved;
    saved.capture(pSrc, bSrc, stonesSrc, 170);
    REQUIRE(saved.saveToFile(testFile));

    GameState loaded;
    REQUIRE(loaded.loadFromFile(testFile));

    Paletka pDst(0.f, 0.f, 100.f, 20.f, 8.f);
    Pilka bDst(0.f, 0.f, 0.f, 0.f, 8.f);
    std::vector<Stone> stonesDst;
    loaded.apply(pDst, bDst, stonesDst, { 100.f, 25.f });

    CHECK(pDst.getX() == Approx(320.f).margin(0.001f));
    CHECK(bDst.getVx() == Approx(-4.f).margin(0.001f));
    REQUIRE(stonesDst.size() == 1);
    CHECK(stonesDst[0].getHP() == 3);
    CHECK(loaded.getScore() == 170);
}

TEST_CASE("ScoreManager: sortowanie wynikow i trwaly zapis", "[scores]") {
    const std::string testFile = "test_scores.tmp";
    std::error_code ec;
    std::filesystem::remove(testFile, ec);
    TempFileGuard cleanup(testFile);

    {
        ScoreManager sm(testFile, 800.f, 600.f, false);
        sm.addScore(100, false);
        sm.addScore(500, true);
        sm.addScore(250, false);
    }

    ScoreManager reloaded(testFile, 800.f, 600.f, false);
    const auto& scores = reloaded.getScores();

    REQUIRE(scores.size() == 3);
    CHECK(scores[0].score == 500);
    CHECK(scores[0].status == "WYGRANA");
    CHECK(scores[1].score == 250);
    CHECK(scores[2].score == 100);
}

TEST_CASE("Game: 42 klocki na starcie i sterowanie przez InputState", "[game]") {
    Game game(false);
    float startX = game.getPaletka().getX();
    game.update(sf::seconds(1.f / 60.f), InputState{ true, false });

    CHECK(game.getBloki().size() == 42);
    CHECK(game.getPaletka().getX() < startX);
}

TEST_CASE("Game: zbicie ostatniego klocka, punkty (+30) i wygrana", "[game]") {
    Game game(false);
    Paletka p(400.f, 540.f, 100.f, 20.f, 8.f);
    Pilka b(150.f, 134.f, 0.f, -4.f, 8.f);
    std::vector<Stone> oneStone;
    oneStone.emplace_back(sf::Vector2f(100.f, 100.f), Game::getBlockSize(), 1);

    GameState setup;
    setup.capture(p, b, oneStone, 0);
    game.applyState(setup);
    game.update(sf::seconds(1.f / 60.f));

    CHECK(game.getBloki().empty());
    CHECK(game.getPilka().getVy() > 0.f);
    CHECK(game.getScore() == 30);
    CHECK(game.isWon());
}

TEST_CASE("Game: wykrycie przegranej i pelny reset", "[game]") {
    Game game(false);
    Paletka p(400.f, 540.f, 100.f, 20.f, 8.f);
    Pilka fallBall(400.f, 606.f, 0.f, 4.f, 8.f);
    std::vector<Stone> oneStone;
    oneStone.emplace_back(sf::Vector2f(100.f, 100.f), Game::getBlockSize(), 1);

    GameState setup;
    setup.capture(p, fallBall, oneStone, 50);
    game.applyState(setup);
    game.update(sf::seconds(1.f / 60.f));

    REQUIRE(game.isGameOver());
    REQUIRE_FALSE(game.isWon());

    game.reset();

    CHECK_FALSE(game.isFinished());
    CHECK(game.getScore() == 0);
    CHECK(game.getBloki().size() == 42);
}