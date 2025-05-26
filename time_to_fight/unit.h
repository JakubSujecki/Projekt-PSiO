#ifndef UNIT_H
#define UNIT_H
#pragma once

#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Unit : public sf::Sprite {
protected:
    int hp;
    int damage;
    int range;
public:
    Unit();
    Unit(int hp,int damage,int range);
    virtual ~Unit();

    int getHp() const;
    void setHp(int newHp);

    int getDamage() const;
    void setDamage(int newDamage);

    int getRange() const;
    void setRange(int newRange);

    virtual void attack(Unit& target);

    bool isDead() const;
};

#endif // UNIT_H
