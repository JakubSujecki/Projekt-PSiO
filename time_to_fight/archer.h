#ifndef ARCHER_H
#define ARCHER_H
#include "unit.h"
class Archer : public Unit {
public:
    Archer();
    Archer(int hp,int damage,int range);
    ~Archer();
};
#endif // ARCHER_H
