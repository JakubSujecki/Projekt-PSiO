#ifndef MAGE_H
#define MAGE_H
#include "unit.h"
class Mage : public Unit {
public:
    Mage();
    Mage(const std::string& name, int hp);
    ~Mage();
};

#endif // MAGE_H
