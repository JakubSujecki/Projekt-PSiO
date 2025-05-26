#ifndef ENEMY_H
#define ENEMY_H
#include "unit.h"
class Enemy : public Unit {
public:
    Enemy();
    Enemy(int hp,int damage,int range);
    ~Enemy();
};

#endif // ENEMY_H
