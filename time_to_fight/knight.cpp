#include "knight.h"
#include "iostream"

Knight::Knight() : Unit(150, 20,1) {
    if (!texture.loadFromFile("Idle-Sheet.png")) {
        std::cout << "Nie można załadować tekstury Knighta!\n";
    }
        this->setTexture(texture);
        this->setTextureRect(sf::IntRect(0, 0, 32, 32));
}
Knight::Knight(int hp, int damage,int range) : Unit(hp,damage,range) {
    if (!texture.loadFromFile("Idle-Sheet.png")) {
        std::cout << "Nie można załadować tekstury Knighta!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 32, 32));
}
Knight::~Knight() {}
