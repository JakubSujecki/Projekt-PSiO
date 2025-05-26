#include "Archer.h"

Archer::Archer() : Unit(90, 14,3) {}
Archer::Archer(int hp,int damage,int range) : Unit(hp,damage,range)  {}
Archer::~Archer() {}
