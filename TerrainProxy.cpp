#include "TerrainProxy.h"

#include <iostream>
#include <stdexcept>
#include <utility>

TerrainProxy::TerrainProxy(std::shared_ptr<const Terrain> terrain)
    : realTerrain(std::move(terrain)) {
    if (!realTerrain) {
        throw std::invalid_argument("TerrainProxy: empty terrain");
    }
}

bool TerrainProxy::isPassable(UnitType type) const {
    const bool result = realTerrain->isPassable(type);

    if (!result) {
        std::cout << "[TerrainProxy] isPassable: blocked\n";
    }

    return result;
}

double TerrainProxy::getSpeedModifier(UnitType type) const {
    return realTerrain->getSpeedModifier(type);
}

double TerrainProxy::getDefenseBonus(UnitType type) const {
    return realTerrain->getDefenseBonus(type);
}