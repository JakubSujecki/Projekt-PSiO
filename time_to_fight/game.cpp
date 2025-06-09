#include "game.h"
#include "iostream"
#include <fstream>
#include <random>
#include <algorithm>

//#include <SFML/Graphics.hpp>
//#include <SFML/Window.hpp>
sf::Vector2i getRandomSpawnPos(const std::vector<sf::Vector2i>& forbidden, int mapWidth, int mapHeight, Map_Loader& map) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> disX(0, mapWidth - 1);
    std::uniform_int_distribution<> disY(0, mapHeight - 1);

    while (true) {
        int x = disX(gen);
        int y = disY(gen);
        sf::Vector2i pos(x, y);
        if (!map.isWalkable(x, y)) continue;
        if (std::find(forbidden.begin(), forbidden.end(), pos) != forbidden.end()) continue;
        return pos;
    }
}

Game::Game()
    :window(sf::VideoMode(800, 680), "Time to fight"),
    mapButtons(), difficultyButtons(), startGameButton("Rozpocznij gre", sf::Vector2f(240, 50), sf::Vector2f(280, 350))
{
    if (!menuBackgroundTexture.loadFromFile("bg_10.png")) {
        std::cout << "Nie mozna zaladować tla menu!" << std::endl;
    }
    menuBackgroundSprite.setTexture(menuBackgroundTexture);

    if (!knightTexture.loadFromFile("knight_attack.png"))
        std::cout << "Nie mozna zaladowac knight_attack.png!" << std::endl;
    if (!mageTexture.loadFromFile("mage_attack.png"))
        std::cout << "Nie mozna zaladowac mage_attack.png!" << std::endl;
    if (!archerTexture.loadFromFile("archer_attack.png"))
        std::cout << "Nie mozna zaladowac archer_attack.png!" << std::endl;
    if (!enemyTexture.loadFromFile("enemy_attack.png"))
        std::cout << "Nie mozna zaladowac enemy_attack.png!" << std::endl;

    gameTitleText.setFont(Button::font);
    gameTitleText.setString("Time to Fight");
    gameTitleText.setCharacterSize(48);
    gameTitleText.setFillColor(sf::Color::Black);
    sf::FloatRect titleRect = gameTitleText.getLocalBounds();
    gameTitleText.setOrigin(titleRect.left + titleRect.width / 2, titleRect.top + titleRect.height / 2);
    gameTitleText.setPosition(400, 80);

    aktualna_mapa="mapa1.txt";
    map.loadMap(aktualna_mapa);
    createMainMenu();
    createMapAndDifficultyMenu();
    units.clear();
    loadScores();
/*
    auto knight = std::make_unique<Knight>();
    knight->setBoardPosition(sf::Vector2i(1, 1), map.getTileScaleX(), map.getTileScaleY());
    units.push_back(std::move(knight));
    selectedUnit = 0;

    auto mage = std::make_unique<Mage>();
    mage->setBoardPosition(sf::Vector2i(3, 3), map.getTileScaleX(), map.getTileScaleY());
    units.push_back(std::move(mage));

    auto archer = std::make_unique<Archer>();
    archer->setBoardPosition(sf::Vector2i(5, 5), map.getTileScaleX(), map.getTileScaleY());
    units.push_back(std::move(archer));

    auto enemy = std::make_unique<Enemy>();
    enemy->setBoardPosition(sf::Vector2i(7, 2), map.getTileScaleX(), map.getTileScaleY());
    units.push_back(std::move(enemy));
*/
    float statusBarY = window.getSize().y - 80;
    statusBarButtons.emplace_back("Zapisz", sf::Vector2f(130, 48), sf::Vector2f(30, statusBarY + 16));
    statusBarButtons.emplace_back("Powrot", sf::Vector2f(130, 48), sf::Vector2f(180, statusBarY + 16));
    statusBarButtons.emplace_back("Zakoncz ture", sf::Vector2f(170, 48), sf::Vector2f(330, statusBarY + 16));
}

void Game::drawAttackTargets(sf::RenderWindow& window, Unit* attacker, const std::vector<std::unique_ptr<Unit>>& units, float skala_x, float skala_y) {
    if (!attacker) return;
    int range = attacker->getRange();
    sf::Vector2i attackerPos = attacker->getBoardPosition();
    int attackerOwner = attacker->getOwner();

    sf::RectangleShape highlight(sf::Vector2f(32 * skala_x, 32 * skala_y));
    highlight.setFillColor(sf::Color(255, 0, 0, 120));

    for (const auto& unit : units) {
        if (!unit) continue;
        if (unit->getOwner() == attackerOwner) continue;

        sf::Vector2i targetPos = unit->getBoardPosition();
        int dist = std::abs(targetPos.x - attackerPos.x) + std::abs(targetPos.y - attackerPos.y);
        if (dist <= range) {
            highlight.setPosition(targetPos.x * 32 * skala_x, targetPos.y * 32 * skala_y);
            window.draw(highlight);
        }
    }
}
void Game::saveGame() {
    std::ofstream file("save.txt");
    if (!file.is_open()) return;

    file << aktualna_mapa << std::endl;

    file << currentPlayerTurn << " " << movesLeft << std::endl;

    file << units.size() << std::endl;
    for (const auto& unit : units) {
        file << unit->getType() << " "
             << unit->getBoardPosition().x << " "
             << unit->getBoardPosition().y << " "
             << unit->getHp() << " "
             << unit->getHasMovedThisTurn() << std::endl;
    }
}

void Game::loadGame() {
    std::ifstream file("save.txt");
    if (!file.is_open()) return;

    std::getline(file, aktualna_mapa);
    map.loadMap(aktualna_mapa);

    file >> currentPlayerTurn >> movesLeft ;

    size_t count;
    file >> count;
    units.clear();

    for (size_t i = 0; i < count; ++i) {
        std::string type;
        int x, y, hp;
        bool hasMoved;
        file >> type >> x >> y >> hp >> hasMoved;

        std::unique_ptr<Unit> unit;
        if (type == "Knight") unit = std::make_unique<Knight>();
        else if (type == "Mage") unit = std::make_unique<Mage>();
        else if (type == "Archer") unit = std::make_unique<Archer>();
        else if (type == "Enemy") unit = std::make_unique<Enemy>();
        else continue;

        unit->setBoardPosition({x, y}, map.getTileScaleX(), map.getTileScaleY());
        unit->setHp(hp);
        unit->setHasMovedThisTurn(hasMoved);
        units.push_back(std::move(unit));
    }
}
void Game::saveScores() {
    std::ofstream file("scores.txt");
    if (!file.is_open()) return;
    file << wins << " " << defeats << std::endl;
}

void Game::loadScores() {
    std::ifstream file("scores.txt");
    if (!file.is_open()) return;
    file >> wins >> defeats;
}

    void Game::run(){
        sf::Clock clock;
        while (window.isOpen()) {
            float deltaTime = clock.restart().asSeconds();

            for (auto& unit : units)
                unit->update(deltaTime);
            for (int i = 0; i < popups.size();) {
                popups[i].position.y -= 60 * deltaTime;
                popups[i].timer += deltaTime;
                if (popups[i].timer > 1.0f) {
                    popups.erase(popups.begin() + i);
                } else {
                    ++i;
                }
            }
            checkGameEnd();
            for (int i = 0; i < units.size(); ) {
                if (units[i]->getIsDying() && units[i]->getIsDeadAnimFinished()) {
                    units.erase(units.begin() + i);
                } else {
                    ++i;
                }
            }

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
                case MenuState::Scoreboard:
                    if (backButton.isClicked(event, window)) {
                        menuState = MenuState::MainMenu;
                    }
                    break;
                case MenuState::Instruction:
                    if (backButton.isClicked(event, window)) {
                        menuState = MenuState::MainMenu;
                    }
                    break;

                case MenuState::InGame:
                    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                        sf::Vector2i mousePixelPos = sf::Mouse::getPosition(window);
                        for (int i = 0; i < statusBarButtons.size(); ++i) {
                            if (statusBarButtons[i].isClicked(event, window)) {
                                if (i == 0) {
                                    saveGame();
                                    std::cout << "Stan gry zapisany!" << std::endl;
                                }
                                if (i == 1) {
                                    menuState = MenuState::MainMenu;
                                }
                                if (i == 2) {
                                    currentPlayerTurn = (currentPlayerTurn + 1) % 2;
                                    for (auto& u : units)
                                        if (u && u->getOwner() == currentPlayerTurn)
                                            u->setHasMovedThisTurn(false);
                                    if (currentPlayerTurn == 1) {
                                        processEnemyTurn();
                                        currentPlayerTurn = 0;
                                        for (auto& u : units) {
                                            if (u) u->setHasMovedThisTurn(false);
                                        }
                                    }
                                }
                                break;
                            }
                        }
                        for (int i = 0; i < units.size(); ++i) {
                            auto& unit = units[i];
                            if (unit && unit->getGlobalBounds().contains(static_cast<float>(mousePixelPos.x), static_cast<float>(mousePixelPos.y))) {
                                if (unit->getOwner() == currentPlayerTurn && !unit->getHasMovedThisTurn()) {
                                for (auto& u : units) if (u) u->setSelected(false);
                                unit->setSelected(true);
                                selectedUnit = i;
                                } else if (unit->getOwner() == currentPlayerTurn && unit->getHasMovedThisTurn()) {
                                    std::cout << "Ta jednostka juz wykonala ruch w tej turze!" << std::endl;
                                } else {
                                    std::cout << "Nie mozesz wybrac tej jednostki w tej turze!" << std::endl;
                                }
                                break;
                            }
                        }
                        if (selectedUnit >= 0 && selectedUnit < units.size() && units[selectedUnit] && mousePixelPos.y < window.getSize().y - 80) {
                            Unit* unit = units[selectedUnit].get();
                            if (!unit->getIsMoving()) {
                                if (unit->getOwner() != currentPlayerTurn) {
                                    std::cout << "To nie jest tura tej jednostki!" << std::endl;
                                    break;
                                }
                                int mapW = map.getMapWidth();
                                int mapH = map.getMapHeight();
                                float skala_x = map.getTileScaleX();
                                float skala_y = map.getTileScaleY();

                                sf::Vector2i mousePixelPos = sf::Mouse::getPosition(window);
                                int clickedX = static_cast<int>(mousePixelPos.x / (32 * skala_x));
                                int clickedY = static_cast<int>(mousePixelPos.y / (32 * skala_y));

                                if (clickedX >= 0 && clickedX < mapW && clickedY >= 0 && clickedY < mapH && map.isWalkable(clickedX, clickedY)) {
                                    sf::Vector2i unitPos = unit->getBoardPosition();
                                    int dx = clickedX - unitPos.x;
                                    int dy = clickedY - unitPos.y;
                                    if ((abs(dx) == 1 && dy == 0) || (abs(dy) == 1 && dx == 0)) {
                                        unit->move(dx, dy, mapW, mapH, skala_x, skala_y);
                                        unit->setHasMovedThisTurn(true);
                                        unit->setSelected(false);
                                        selectedUnit = -1;

                                        if (hpBonusVisible) {
                                            sf::Vector2i newPos = unit->getBoardPosition();
                                            if (newPos == hpBonusPos && unit->getOwner() == 0) {
                                                unit->setHp(unit->getHp() + 20);
                                                hpBonusVisible = false;
                                                popups.push_back(DamagePopup(
                                                    unit->getPosition() + sf::Vector2f(0, -10),
                                                    "+20HP", sf::Color::Green
                                                    ));
                                            }
                                        }
                                        if (moveBonusVisible) {
                                            sf::Vector2i newPos = unit->getBoardPosition();
                                            if (newPos == moveBonusPos && unit->getOwner() == 0) {
                                                unit->setHasMovedThisTurn(false);
                                                moveBonusVisible = false;
                                                popups.push_back(DamagePopup(
                                                    unit->getPosition() + sf::Vector2f(0, -40),
                                                    "+1", sf::Color::Blue
                                                    ));

                                            }
                                        }

                                    }
                                }

                            }
                            break;
                        } else {
                            for(auto& u : units) if (u) u->setSelected(false);
                            selectedUnit=-1;
                        }
                    }
                    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Right) {
                        if (menuState == MenuState::InGame && selectedUnit >= 0 && selectedUnit < units.size() && units[selectedUnit]) {
                            sf::Vector2i mousePixelPos = sf::Mouse::getPosition(window);
                            float skala_x = map.getTileScaleX();
                            float skala_y = map.getTileScaleY();
                            int clickedX = static_cast<int>(mousePixelPos.x / (32 * skala_x));
                            int clickedY = static_cast<int>(mousePixelPos.y / (32 * skala_y));

                            if (mousePixelPos.y < window.getSize().y - 80) {
                                for (int i = 0; i < units.size(); ++i) {
                                    if (i != selectedUnit && units[i] &&
                                        units[i]->getBoardPosition() == sf::Vector2i(clickedX, clickedY)) {

                                        if (units[selectedUnit]->canAttack(*units[i]) &&
                                            units[selectedUnit]->getOwner() == currentPlayerTurn &&
                                            !units[selectedUnit]->getHasMovedThisTurn()) {

                                            units[selectedUnit]->attack(*units[i]);
                                            units[selectedUnit]->startAttackAnimation();
                                            units[selectedUnit]->setHasMovedThisTurn(true);
                                            popups.push_back(DamagePopup(
                                                units[i]->getPosition() + sf::Vector2f(0, -10),
                                                "-" + std::to_string(units[selectedUnit]->getDamage())
                                                ));
                                            std::cout << "Atak! " << "Zadano obrazenia: " << units[selectedUnit]->getDamage()
                                                      << " Nowe HP celu: " << units[i]->getHp() << std::endl;

                                            if (units[i]->isDead()) {
                                                std::cout << "Jednostka zostala pokonana!\n";
                                                units[i]->die();
                                            }
                                        }
                                        break;
                                    }
                                }
                            }
                        }
                    }

                if (menuState == MenuState::InGame) {
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1)) selectedUnit = 0;
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2) && units.size() > 1) selectedUnit = 1;
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3) && units.size() > 2) selectedUnit = 2;
                    break;
                }
            }
            //float deltaTime = clock.restart().asSeconds();
            //for (auto& unit : units)
                //unit->update(deltaTime);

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
            case MenuState::Scoreboard:
                drawScoreboard();
                break;
            case MenuState::Instruction:
                drawInstruction();
                break;
            case MenuState::InGame:
                map.draw(window);

                if (hpBonusVisible) {
                    float skala_x = map.getTileScaleX();
                    float skala_y = map.getTileScaleY();
                    hpBonusSprite.setScale(skala_x*0.3f, skala_y*0.3f);
                    hpBonusSprite.setPosition(hpBonusPos.x * 32 * skala_x, hpBonusPos.y * 32 * skala_y);
                    window.draw(hpBonusSprite);
                }

                if (moveBonusVisible) {
                    float skala_x = map.getTileScaleX();
                    float skala_y = map.getTileScaleY();
                    moveBonusSprite.setScale(skala_x*0.3f, skala_y*0.3f);
                    moveBonusSprite.setPosition(moveBonusPos.x * 32 * skala_x, moveBonusPos.y * 32 * skala_y);
                    window.draw(moveBonusSprite);
                }


                if (selectedUnit >= 0 && selectedUnit < units.size() && units[selectedUnit] && !units[selectedUnit]->getHasMovedThisTurn()){
                sf::Vector2i pos = units[selectedUnit]->getBoardPosition();
                int mapW = map.getMapWidth();
                int mapH = map.getMapHeight();
                float skala_x = map.getTileScaleX();
                float skala_y = map.getTileScaleY();

                const int dx[4] = {-1, 1, 0, 0};
                const int dy[4] = {0, 0, -1, 1};

                sf::RectangleShape highlight(sf::Vector2f(32 * skala_x, 32 * skala_y));
                highlight.setFillColor(sf::Color(255, 255, 0, 80));

                for (int dir = 0; dir < 4; ++dir) {
                    int nx = pos.x + dx[dir];
                    int ny = pos.y + dy[dir];
                    if (nx >= 0 && nx < mapW && ny >= 0 && ny < mapH && map.isWalkable(nx, ny)) {
                        highlight.setPosition(nx * 32 * skala_x, ny * 32 * skala_y);
                        window.draw(highlight);
                    }
                }

                }

                if (selectedUnit >= 0 && selectedUnit < units.size() && units[selectedUnit]) {
                    float skala_x = map.getTileScaleX();
                    float skala_y = map.getTileScaleY();
                    drawAttackTargets(window, units[selectedUnit].get(), units, skala_x, skala_y);
                }

                for (auto& unit : units)
                    window.draw(*unit);
                for (const auto& popup : popups) {
                    sf::Text txt(popup.text, Button::font, 32);
                    txt.setFillColor(popup.color);
                    txt.setPosition(popup.position);
                    txt.setOutlineColor(sf::Color::Black);
                    txt.setOutlineThickness(2);
                    window.draw(txt);
                }
                sf::RectangleShape statusBar(sf::Vector2f(window.getSize().x, 80.f));
                statusBar.setPosition(0, window.getSize().y - 80.f);
                statusBar.setFillColor(sf::Color(40, 40, 40, 220));
                window.draw(statusBar);

                sf::Text turnInfo;
                turnInfo.setFont(Button::font);
                turnInfo.setCharacterSize(28);
                if(currentPlayerTurn == 0) {
                    int movesLeft = 0;
                    for (const auto& u : units) {
                        if (u && u->getOwner() == 0 && !u->getHasMovedThisTurn() && !u->isDead())
                            movesLeft++;
                    }
                    turnInfo.setString("Pozostalo ruchow: " + std::to_string(movesLeft));
                }
                else {
                    turnInfo.setString("");
                }
                turnInfo.setFillColor(sf::Color::White);
                turnInfo.setPosition(40, window.getSize().y - 110);
                window.draw(turnInfo);


                for (auto& btn : statusBarButtons)
                    btn.draw(window);

                if (selectedUnit >= 0 && selectedUnit < units.size() && units[selectedUnit]) {
                    auto& unit = units[selectedUnit];
                    sf::Text info("HP: " + std::to_string(unit->getHp()), Button::font, 28);
                    info.setFillColor(sf::Color::White);
                    info.setPosition(540, window.getSize().y - 55);
                    window.draw(info);
                }
                break;
            }
            if (menuState == MenuState::InGame && (gameState == GameState::Victory || gameState == GameState::Defeat)) {
                sf::Text resultText;
                resultText.setFont(Button::font);
                resultText.setCharacterSize(64);
                if (gameState == GameState::Victory) {
                    resultText.setString("Zwyciestwo!");
                    resultText.setFillColor(sf::Color::Green);
                } else {
                    resultText.setString("Przegrana!");
                    resultText.setFillColor(sf::Color::Red);
                }
                sf::FloatRect textRect = resultText.getLocalBounds();
                resultText.setOrigin(textRect.width / 2, textRect.height / 2);
                resultText.setPosition(window.getSize().x / 2, window.getSize().y / 2);
                window.draw(resultText);

                if (endGameClock.getElapsedTime().asSeconds() > 5.f) {
                    menuState = MenuState::MainMenu;
                    gameState = GameState::Playing;
                    createMainMenu();
                    units.clear();
                    continue;
                }
            }
            window.display();
        }
    }
    }
    void Game::createMainMenu() {
        float centerX = 800.f / 2.f - 100.f;
        menuButtons.clear();
        menuButtons.emplace_back("Nowa gra", sf::Vector2f(215, 50), sf::Vector2f(centerX, 150));
        menuButtons.emplace_back("Wczytaj gre", sf::Vector2f(215, 50), sf::Vector2f(centerX, 220));
        menuButtons.emplace_back("Tablica wynikow", sf::Vector2f(215, 50), sf::Vector2f(centerX, 290));
        menuButtons.emplace_back("Instrukcja", sf::Vector2f(215, 50), sf::Vector2f(centerX, 360));
        menuButtons.emplace_back("Wyjscie", sf::Vector2f(215, 50), sf::Vector2f(centerX, 430));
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
                if (i == 1) {
                    loadGame();
                    menuState = MenuState::InGame;
                }
                if (i == 2) menuState = MenuState::Scoreboard;
                if (i == 3) menuState = MenuState::Instruction;
                if (i == 4) window.close();
            }
        }
    }
    void Game::createMapAndDifficultyMenu() {
        mapButtons.clear();
        mapButtons.emplace_back("Mapa 1", sf::Vector2f(150, 40), sf::Vector2f(210, 130));
        mapButtons.emplace_back("Mapa 2", sf::Vector2f(150, 40), sf::Vector2f(210, 190));
        mapButtons.emplace_back("Mapa 3", sf::Vector2f(150, 40), sf::Vector2f(210, 250));

        difficultyButtons.clear();
        difficultyButtons.emplace_back("Latwy", sf::Vector2f(150, 40), sf::Vector2f(440, 130));
        difficultyButtons.emplace_back("Normalny", sf::Vector2f(150, 40), sf::Vector2f(440, 190));
        difficultyButtons.emplace_back("Trudny", sf::Vector2f(150, 40), sf::Vector2f(440, 250));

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
        for (size_t i = 0; i < difficultyButtons.size(); ++i) {
            if (difficultyButtons[i].isClicked(event, window))
                selectedDifficulty = i;
        }
        if (startGameButton.isClicked(event, window)) {
            if (selectedDifficulty == 0) selectedDifficultyLevel = Difficulty::Easy;
            else if (selectedDifficulty == 1) selectedDifficultyLevel = Difficulty::Normal;
            else if (selectedDifficulty == 2) selectedDifficultyLevel = Difficulty::Hard;

            DifficultySettings settings = Difficulty_level::getSettings(selectedDifficultyLevel);
            std::vector<std::string> mapFiles = { "mapa1.txt", "mapa2.txt", "mapa3.txt" };
            aktualna_mapa = mapFiles[selectedMap];
            map.loadMap(aktualna_mapa);
            units.clear();

            std::vector<sf::Vector2i> occupiedPositions;
            int mapW = map.getMapWidth();
            int mapH = map.getMapHeight();
            float skala_x = map.getTileScaleX();
            float skala_y = map.getTileScaleY();

            auto knight = std::make_unique<Knight>();
            auto knightPos = getRandomSpawnPos(occupiedPositions, mapW, mapH, map);
            occupiedPositions.push_back(knightPos);
            knight->setBoardPosition(knightPos, skala_x, skala_y);
            units.push_back(std::move(knight));

            auto mage = std::make_unique<Mage>();
            auto magePos = getRandomSpawnPos(occupiedPositions, mapW, mapH, map);
            occupiedPositions.push_back(magePos);
            mage->setBoardPosition(magePos, skala_x, skala_y);
            units.push_back(std::move(mage));

            auto archer = std::make_unique<Archer>();
            auto archerPos = getRandomSpawnPos(occupiedPositions, mapW, mapH, map);
            occupiedPositions.push_back(archerPos);
            archer->setBoardPosition(archerPos, skala_x, skala_y);
            units.push_back(std::move(archer));

            for (int e = 0; e < settings.enemyCount; ++e) {
                auto enemy = std::make_unique<Enemy>(settings.enemyHp, settings.enemyDamage, settings.enemyRange, 1);
                auto enemyPos = getRandomSpawnPos(occupiedPositions, mapW, mapH, map);
                occupiedPositions.push_back(enemyPos);
                enemy->setBoardPosition(enemyPos, skala_x, skala_y);
                units.push_back(std::move(enemy));
            }

            selectedUnit = 0;

            std::vector<sf::Vector2i> forbidden = occupiedPositions;
            hpBonusPos = getRandomSpawnPos(forbidden, mapW, mapH, map);
            hpBonusVisible = true;
            if (!hpBonusTexture.loadFromFile("hp_bonus.png")) {
                std::cout << "Nie mozna zaladowac tekstury bonusu HP!"<<std::endl;
            }
            hpBonusSprite.setTexture(hpBonusTexture);
            hpBonusSprite.setScale(skala_x, skala_y);
            hpBonusSprite.setPosition(hpBonusPos.x * 32 * skala_x, hpBonusPos.y * 32 * skala_y);

            std::vector<sf::Vector2i> forbiddenMove = occupiedPositions;
            forbiddenMove.push_back(hpBonusPos);
            moveBonusPos = getRandomSpawnPos(forbiddenMove, mapW, mapH, map);
            moveBonusVisible = true;
            if (!moveBonusTexture.loadFromFile("move_bonus.png")) {
                std::cout << "Nie mozna zaladowac tekstury bonusu ruchu"<<std::endl;
            }
            moveBonusSprite.setTexture(moveBonusTexture);
            moveBonusSprite.setScale(skala_x, skala_y);
            moveBonusSprite.setPosition(moveBonusPos.x * 32 * skala_x, moveBonusPos.y * 32 * skala_y);


            menuState = MenuState::InGame;
        }

        if (backButton.isClicked(event, window)) {
            menuState = MenuState::MainMenu;
        }    
    }
    void Game::processEnemyTurn() {
        int mapW = map.getMapWidth();
        int mapH = map.getMapHeight();
        float skala_x = map.getTileScaleX();
        float skala_y = map.getTileScaleY();

        for (auto& unit : units) {
            Enemy* enemy = dynamic_cast<Enemy*>(unit.get());
            if (!enemy || enemy->getHasMovedThisTurn() || enemy->isDead()) continue;

            Unit* closestTarget = nullptr;
            int minDist = 9999;
            for (auto& potential : units) {
                if (potential->getOwner() == 0 && !potential->isDead()) {
                    int dx = std::abs(potential->getBoardPosition().x - enemy->getBoardPosition().x);
                    int dy = std::abs(potential->getBoardPosition().y - enemy->getBoardPosition().y);
                    int dist = dx + dy;
                    if (dist < minDist) {
                        minDist = dist;
                        closestTarget = potential.get();
                    }
                }
            }
            if (!closestTarget) continue;

            if (enemy->canAttack(*closestTarget)) {
                enemy->attack(*closestTarget);
                enemy->startAttackAnimation();
                enemy->setHasMovedThisTurn(true);
                popups.push_back(DamagePopup(
                    closestTarget->getPosition() + sf::Vector2f(0, -10),
                    "-" + std::to_string(enemy->getDamage())
                    ));
                if (closestTarget->isDead()) {
                    closestTarget->die();
                }
            } else {
                sf::Vector2i pos = enemy->getBoardPosition();
                sf::Vector2i target = closestTarget->getBoardPosition();
                std::vector<sf::Vector2i> directions;
                if (target.x > pos.x) directions.emplace_back(1, 0);
                if (target.x < pos.x) directions.emplace_back(-1, 0);
                if (target.y > pos.y) directions.emplace_back(0, 1);
                if (target.y < pos.y) directions.emplace_back(0, -1);

                if (directions.empty()) {
                    directions = { {1,0}, {-1,0}, {0,1}, {0,-1} };
                }

                bool moved = false;
                for (auto& dir : directions) {
                    int nx = pos.x + dir.x;
                    int ny = pos.y + dir.y;
                    bool blocked = false;
                    for (auto& other : units) {
                        if (other.get() != enemy && other->getBoardPosition() == sf::Vector2i(nx, ny) && !other->isDead()) {
                            blocked = true;
                            break;
                        }
                    }
                    if (nx >= 0 && nx < mapW && ny >= 0 && ny < mapH && map.isWalkable(nx, ny) && !blocked) {
                        enemy->move(dir.x, dir.y, mapW, mapH, skala_x, skala_y);
                        enemy->setHasMovedThisTurn(true);
                        moved = true;
                        break;
                    }
                }
                if (!moved) {
                    std::vector<sf::Vector2i> anyDirs = { {1,0}, {-1,0}, {0,1}, {0,-1} };
                    for (auto& dir : anyDirs) {
                        int nx = pos.x + dir.x;
                        int ny = pos.y + dir.y;
                        bool blocked = false;
                        for (auto& other : units) {
                            if (other.get() != enemy && other->getBoardPosition() == sf::Vector2i(nx, ny) && !other->isDead()) {
                                blocked = true;
                                break;
                            }
                        }
                        if (nx >= 0 && nx < mapW && ny >= 0 && ny < mapH && map.isWalkable(nx, ny) && !blocked) {
                            enemy->move(dir.x, dir.y, mapW, mapH, skala_x, skala_y);
                            enemy->setHasMovedThisTurn(true);
                            break;
                        }
                    }
                }
            }
        }
    }
    void Game::checkGameEnd() {
        if (menuState != MenuState::InGame) return;
        if (units.empty()) return;

        bool enemyLeft = false, playerLeft = false;
        for (const auto& unit : units) {
            if (unit->getOwner() == 1 && !unit->isDead())
                enemyLeft = true;
            if (unit->getOwner() == 0 && !unit->isDead())
                playerLeft = true;
        }

        if (!enemyLeft && gameState == GameState::Playing) {
            gameState = GameState::Victory;
            wins++;
            saveScores();
            endGameClock.restart();
        } else if (!playerLeft && gameState == GameState::Playing) {
            gameState = GameState::Defeat;
            defeats++;
            saveScores();
            endGameClock.restart();
        }
    }
    void Game::drawScoreboard() {
        window.draw(menuBackgroundSprite);
        window.draw(gameTitleText);


        float tlo_x = 100;
        float tlo_y = 150;
        float tlo_szer = 600;
        float tlo_wys = 200;
        sf::RectangleShape tlo(sf::Vector2f(tlo_szer, tlo_wys));
        tlo.setPosition(tlo_x, tlo_y);
        tlo.setFillColor(sf::Color(60, 60, 60, 230));
        tlo.setOutlineThickness(2);
        tlo.setOutlineColor(sf::Color::White);
        window.draw(tlo);

        sf::Text winsText;
        winsText.setFont(Button::font);
        winsText.setCharacterSize(32);
        winsText.setString("Wygrane: " + std::to_string(wins));
        winsText.setFillColor(sf::Color::Green);
        winsText.setOutlineColor(sf::Color::Black);
        winsText.setOutlineThickness(2);
        winsText.setPosition(tlo_x + 50, tlo_y + 40);

        window.draw(winsText);

        sf::Text defeatsText;
        defeatsText.setFont(Button::font);
        defeatsText.setCharacterSize(32);
        defeatsText.setString("Przegrane: " + std::to_string(defeats));
        defeatsText.setFillColor(sf::Color::Red);
        defeatsText.setOutlineColor(sf::Color::Black);
        defeatsText.setOutlineThickness(2);
        defeatsText.setPosition(tlo_x + 50, tlo_y + 100);
        window.draw(defeatsText);

        backButton.draw(window);
    }
    void Game::drawInstruction() {
        window.draw(menuBackgroundSprite);
        window.draw(gameTitleText);
        float tlo_x = 70;
        float tlo_y = 140;
        float tlo_szer = 660;
        float tlo_wys = 360;
        sf::RectangleShape tloInstr(sf::Vector2f(tlo_szer, tlo_wys));
        tloInstr.setPosition(tlo_x, tlo_y);
        tloInstr.setFillColor(sf::Color(60, 60, 60, 230));
        tloInstr.setOutlineThickness(3);
        tloInstr.setOutlineColor(sf::Color::White);
        window.draw(tloInstr);

        sf::Text instr;
        instr.setFont(Button::font);
        instr.setCharacterSize(13);
        instr.setFillColor(sf::Color::Black);
        instr.setString(
            "Celem gry jest pokonanie wszystkich przeciwnikow.\n\n"
            "Kazda jednostka (Mage, Knight, Archer)\nmoze wykonac jeden ruch w turze.\n"
            "Wybierz jednostke klikajac na nia\nlub naciskajac klawisze 1, 2 lub 3.\n"
            "Zolte pola wskazuja mozliwe ruchy.\n"
            "Czerwone pola oznaczaja atak.\n\n"
            "Zbieraj bonusy:\n"
            " - zielony (HP): +20 punktow zdrowia,\n"
            " - niebieski (Ruch): dodatkowy ruch w tej turze.\n\n"
            "Po ruchach kliknij 'Zakoncz ture'\nrozpocznie sie tura przeciwnika.\n"
            "Gra konczy sie, gdy wyeliminujesz wszystkich\nwrogow lub stracisz wszystkie\n"
            "swoje jednostki."
            );
        instr.setPosition(tlo_x + 20, tlo_y + 20);
        window.draw(instr);
        sf::Vector2i spriteSize(32, 32);
        float spriteStartX = 100;
        float spriteY = tlo_y + tlo_wys - 80;
        float labelY = spriteY + 50;

        std::vector<std::pair<sf::Texture*, std::string>> icons = {
            { &knightTexture, "Knight" },
            { &mageTexture,   "Mage" },
            { &archerTexture, "Archer" },
            { &enemyTexture,  "Enemy" }
        };

        for (size_t i = 0; i < icons.size(); ++i) {
            sf::Sprite sprite;
            sprite.setTexture(*icons[i].first);
            sprite.setTextureRect(sf::IntRect(0, 0, spriteSize.x, spriteSize.y));
            sprite.setScale(1.6f, 1.6f);
            float offsetX = spriteStartX + i * 150;
            sprite.setPosition(offsetX, spriteY);
            window.draw(sprite);

            sf::Text label;
            label.setFont(Button::font);
            label.setCharacterSize(17);
            label.setFillColor(sf::Color::Black);
            label.setString(icons[i].second);
            sf::FloatRect labelRect = label.getLocalBounds();
            label.setOrigin(labelRect.width / 2, 0);
            label.setPosition(offsetX + spriteSize.x * 0.8f, labelY);
            window.draw(label);
        }
        backButton = Button("Powrot", sf::Vector2f(180, 50), sf::Vector2f(310, 590));
        backButton.draw(window);
    }



    /*void Game::change_map(const std::string& mapa){
        aktualna_mapa=mapa;
        map.loadMap(mapa);
    }
    */
