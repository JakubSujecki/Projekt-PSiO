#include "game.h"
//#include <SFML/Graphics.hpp>
//#include <SFML/Window.hpp>

Game::Game()
    :window(sf::VideoMode(800, 600), "Time to fight"){
    aktualna_mapa="mapa1.txt";
    map.loadMap(aktualna_mapa);
    //map.loadMap("mapa1.txt");
}
    void Game::run(){
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

        if(event.type==sf::Event::KeyPressed){
            switch(event.key.code)
            {
            case sf::Keyboard::Num1:
            {
                change_map("mapa1.txt"); break;
            }
            case sf::Keyboard::Num2:
            {
                change_map("mapa2.txt"); break;
            }
            case sf::Keyboard::Num3:
            {
                change_map("mapa3.txt"); break;
            }
            default: break;
            }
        }
        }
        window.clear(sf::Color::Black);
        map.draw(window);
        window.display();
    }
    }
    void Game::change_map(const std::string& mapa){
        aktualna_mapa=mapa;
        map.loadMap(mapa);
    }
