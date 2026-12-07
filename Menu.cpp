#include "Menu.h"
#include <iostream>

Menu::Menu(float width, float height) {
    if (!font.openFromFile("arial.ttf")) {
        std::cerr << "Blad: nie udalo sie zaladowac czcionki arial.ttf!\n";
        return;
    }

    sf::Text t(font);

    t.setFillColor(sf::Color::Cyan);
    t.setStyle(sf::Text::Bold);
    t.setString("Nowa gra");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 1.f));
    menu.push_back(t);

    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Wczytaj gre");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 2.f));
    menu.push_back(t);

    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Ostatnie wyniki");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 3.f));
    menu.push_back(t);

    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Wyjscie");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 4.f));
    menu.push_back(t);
}

void Menu::draw(sf::RenderWindow& window) {
    for (const auto& item : menu) {
        window.draw(item);
    }
}

void Menu::przesunG() {
    if (menu.empty()) return;

    if (selectedItem >= 0 && selectedItem < static_cast<int>(menu.size())) {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem--;
        if (selectedItem < 0)
            selectedItem = static_cast<int>(menu.size()) - 1;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

void Menu::przesunD() {
    if (menu.empty()) return;

    if (selectedItem >= 0 && selectedItem < static_cast<int>(menu.size())) {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem++;
        if (selectedItem >= static_cast<int>(menu.size()))
            selectedItem = 0;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}