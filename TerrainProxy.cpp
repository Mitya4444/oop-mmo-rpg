#include "TerrainProxy.h"

#include <iostream>
#include <cmath>
#include <limits>
#include "UnitTypeInfo.h"
#include <stdexcept>
#include <utility>

TerrainProxy::TerrainProxy(std::shared_ptr<const Terrain> terrain)
    : realTerrain(std::move(terrain)) {
    if (!realTerrain) {
        throw std::invalid_argument("TerrainProxy: empty terrain");
    }
}

bool TerrainProxy::isPassable(UnitType type) const {
    UnitTypeInfo::getInfo(type);
    const bool result = realTerrain->isPassable(type);

    if (!result) {
        std::cout << "[TerrainProxy] isPassable: blocked\n";
    }

    return result;
}

double TerrainProxy::getSpeedModifier(UnitType type) const {
    UnitTypeInfo::getInfo(type);
    const double speed = realTerrain->getSpeedModifier(type);
    if (!std::isfinite(speed) || speed <= 0.0) {
        std::clog << "[TerrainProxy] Invalid speed modifier\n";
        throw std::logic_error("TerrainProxy: invalid speed modifier");
    }
    if (speed != 1.0) {
        std::clog << "[TerrainProxy] Speed modifier: " << speed << '\n';
    }
    return speed;
}

double TerrainProxy::getDefenseBonus(UnitType type) const {
    UnitTypeInfo::getInfo(type);
    const double defense = realTerrain->getDefenseBonus(type);
    if (!std::isfinite(defense) || defense < 0.0 ||
        defense > std::numeric_limits<int>::max() || std::floor(defense) != defense) {
        std::clog << "[TerrainProxy] Invalid defense bonus\n";
        throw std::logic_error("TerrainProxy: invalid defense bonus");
    }
    if (defense != 0.0) {
        std::clog << "[TerrainProxy] Defense bonus: " << defense << '\n';
    }
    return defense;
}

char TerrainProxy::getSymbol() const {
    if (dynamic_cast<const Plains*>(realTerrain.get())) return '.';
    if (dynamic_cast<const Forest*>(realTerrain.get())) return '*';
    if (dynamic_cast<const Swamp*>(realTerrain.get())) return '~';
    if (dynamic_cast<const Mountains*>(realTerrain.get())) return '^';
    return '?';
}
