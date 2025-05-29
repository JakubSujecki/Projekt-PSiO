#ifndef ENEMY_H
#define ENEMY_H
#include "unit.h"
class Enemy : public Unit {
public:
    Enemy();
    Enemy(int hp,int damage,int range);
    ~Enemy();
    bool canAttack(const Unit& target) const override;
    void attack(Unit& target) override;
};

#endif // ENEMY_H
