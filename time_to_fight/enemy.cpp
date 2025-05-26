#include "Enemy.h"

Enemy::Enemy() : Unit(100, 10,1) {}
Enemy::Enemy(int hp,int damage,int range) : Unit(hp,damage,range) {}
Enemy::~Enemy() {}
