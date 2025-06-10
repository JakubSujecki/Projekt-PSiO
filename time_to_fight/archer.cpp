#include "Archer.h"
#include <iostream>
#include "enemy.h"

Archer::Archer() : Unit(90, 14,3,0) {
    //ładowanie tekstur
    if (!texture.loadFromFile("archer.png")) {
        std::cout << "Nie można załadować tekstury Archera!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    frameWidth = 64;
    frameHeight = 64;

    deathTexture.loadFromFile("archer_dead.png");
    deathTotalFrames = 6;
    deathFrameWidth = 64;
    deathFrameHeight = 32;

    attackTexture.loadFromFile("archer_attack.png");
    attackTotalFrames = 4;
    attackFrameWidth = 32;
    attackFrameHeight = 32;
}
Archer::Archer(int hp,int damage,int range) : Unit(hp,damage,range)  {
    if (!texture.loadFromFile("archer.png")) {
        std::cout << "Nie można załadować tekstury Archera!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    deathTexture.loadFromFile("archer_dead.png");
    deathTotalFrames = 6;
    attackTexture.loadFromFile("archer_attack.png");
    attackTotalFrames = 4;
}
Archer::~Archer() {}
//sprawdzenie możliwości ataku
bool Archer::canAttack(const Unit& target) const {
    return dynamic_cast<const Enemy*>(&target) != nullptr && isInRange(target);
}
//atak jednostki
void Archer::attack(Unit& target) {
    if (canAttack(target)) {
        target.setHp(target.getHp() - this->damage);
    }
}
//sprawdzenie typu jednostki
std::string Archer::getType() const { return "Archer"; }

