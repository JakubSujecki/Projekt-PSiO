#ifndef ENEMY_H
#define ENEMY_H
#include "unit.h"

class Enemy : public Unit {
public:
    Enemy();
    Enemy(int hp, int damage, int range, int owner = 1);
    ~Enemy();
    bool canAttack(const Unit& target) const override;
    void attack(Unit& target) override;
    std::string getType() const override;
};

#endif // ENEMY_H
