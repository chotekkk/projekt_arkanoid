#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Game.h"
#include "Menu.h"
#include "GameState.h"

enum class AppState { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    AppState currentState = AppState::Menu;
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
                            currentState = AppState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1) {
                            GameState state;
                            if (state.loadFromFile("zapis.txt")) {
                                game.resetStatus();
                                state.apply(game.getPaletka(), game.getPilka(), game.getBloki(), Game::getBlockSize());
                                currentState = AppState::Playing;
                                std::cout << "Gra wczytana!\n";
                            }
                            else {
                                std::cout << "Blad: nie udalo sie wczytac pliku zapis.txt!\n";
                            }
                        }
                        else if (menu.getSelectedItem() == 2) {
                            std::cout << "Najlepsze wyniki (w produkcji)...\n";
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
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::F5) {
                        GameState state;
                        state.capture(game.getPaletka(), game.getPilka(), game.getBloki());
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
            if (game.isGameOver()) {
                currentState = AppState::Menu;
            }
        }

        window.clear(sf::Color(20, 20, 30));

        if (currentState == AppState::Menu) {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing) {
            game.render(window);
        }

        window.display();
    }

    return 0;
}