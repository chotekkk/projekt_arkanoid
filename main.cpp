#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Game.h"
#include "Menu.h"
#include "GameState.h"
#include "ScoreManager.h"

enum class AppState { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    const float winWidth = static_cast<float>(window.getSize().x);
    const float winHeight = static_cast<float>(window.getSize().y);

    Menu menu(winWidth, winHeight);
    ScoreManager scoreManager("wyniki.txt", winWidth, winHeight);
    Game game;

    AppState currentState = AppState::Menu;
    bool scoreRecorded = false;
    sf::Clock deltaClock;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up ||
                        keyPressed->scancode == sf::Keyboard::Scancode::W) {
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down ||
                             keyPressed->scancode == sf::Keyboard::Scancode::S) {
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        if (menu.getSelectedItem() == 0) {
                            game.reset();
                            scoreRecorded = false;
                            currentState = AppState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1) {
                            GameState state;
                            if (state.loadFromFile("zapis.txt")) {
                                game.applyState(state);
                                scoreRecorded = false;
                                currentState = AppState::Playing;
                                std::cout << "Gra wczytana!\n";
                            }
                            else {
                                std::cout << "Blad: nie udalo sie wczytac pliku zapis.txt!\n";
                            }
                        }
                        else if (menu.getSelectedItem() == 2) {
                            currentState = AppState::Scores;
                        }
                        else if (menu.getSelectedItem() == 3) {
                            currentState = AppState::Exiting;
                        }
                    }
                }
                else if (currentState == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && game.isFinished()) {
                        game.reset();
                        scoreRecorded = false;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::F5 && !game.isFinished()) {
                        GameState state;
                        state.capture(game.getPaletka(), game.getPilka(), game.getBloki(), game.getScore());
                        if (state.saveToFile("zapis.txt")) {
                            std::cout << "Gra zapisana!\n";
                        }
                        else {
                            std::cout << "Blad zapisu gry!\n";
                        }
                    }
                }
                else if (currentState == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        if (currentState == AppState::Exiting) {
            window.close();
            continue;
        }

        if (currentState == AppState::Playing) {
            game.update(dt);
            if (game.isFinished() && !scoreRecorded) {
                scoreManager.addScore(game.getScore(), game.isWon());
                scoreRecorded = true;
            }
        }

        window.clear(sf::Color(20, 20, 30));

        if (currentState == AppState::Menu) {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing) {
            game.render(window);
        }
        else if (currentState == AppState::Scores) {
            scoreManager.draw(window);
        }

        window.display();
    }

    return 0;
}