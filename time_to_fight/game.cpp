#include "game.h"
#include "iostream"
//#include <SFML/Graphics.hpp>
//#include <SFML/Window.hpp>

Game::Game()
    :window(sf::VideoMode(800, 600), "Time to fight"),
    mapButtons(), difficultyButtons(), startGameButton("Rozpocznij gre", sf::Vector2f(180, 50), sf::Vector2f(260, 350))
{
    if (!menuBackgroundTexture.loadFromFile("bg_10.png")) {
        std::cout << "Nie można załadować tła menu!" << std::endl;
    }
    menuBackgroundSprite.setTexture(menuBackgroundTexture);

    gameTitleText.setFont(Button::font);
    gameTitleText.setString("Time to Fight");
    gameTitleText.setCharacterSize(64);
    gameTitleText.setFillColor(sf::Color::Black);
    sf::FloatRect titleRect = gameTitleText.getLocalBounds();
    gameTitleText.setOrigin(titleRect.left + titleRect.width / 2, titleRect.top + titleRect.height / 2);
    gameTitleText.setPosition(400, 80);

    aktualna_mapa="mapa1.txt";
    map.loadMap(aktualna_mapa);
    createMainMenu();
    createMapAndDifficultyMenu();
}
    void Game::run(){
        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed)
                    window.close();

                switch (menuState) {
                case MenuState::MainMenu:
                    handleMenuEvents(event);
                    break;
                case MenuState::MapAndDifficultySelect:
                    handleMapAndDifficultyEvents(event);
                    break;
                case MenuState::InGame:
                    break;
                }
            }
            window.clear(sf::Color::Black);
            switch (menuState) {
            case MenuState::MainMenu:
                for (auto& btn : menuButtons)
                    btn.update(window);
                drawMainMenu();
                break;
            case MenuState::MapAndDifficultySelect:
                for (auto& btn : mapButtons)
                    btn.update(window);
                for (auto& btn : difficultyButtons)
                    btn.update(window);
                startGameButton.update(window);
                drawMapAndDifficultyMenu();
                break;
            case MenuState::InGame:
                map.draw(window);
                break;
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
        window.draw(menuBackgroundSprite);
        window.draw(gameTitleText);
        for (auto& btn : menuButtons)
            btn.draw(window);
    }
    void Game::handleMenuEvents(const sf::Event& event) {
        for (size_t i = 0; i < menuButtons.size(); ++i) {
            if (menuButtons[i].isClicked(event, window)) {
                if (i == 0) menuState = MenuState::MapAndDifficultySelect;
                if (i == 3) window.close();
            }
        }
    }
    void Game::createMapAndDifficultyMenu() {
        mapButtons.clear();
        mapButtons.emplace_back("Mapa 1", sf::Vector2f(150, 40), sf::Vector2f(150, 120));
        mapButtons.emplace_back("Mapa 2", sf::Vector2f(150, 40), sf::Vector2f(150, 180));
        mapButtons.emplace_back("Mapa 3", sf::Vector2f(150, 40), sf::Vector2f(150, 240));

        difficultyButtons.clear();
        difficultyButtons.emplace_back("Latwy", sf::Vector2f(120, 40), sf::Vector2f(400, 120));
        difficultyButtons.emplace_back("Normalny", sf::Vector2f(120, 40), sf::Vector2f(400, 180));
        difficultyButtons.emplace_back("Trudny", sf::Vector2f(120, 40), sf::Vector2f(400, 240));

        backButton = Button("Powrot", sf::Vector2f(140, 40), sf::Vector2f(30, 500));

        selectedMap = 0;
        selectedDifficulty = 0;
    }
    void Game::drawMapAndDifficultyMenu() {
        window.draw(menuBackgroundSprite);
        window.draw(gameTitleText);
        for (size_t i = 0; i < mapButtons.size(); ++i) {
            if (i == selectedMap)
                mapButtons[i].setSelected(true);
            else
                mapButtons[i].setSelected(false);
            mapButtons[i].draw(window);
        }
        for (size_t i = 0; i < difficultyButtons.size(); ++i) {
            if (i == selectedDifficulty)
                difficultyButtons[i].setSelected(true);
            else
                difficultyButtons[i].setSelected(false);
            difficultyButtons[i].draw(window);
        }
        startGameButton.draw(window);
        backButton.draw(window);
    }
    void Game::handleMapAndDifficultyEvents(const sf::Event& event) {
        for (size_t i = 0; i < mapButtons.size(); ++i) {
            if (mapButtons[i].isClicked(event, window))
                selectedMap = i;
        }
        for (size_t i = 0; i < difficultyButtons.size(); ++i) {
            if (difficultyButtons[i].isClicked(event, window))
                selectedDifficulty = i;
        }
        if (startGameButton.isClicked(event, window)) {
            std::vector<std::string> mapFiles = { "mapa1.txt", "mapa2.txt", "mapa3.txt" };
            aktualna_mapa = mapFiles[selectedMap];
            map.loadMap(aktualna_mapa);
            menuState = MenuState::InGame;
        }
        if (backButton.isClicked(event, window)) {
            menuState = MenuState::MainMenu;
        }
    }
    /*void Game::change_map(const std::string& mapa){
        aktualna_mapa=mapa;
        map.loadMap(mapa);
    }
    */
