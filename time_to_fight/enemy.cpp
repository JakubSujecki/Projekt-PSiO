#include "Enemy.h"

Enemy::Enemy() : Unit() {}
Enemy::Enemy(const std::string& name, int hp) : Unit(name, hp) {}
Enemy::~Enemy() {}
