#include "button.h"



sf::Font Button::font;

Button::Button(const std::string& label, sf::Vector2f size, sf::Vector2f position) {
    shape.setSize(size);
    shape.setPosition(position);
    baseColor = sf::Color(200, 200, 200);
    hoverColor = sf::Color(150, 150, 255);
    shape.setFillColor(baseColor);

    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(28);
    text.setFillColor(sf::Color::Black);

    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width/2, textRect.top + textRect.height/2);
    text.setPosition(
        position.x + size.x / 2,
        position.y + size.y / 2
        );
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(shape);
    window.draw(text);
}

void Button::update(const sf::RenderWindow& window) {
    if (isMouseOver(window))
        shape.setFillColor(hoverColor);
    else
        shape.setFillColor(baseColor);
}

bool Button::isMouseOver(const sf::RenderWindow& window) const {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    return shape.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos));
}

bool Button::isClicked(const sf::Event& event, const sf::RenderWindow& window) const {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        return isMouseOver(window);
    }
    return false;
}

bool Button::loadGlobalFont(const std::string& path) {
    return font.loadFromFile(path);
}
