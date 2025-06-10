#include "map_loader.h"
#include <fstream>
#include <iostream>
Map_Loader::Map_Loader() {}
//funkcja wczytująca mapy
void Map_Loader::loadMap(const std::string& nazwa)
{
    tilemap.clear();
    mapa.clear();
    std::ifstream file(nazwa);
    if(!file.is_open())
    {
        std::cerr<<"Error, nie mozna otworzyc pliku"<<std::endl;
        return;
    }
    std::string line;
    while(std::getline(file,line))
    {
        mapa.push_back(line);
    }
    if(!tileset.loadFromFile("tileset_map.png"))
    {
        std::cerr<<"Nie mozna zaladowac tilesetu!";
        return;
    }
    int rows=mapa.size();
    int cols=mapa[0].size();
    float wysokosc=800.f;
    float szerokosc=600.f;
    skala_x=wysokosc/(cols*32);
    skala_y=szerokosc/(rows*32);
    tilemap.clear();
    for(int y=0;y<rows;++y){
        for(int x=0;x<cols;++x){
            sf::Sprite trawa(tileset);
            trawa.setTextureRect(sf::IntRect(0,0,32,32));
            trawa.setPosition(x*32*skala_x,y*32*skala_y);
            trawa.setScale(skala_x, skala_y);
            tilemap.push_back(trawa);
        }
    }
    for(int y=0;y<rows;++y){
        for(int x=0;x<cols;++x){
            char znak=mapa[y][x];
            if(znak=='T')
            {
                continue;
            }
            sf::Sprite tile(tileset);
            int position;
            switch(znak){
            case 'P': {position=33; break;}
            case 'H': {position=66; break;}
            case 'D': {position=99; break;}
            case 'S': {position=132; break;}
            case 'W': {position=165; break;}
            case 'Z': {position=198; break;}
            case 'd': {position=231; break;}
            case 'J': {position=264; break;}
            case 'C': {position=297; break;}
            case 'G': {position=330; break;}
            case 'B': {position=363; break;}
            case 'b': {position=396; break;}
            default: {
                continue;}
        }
        tile.setTextureRect(sf::IntRect(position,0,32,32));
        tile.setPosition(x*32*skala_x,y*32*skala_y);
        tile.setScale(skala_x, skala_y);
        tilemap.push_back(tile);
    }
    }
}
//funkcja rysująca mapy
void Map_Loader::draw(sf::RenderWindow& window)
{
    for (auto& sprite:tilemap)
        window.draw(sprite);
}
//funkcja sprawdzająca czy dane pole jest przechodnie
bool Map_Loader::isWalkable(int x, int y) const
{
    if (y < 0 || y >= mapa.size() || x < 0 || x >= mapa[0].size())
        return false;
    char znak = mapa[y][x];
    if (znak == 'T' || znak == 'P'||znak=='b'||znak=='B')
        return true;
    return false;
}
