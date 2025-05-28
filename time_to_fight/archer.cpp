#include "Archer.h"
#include <iostream>

Archer::Archer() : Unit(90, 14,3) {
    if (!texture.loadFromFile("archer.png")) {
        std::cout << "Nie można załadować tekstury Mage!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 32, 32));
}
Archer::Archer(int hp,int damage,int range) : Unit(hp,damage,range)  {
    if (!texture.loadFromFile("archer.png")) {
        std::cout << "Nie można załadować tekstury Mage!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 32, 32));
}
Archer::~Archer() {}
