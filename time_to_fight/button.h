#ifndef BUTTON_H
#define BUTTON_H

#include <SFML/Graphics.hpp>
#include <string>

class Button {
    sf::RectangleShape shape;
    sf::Text text;
    sf::Color baseColor;
    sf::Color hoverColor;

public:
    Button(const std::string& label, sf::Vector2f size, sf::Vector2f position);
    static sf::Font font;

    void draw(sf::RenderWindow& window);
    void update(const sf::RenderWindow& window);
    bool isMouseOver(const sf::RenderWindow& window) const;
    bool isClicked(const sf::Event& event, const sf::RenderWindow& window) const;

    static bool loadGlobalFont(const std::string& path);
    void setSelected(bool selected);

};

#endif // BUTTON_H
