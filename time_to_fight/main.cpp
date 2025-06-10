#include <iostream>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include "game.h"
using namespace std;
//kod uruchamiający grę
int main()
{
    if (!Button::loadGlobalFont("PressStart2P-Regular.ttf")) {
        std::cout << "Nie można załadować czcionki!" << std::endl;
        return 1;
    }
    Game game;
    game.run();
    return 0;
}
