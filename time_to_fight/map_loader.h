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
    float skala_x = 1.f, skala_y = 1.f;

public:
    Map_Loader();
    void loadMap(const std::string& nazwa);
    void draw(sf::RenderWindow& window);
    int getMapWidth() const { return mapa.empty() ? 0 : mapa[0].size(); }
    int getMapHeight() const { return mapa.size(); }
    float getTileScaleX() const { return skala_x; }
    float getTileScaleY() const { return skala_y; }
    bool isWalkable(int x, int y) const;
};

#endif // MAP_LOADER_H
