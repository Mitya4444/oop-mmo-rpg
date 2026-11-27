#pragma once

#include "UnitKind.h"

class UnitTypeInfo {
public:
    UnitTypeInfo(int maxHealth, int baseAttack, double baseSpeed, int cost, UnitType type);

    const int maxHealth;
    const int baseAttack;
    const double baseSpeed;
    const int cost;
    const UnitType type;

    static const UnitTypeInfo& getInfo(UnitType type);
};