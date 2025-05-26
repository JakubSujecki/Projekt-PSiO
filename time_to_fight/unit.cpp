#include "Unit.h"

Unit::Unit() : name("Unit"), hp(100) {}
Unit::Unit(const std::string& name, int hp) : name(name), hp(hp) {}
Unit::~Unit() {}
