#pragma once
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Menu.h"
#include "ScoreManager.h"

enum class AppState { Menu, Playing, Scores, Exiting };

class Application {
private:
    static constexpr unsigned int WINDOW_WIDTH = 800;
    static constexpr unsigned int WINDOW_HEIGHT = 600;

    sf::RenderWindow m_window;
    Menu m_menu;
    ScoreManager m_scoreManager;
    Game m_game;

    AppState m_currentState = AppState::Menu;
    bool m_scoreRecorded = false;

    void processEvents();
    void update(sf::Time dt);
    void render();

public:
    Application();
    void run();
};