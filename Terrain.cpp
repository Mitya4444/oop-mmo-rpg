#include "Terrain.h"

namespace {
bool isInfantry(UnitType type) {
    return type == UnitType::Infantry ||
           type == UnitType::Swordsman ||
           type == UnitType::Spearman;
}

bool isHeavyUnit(UnitType type) {
    return type == UnitType::HeavyArcher ||
           type == UnitType::Cataphract;
}
}

bool Plains::isPassable(UnitType type) const {
    (void)type;
    return true;
}

double Plains::getSpeedModifier(UnitType type) const {
    (void)type;
    return 1.0;
}

double Plains::getDefenseBonus(UnitType type) const {
    (void)type;
    return 0.0;
}

bool Forest::isPassable(UnitType type) const {
    return !isHeavyUnit(type);
}

double Forest::getSpeedModifier(UnitType type) const {
    return isInfantry(type) ? 0.7 : 1.0;
}

double Forest::getDefenseBonus(UnitType type) const {
    (void)type;
    return 2.0;
}

bool Swamp::isPassable(UnitType type) const {
    (void)type;
    return true;
}

double Swamp::getSpeedModifier(UnitType type) const {
    (void)type;
    return 0.4;
}

double Swamp::getDefenseBonus(UnitType type) const {
    (void)type;
    return 0.0;
}

bool Mountains::isPassable(UnitType type) const {
    return type == UnitType::FlyingUnit;
}

double Mountains::getSpeedModifier(UnitType type) const {
    (void)type;
    return 1.0;
}

double Mountains::getDefenseBonus(UnitType type) const {
    (void)type;
    return 0.0;
}