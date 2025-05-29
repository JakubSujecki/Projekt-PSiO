#include "knight.h"
#include "iostream"

Knight::Knight() : Unit(150, 20,1,0) {
    if (!texture.loadFromFile("knight.png")) {
        std::cout << "Nie można załadować tekstury Knighta!\n";
    }
        this->setTexture(texture);
        this->setTextureRect(sf::IntRect(0, 0, 64, 64));
        totalFrames = 6;
        frameWidth = 64;
        frameHeight = 64;
}
Knight::Knight(int hp, int damage,int range) : Unit(hp,damage,range) {
    if (!texture.loadFromFile("knight.png")) {
        std::cout << "Nie można załadować tekstury Knighta!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
}
Knight::~Knight() {}
