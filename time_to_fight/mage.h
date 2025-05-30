#ifndef MAGE_H
#define MAGE_H
#include "unit.h"
class Mage : public Unit {
public:
    Mage();
    Mage(int hp,int damage,int range);
    ~Mage();
    bool canAttack(const Unit& target) const override;
    void attack(Unit& target) override;
    std::string getType() const override;
};

#endif // MAGE_H
