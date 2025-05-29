#include "Enemy.h"
#include <iostream>

Enemy::Enemy() : Unit(100, 10,1,1) {
    if (!texture.loadFromFile("enemy.png")) {
        std::cout << "Nie można załadować tekstury Enemy!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    frameWidth = 64;
    frameHeight = 64;
}
Enemy::Enemy(int hp,int damage,int range) : Unit(hp,damage,range) {
    if (!texture.loadFromFile("enemy.png")) {
        std::cout << "Nie można załadować tekstury Enemy!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
}
Enemy::~Enemy() {}
