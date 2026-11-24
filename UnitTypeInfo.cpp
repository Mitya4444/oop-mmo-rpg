#include "UnitTypeInfo.h"

#include <stdexcept>
#include <unordered_map>

UnitTypeInfo::UnitTypeInfo(int maxHealth, int baseAttack, double baseSpeed, int cost, UnitType type)
    : maxHealth(maxHealth),
      baseAttack(baseAttack),
      baseSpeed(baseSpeed),
      cost(cost),
      type(type) {}

const UnitTypeInfo& UnitTypeInfo::getInfo(UnitType type) {
    using InfoMap = std::unordered_map<UnitType, UnitTypeInfo>;

    static const InfoMap infoMap = {
        {UnitType::Infantry, UnitTypeInfo(90, 11, 1.0, 100, UnitType::Infantry)},
        {UnitType::Archer, UnitTypeInfo(70, 14, 1.0, 120, UnitType::Archer)},
        {UnitType::Mage, UnitTypeInfo(60, 18, 0.8, 150, UnitType::Mage)},
        {UnitType::FlyingUnit, UnitTypeInfo(80, 15, 1.5, 180, UnitType::FlyingUnit)},

        {UnitType::Swordsman, UnitTypeInfo(100, 12, 1.0, 100, UnitType::Swordsman)},
        {UnitType::Spearman, UnitTypeInfo(90, 10, 1.0, 90, UnitType::Spearman)},
        {UnitType::LightArcher, UnitTypeInfo(60, 14, 1.0, 120, UnitType::LightArcher)},
        {UnitType::HeavyArcher, UnitTypeInfo(70, 16, 0.9, 140, UnitType::HeavyArcher)},
        {UnitType::Cataphract, UnitTypeInfo(120, 15, 1.4, 180, UnitType::Cataphract)},
        {UnitType::HorseArcher, UnitTypeInfo(80, 13, 1.6, 160, UnitType::HorseArcher)}
    };

    const auto it = infoMap.find(type);

    if (it == infoMap.end()) {
        throw std::invalid_argument("UnitTypeInfo: unknown unit type");
    }

    return it->second;
}