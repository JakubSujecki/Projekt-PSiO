#ifndef ARCHER_H
#define ARCHER_H
#include "unit.h"
class Archer : public Unit {
public:
    Archer();
    Archer(int hp,int damage,int range);
    ~Archer();
    bool canAttack(const Unit& target) const override;
    void attack(Unit& target) override;
    std::string getType() const override;
};
#endif // ARCHER_H
