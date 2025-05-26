#ifndef KNIGHT_H
#define KNIGHT_H
#include "unit.h"
class Knight : public Unit {
public:
    Knight();
    Knight(int hp,int damage,int range);
    ~Knight();
};

#endif // KNIGHT_H
