#include "enemy.h"
#include <iostream>
#include "archer.h"
#include "mage.h"
#include "knight.h"

Enemy::Enemy() : Unit(10, 10, 1, 1) {
    //ładowanie tekstur
    if (!texture.loadFromFile("enemy.png")) {
        std::cout << "Nie można załadować tekstury Enemy!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    frameWidth = 64;
    frameHeight = 64;

    deathTexture.loadFromFile("enemy_dead.png");
    deathTotalFrames = 6;
    deathFrameWidth = 64;
    deathFrameHeight = 64;

    attackTexture.loadFromFile("enemy_attack.png");
    attackTotalFrames = 4;
    attackFrameWidth = 32;
    attackFrameHeight = 32;
}

Enemy::Enemy(int hp, int damage, int range, int owner) : Unit(hp, damage, range, owner) {
    if (!texture.loadFromFile("enemy.png")) {
        std::cout << "Nie można załadować tekstury Enemy!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    frameWidth = 64;
    frameHeight = 64;

    deathTexture.loadFromFile("enemy_dead.png");
    deathTotalFrames = 6;
    deathFrameWidth = 64;
    deathFrameHeight = 64;

    attackTexture.loadFromFile("enemy_attack.png");
    attackTotalFrames = 4;
    attackFrameWidth = 32;
    attackFrameHeight = 32;
}

Enemy::~Enemy() {}
//sprawdzenie możliwości ataku
bool Enemy::canAttack(const Unit& target) const {
    return (dynamic_cast<const Archer*>(&target) ||
            dynamic_cast<const Mage*>(&target) ||
            dynamic_cast<const Knight*>(&target)) && isInRange(target);
}
//atak jednostki
void Enemy::attack(Unit& target) {
    if (canAttack(target)) {
        target.setHp(target.getHp() - this->damage);
    }
}
//sprawdzenie typu jednostki
std::string Enemy::getType() const { return "Enemy"; }

