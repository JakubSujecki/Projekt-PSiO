#include "game.h"
//#include <SFML/Graphics.hpp>
//#include <SFML/Window.hpp>

Game::Game()
    :window(sf::VideoMode(800, 600), "Time to fight"){
    map.loadMap("mapa1.txt");
}
    void Game::run(){
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        window.clear(sf::Color::Black);
        map.draw(window);
        window.display();
    }
    }
