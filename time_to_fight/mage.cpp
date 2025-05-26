#include "mage.h"

Mage::Mage() : Unit(70, 24,2) {}
Mage::Mage(int hp,int damage,int range) : Unit(hp,damage,range) {}
Mage::~Mage() {}
