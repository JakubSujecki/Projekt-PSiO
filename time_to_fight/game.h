#ifndef GAME_H
#define GAME_H
#include "map_loader.h"
#include <SFML/Graphics.hpp>
#include "Button.h"
#include <vector>
#include <string>
#include "knight.h"
#include "mage.h"
#include "archer.h"
#include "enemy.h"
#include <memory>
#include "unit.h"
#include "difficulty_level.h"
enum class MenuState {
    MainMenu,
    MapAndDifficultySelect,
    InGame,
    Scoreboard,
    Instruction
};

class Game
{
private:
    sf::RenderWindow window;
    Map_Loader map;
    std::string aktualna_mapa;

    std::vector<std::unique_ptr<Unit>> units;
    int selectedUnit = 0;

    int movesLeft = 0;


    MenuState menuState = MenuState::MainMenu;


    std::vector<Button> menuButtons;
    void createMainMenu();
    void drawMainMenu();
    void handleMenuEvents(const sf::Event& event);
    void drawScoreboard();
    void drawInstruction();

    sf::Texture knightTexture;
    sf::Texture mageTexture;
    sf::Texture archerTexture;
    sf::Texture enemyTexture;


    std::vector<Button> mapButtons;
    std::vector<Button> difficultyButtons;
    Button startGameButton = Button("Rozpocznij gre", sf::Vector2f(180, 50), sf::Vector2f(260, 350));
    Button backButton = Button("Powrot", sf::Vector2f(140, 40), sf::Vector2f(30, 500));
    int selectedMap = 0;
    int selectedDifficulty = 0;
    void createMapAndDifficultyMenu();
    void drawMapAndDifficultyMenu();
    void handleMapAndDifficultyEvents(const sf::Event& event);

    sf::Texture menuBackgroundTexture;
    sf::Sprite menuBackgroundSprite;
    sf::Text gameTitleText;
    std::vector<Button> statusBarButtons;

    int currentPlayerTurn = 0;
    Difficulty selectedDifficultyLevel = Difficulty::Easy;

    sf::Texture hpBonusTexture;
    sf::Sprite hpBonusSprite;
    sf::Vector2i hpBonusPos;
    bool hpBonusVisible = false;

    sf::Texture moveBonusTexture;
    sf::Sprite moveBonusSprite;
    sf::Vector2i moveBonusPos;
    bool moveBonusVisible = false;

    struct DamagePopup {
        sf::Vector2f position;
        std::string text;
        float timer;
        sf::Color color;
        DamagePopup(sf::Vector2f pos, const std::string& t, sf::Color col = sf::Color::Red)
            : position(pos), text(t), timer(0.f), color(col) {}
    };
    std::vector<DamagePopup> popups;
    void drawAttackTargets(sf::RenderWindow& window, Unit* attacker, const std::vector<std::unique_ptr<Unit>>& units, float skala_x, float skala_y);
    void processEnemyTurn();

    void saveGame();
    void loadGame();
    public:
    Game();
    void run();
    void change_map(const std::string& mapa);

    enum class GameState { Playing, Victory, Defeat };
    GameState gameState = GameState::Playing;
    sf::Clock endGameClock;
    void checkGameEnd();

    int wins = 0;
    int defeats = 0;
    void saveScores();
    void loadScores();
};


#endif // GAME_H
