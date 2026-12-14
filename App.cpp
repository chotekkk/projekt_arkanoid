#include "App.h"
#include "GameState.h"
#include <iostream>
#include <optional>

Application::Application()
    : m_window(sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "Arkanoid"),
      m_menu(static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)),
      m_scoreManager("wyniki.txt", static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)),
      m_game()
{
    m_window.setFramerateLimit(60);
}

void Application::run() {
    sf::Clock deltaClock;

    while (m_window.isOpen()) {
        sf::Time dt = deltaClock.restart();
        processEvents();

        if (m_currentState == AppState::Exiting) {
            m_window.close();
            continue;
        }

        update(dt);
        render();
    }
}

void Application::processEvents() {
    while (const std::optional<sf::Event> event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (m_currentState == AppState::Menu) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Up ||
                    keyPressed->scancode == sf::Keyboard::Scancode::W) {
                    m_menu.przesunG();
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Down ||
                         keyPressed->scancode == sf::Keyboard::Scancode::S) {
                    m_menu.przesunD();
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                    if (m_menu.getSelectedItem() == 0) {
                        m_game.reset();
                        m_scoreRecorded = false;
                        m_currentState = AppState::Playing;
                    }
                    else if (m_menu.getSelectedItem() == 1) {
                        GameState state;
                        if (state.loadFromFile("zapis.txt")) {
                            m_game.applyState(state);
                            m_scoreRecorded = false;
                            m_currentState = AppState::Playing;
                            std::cout << "Gra wczytana!\n";
                        }
                        else {
                            std::cout << "Blad: nie udalo sie wczytac pliku zapis.txt!\n";
                        }
                    }
                    else if (m_menu.getSelectedItem() == 2) {
                        m_currentState = AppState::Scores;
                    }
                    else if (m_menu.getSelectedItem() == 3) {
                        m_currentState = AppState::Exiting;
                    }
                }
            }
            else if (m_currentState == AppState::Playing) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                    m_currentState = AppState::Menu;
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && m_game.isFinished()) {
                    m_game.reset();
                    m_scoreRecorded = false;
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::F5 && !m_game.isFinished()) {
                    GameState state;
                    state.capture(m_game.getPaletka(), m_game.getPilka(), m_game.getBloki(), m_game.getScore());
                    if (state.saveToFile("zapis.txt")) {
                        std::cout << "Gra zapisana!\n";
                    }
                    else {
                        std::cout << "Blad zapisu gry!\n";
                    }
                }
            }
            else if (m_currentState == AppState::Scores) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                    m_currentState = AppState::Menu;
                }
            }
        }
    }
}

void Application::update(sf::Time dt) {
    if (m_currentState != AppState::Playing) return;

    InputState input;
    input.moveLeft = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
                     sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
    input.moveRight = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
                      sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);

    m_game.update(dt, input);
    if (m_game.isFinished() && !m_scoreRecorded) {
        m_scoreManager.addScore(m_game.getScore(), m_game.isWon());
        m_scoreRecorded = true;
    }
}

void Application::render() {
    m_window.clear(sf::Color(20, 20, 30));

    if (m_currentState == AppState::Menu) {
        m_menu.draw(m_window);
    }
    else if (m_currentState == AppState::Playing) {
        m_game.render(m_window);
    }
    else if (m_currentState == AppState::Scores) {
        m_scoreManager.draw(m_window);
    }

    m_window.display();
}