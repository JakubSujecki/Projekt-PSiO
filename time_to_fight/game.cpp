#include "game.h"
//#include <SFML/Graphics.hpp>
//#include <SFML/Window.hpp>

Game::Game()
    :window(sf::VideoMode(800, 600), "Time to fight"){
    aktualna_mapa="mapa1.txt";
    map.loadMap(aktualna_mapa);
    //map.loadMap("mapa1.txt");
    createMainMenu();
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
        if (showMainMenu) {
            for (auto& btn : menuButtons)
                btn.update(window);
            drawMainMenu();
        } else {
            map.draw(window);
        }
        window.display();
    }
    }
    void Game::createMainMenu() {
        menuButtons.clear();
        menuButtons.emplace_back("Nowa gra", sf::Vector2f(200, 50), sf::Vector2f(300, 150));
        menuButtons.emplace_back("Wczytaj gre", sf::Vector2f(200, 50), sf::Vector2f(300, 220));
        menuButtons.emplace_back("Tablica wynikow", sf::Vector2f(200, 50), sf::Vector2f(300, 290));
        menuButtons.emplace_back("Wyjscie", sf::Vector2f(200, 50), sf::Vector2f(300, 360));
    }
    void Game::drawMainMenu() {
        for (auto& btn : menuButtons)
            btn.draw(window);
    }
    void Game::handleMenuEvents(const sf::Event& event) {
        for (size_t i = 0; i < menuButtons.size(); ++i) {
            if (menuButtons[i].isClicked(event, window)) {
                if (i == 0) showMainMenu = false;
                if (i == 3) window.close();
            }
        }
    }
    void Game::change_map(const std::string& mapa){
        aktualna_mapa=mapa;
        map.loadMap(mapa);
    }
