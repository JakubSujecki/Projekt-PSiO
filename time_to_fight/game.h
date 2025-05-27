#ifndef GAME_H
#define GAME_H
#include "map_loader.h"
#include <SFML/Graphics.hpp>

class Game
{
    sf::RenderWindow window;
    Map_Loader map;
public:
    Game();
    void run();
};

#endif // GAME_H
