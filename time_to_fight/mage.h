#ifndef MAGE_H
#define MAGE_H
#include "unit.h"
class Mage : public Unit {
public:
    Mage();
    Mage(int hp,int damage,int range);
    ~Mage();
};

#endif // MAGE_H
