#include "Unit.h"

Unit::Unit() :hp(100), damage(10) {}
Unit::Unit(int hp,int damage,int range) : hp(hp), damage(damage), range(range) {}
Unit::~Unit() {}
int Unit::getHp() const {
    return hp;
}

void Unit::setHp(int newHp) {
    hp = newHp;
}
int Unit::getDamage() const {
    return damage;
}
void Unit::setDamage(int newDamage) {
    damage = newDamage;
}
int Unit::getRange() const { return range; }
void Unit::setRange(int newRange) { range = newRange;
}

void Unit::attack(Unit& target) {
    target.setHp(target.getHp() - this->damage);
    }
bool Unit::isDead() const {
    return hp <= 0;
}
