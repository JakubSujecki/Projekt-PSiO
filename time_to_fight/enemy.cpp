#include "Enemy.h"
#include <iostream>

Enemy::Enemy() : Unit(100, 10,1) {
    if (!texture.loadFromFile("enemy.png")) {
        std::cout << "Nie można załadować tekstury Mage!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 32, 32));
}
Enemy::Enemy(int hp,int damage,int range) : Unit(hp,damage,range) {
    if (!texture.loadFromFile("enemy.png")) {
        std::cout << "Nie można załadować tekstury Mage!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 32, 32));
}
Enemy::~Enemy() {}
