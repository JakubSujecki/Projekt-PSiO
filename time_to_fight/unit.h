#ifndef UNIT_H
#define UNIT_H
#pragma once

#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Unit : public sf::Sprite {
protected:
    std::string name;
    int hp;
public:
    Unit();
    Unit(const std::string& name, int hp);
    virtual ~Unit();
};

#endif // UNIT_H
