#ifndef GAME_H
#define GAME_H
#include "map_loader.h"
#include <SFML/Graphics.hpp>

class Game
{
    sf::RenderWindow window;
    Map_Loader map;
    std::string aktualna_mapa;
public:
    Game();
    void run();
    void change_map(const std::string& mapa);
};

#endif // GAME_H
