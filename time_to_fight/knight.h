#ifndef KNIGHT_H
#define KNIGHT_H
#include "unit.h"
class Knight : public Unit {
public:
    Knight();
    Knight(const std::string& name, int hp);
    ~Knight();
};

#endif // KNIGHT_H
