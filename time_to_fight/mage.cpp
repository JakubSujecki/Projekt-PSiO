#include "mage.h"
#include "iostream"
#include "enemy.h"

Mage::Mage() : Unit(70, 24,2,0) {
    if (!texture.loadFromFile("mage.png")) {
        std::cout << "Nie można załadować tekstury Mage!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    frameWidth = 64;
    frameHeight = 64;
}
Mage::Mage(int hp,int damage,int range) : Unit(hp,damage,range) {
    if (!texture.loadFromFile("mage.png")) {
        std::cout << "Nie można załadować tekstury Mage!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
}
Mage::~Mage() {}

bool Mage::canAttack(const Unit& target) const {
    return dynamic_cast<const Enemy*>(&target) != nullptr && isInRange(target);
}

void Mage::attack(Unit& target) {
    if (canAttack(target)) {
        target.setHp(target.getHp() - this->damage);
    }
}
