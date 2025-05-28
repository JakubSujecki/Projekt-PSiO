#include "mage.h"
#include "iostream"

Mage::Mage() : Unit(70, 24,2) {
    if (!texture.loadFromFile("mage_tileset.png")) {
        std::cout << "Nie można załadować tekstury Mage!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    frameWidth = 64;
    frameHeight = 64;
}
Mage::Mage(int hp,int damage,int range) : Unit(hp,damage,range) {
    if (!texture.loadFromFile("mage_tileset.png")) {
        std::cout << "Nie można załadować tekstury Mage!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
}
Mage::~Mage() {}
