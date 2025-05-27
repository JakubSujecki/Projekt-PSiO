    #ifndef GAME_H
#define GAME_H
#include "map_loader.h"
#include <SFML/Graphics.hpp>
#include "Button.h"
class Game
{
    sf::RenderWindow window;
    Map_Loader map;
    std::string aktualna_mapa;

    std::vector<Button> menuButtons;
    bool showMainMenu = true;

    void createMainMenu();
    void drawMainMenu();
    void handleMenuEvents(const sf::Event& event);
public:
    Game();
    void run();
    void change_map(const std::string& mapa);
};

#endif // GAME_H
