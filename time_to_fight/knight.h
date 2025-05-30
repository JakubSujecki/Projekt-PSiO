#ifndef KNIGHT_H
#define KNIGHT_H
#include "unit.h"

class Knight : public Unit {
public:
    Knight();
    Knight(int hp,int damage,int range);
    ~Knight();
    bool canAttack(const Unit& target) const override;
    void attack(Unit& target) override;
    std::string getType() const override;

};

#endif // KNIGHT_H
