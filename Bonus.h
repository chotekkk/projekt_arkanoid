#pragma once
#include <SFML/Graphics.hpp>

class Game;

class Bonus {
protected:
    sf::RectangleShape m_shape;
    float m_speed;
    bool m_active = true;

public:
    Bonus(sf::Vector2f startPos, sf::Color color, float speed = 3.f);
    virtual ~Bonus() = default;

    void update();
    void draw(sf::RenderTarget& target) const;

    virtual void apply(Game& game) = 0;

    sf::FloatRect getBounds() const { return m_shape.getGlobalBounds(); }
    bool isActive() const { return m_active; }
    void deactivate() { m_active = false; }
    bool isOutOfBounds(float height) const;
};

class WidePaddleBonus : public Bonus {
private:
    static constexpr float EXTRA_WIDTH = 50.f;
    static constexpr float DURATION_SEC = 8.f;

public:
    explicit WidePaddleBonus(sf::Vector2f startPos);
    void apply(Game& game) override;
};