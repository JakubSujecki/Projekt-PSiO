#ifndef MAP_LOADER_H
#define MAP_LOADER_H
#include <vector>
#include <string>
#include <SFML/Graphics.hpp>
class Map_Loader
{
    sf::Texture tileset;
    std::vector<std::string> mapa;
    std::vector<sf::Sprite> tilemap;

public:
    Map_Loader();
    void loadMap(const std::string& nazwa);
    void draw(sf::RenderWindow& window);
};

#endif // MAP_LOADER_H
