#ifndef ENEMY_H
#define ENEMY_H
#include "unit.h"
class Enemy : public Unit {
public:
    Enemy();
    Enemy(const std::string& name, int hp);
    ~Enemy();
};

#endif // ENEMY_H
