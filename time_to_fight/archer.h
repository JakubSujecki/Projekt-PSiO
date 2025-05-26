#ifndef ARCHER_H
#define ARCHER_H
#include "unit.h"
class Archer : public Unit {
public:
    Archer();
    Archer(const std::string& name, int hp);
    ~Archer();
};
#endif // ARCHER_H
