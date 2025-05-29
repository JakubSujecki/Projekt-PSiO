#include "Archer.h"
#include <iostream>

Archer::Archer() : Unit(90, 14,3,0) {
    if (!texture.loadFromFile("archer.png")) {
        std::cout << "Nie można załadować tekstury Archera!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    frameWidth = 64;
    frameHeight = 64;
}
Archer::Archer(int hp,int damage,int range) : Unit(hp,damage,range)  {
    if (!texture.loadFromFile("archer.png")) {
        std::cout << "Nie można załadować tekstury Archera!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
}
Archer::~Archer() {}
