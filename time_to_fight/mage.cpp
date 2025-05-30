#include "mage.h"
#include "iostream"
#include "enemy.h"

Mage::Mage() : Unit(10, 24,2,0) {//70
    if (!texture.loadFromFile("mage.png")) {
        std::cout << "Nie można załadować tekstury Mage!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    frameWidth = 64;
    frameHeight = 64;

    deathTexture.loadFromFile("mage_dead.png");
    deathTotalFrames = 6;
    deathFrameWidth = 64;
    deathFrameHeight = 32;

    attackTexture.loadFromFile("mage_attack.png");
    attackTotalFrames = 4;
    attackFrameWidth = 32;
    attackFrameHeight = 32;
}
Mage::Mage(int hp,int damage,int range) : Unit(hp,damage,range) {
    if (!texture.loadFromFile("mage.png")) {
        std::cout << "Nie można załadować tekstury Mage!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    deathTexture.loadFromFile("mage_dead.png");
    deathTotalFrames = 6;
    attackTexture.loadFromFile("mage_attack.png");
    attackTotalFrames = 4;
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
std::string Mage::getType() const { return "Mage"; }

