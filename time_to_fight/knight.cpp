#include "knight.h"
#include "iostream"
#include "enemy.h"
Knight::Knight() : Unit(150, 20,1,0) {
    //ładowanie tekstur
    if (!texture.loadFromFile("knight.png")) {
        std::cout << "Nie można załadować tekstury Knighta!\n";
    }
        this->setTexture(texture);
        this->setTextureRect(sf::IntRect(0, 0, 64, 64));
        totalFrames = 6;
        frameWidth = 64;
        frameHeight = 64;

        deathTexture.loadFromFile("knight_dead.png");
        deathTotalFrames = 6;
        deathFrameWidth = 48;
        deathFrameHeight = 32;

        attackTexture.loadFromFile("knight_attack.png");
        attackTotalFrames = 4;
        attackFrameWidth = 32;
        attackFrameHeight = 32;
}
Knight::Knight(int hp, int damage,int range) : Unit(hp,damage,range) {
    if (!texture.loadFromFile("knight.png")) {
        std::cout << "Nie można załadować tekstury Knighta!\n";
    }
    this->setTexture(texture);
    this->setTextureRect(sf::IntRect(0, 0, 64, 64));
    totalFrames = 6;
    deathTexture.loadFromFile("knight_dead.png");
    deathTotalFrames = 6;
    attackTexture.loadFromFile("knight_attack.png");
    attackTotalFrames = 4;
}
Knight::~Knight() {}
//sprawdzenie możliwości ataku
bool Knight::canAttack(const Unit& target) const {
    return dynamic_cast<const Enemy*>(&target) != nullptr && isInRange(target);
}
//atak jednostki
void Knight::attack(Unit& target) {
    if (canAttack(target)) {
        target.setHp(target.getHp() - this->damage);
    }
}
//sprawdzenie typu jednostki
std::string Knight::getType() const { return "Knight"; }
