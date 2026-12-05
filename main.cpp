#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Game.h"
#include "Menu.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == GameState::Menu) {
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
                            currentState = GameState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1) {
                            std::cout << "Najlepsze wyniki (w produkcji)...\n";
                            currentState = GameState::Scores;
                        }
                        else if (menu.getSelectedItem() == 2) {
                            currentState = GameState::Exiting;
                        }
                    }
                }
                else if (currentState == GameState::Playing || currentState == GameState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = GameState::Menu;
                    }
                }
            }
        }

        if (currentState == GameState::Exiting) {
            window.close();
            continue;
        }

        if (currentState == GameState::Playing) {
            game.update(dt);
            if (game.isGameOver()) {
                currentState = GameState::Menu;
            }
        }

        window.clear(sf::Color(20, 20, 30));

        if (currentState == GameState::Menu) {
            menu.draw(window);
        }
        else if (currentState == GameState::Playing) {
            game.render(window);
        }

        window.display();
    }

    return 0;
}